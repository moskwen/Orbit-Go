// Orbit media cache. Only explicit online actions contact Libretro.
package main

import (
	"bufio"
	"bytes"
	"encoding/xml"
	"fmt"
	"image"
	"image/jpeg"

	_ "image/png"
	"io"
	"net/http"
	"net/url"
	"os"
	"path/filepath"
	"strings"
	"time"
)

var repos = map[string]string{"colecovision": "Coleco_-_ColecoVision", "intellivision": "Mattel_-_Intellivision", "mame": "MAME", "atari2600paddle": "Atari_-_2600", "atari2600homebrew": "Atari_-_2600", "atari2600": "Atari_-_2600", "atari5200": "Atari_-_5200", "atari7800": "Atari_-_7800", "atarilynx": "Atari_-_Lynx", "nes": "Nintendo_-_Nintendo_Entertainment_System", "snes": "Nintendo_-_Super_Nintendo_Entertainment_System", "gameboy": "Nintendo_-_Game_Boy", "gameboycolor": "Nintendo_-_Game_Boy_Color", "gameboyadvance": "Nintendo_-_Game_Boy_Advance", "segagenesis": "Sega_-_Mega_Drive_-_Genesis", "segamastersystem": "Sega_-_Master_System_-_Mark_III", "segagamegear": "Sega_-_Game_Gear", "playstation": "Sony_-_PlayStation", "pcengine": "NEC_-_PC_Engine_-_TurboGrafx_16"}

type Entry struct {
	Date      string `xml:"releasedate"`
	Genre     string `xml:"genre"`
	Dev       string `xml:"developer"`
	Publisher string `xml:"publisher"`
	Desc      string `xml:"desc"`
	Path      string `xml:"path"`
	Name      string `xml:"name"`
	Image     string `xml:"image"`
}

var entries = map[string]Entry{}
var loaded bool

func info(folder, file string) Entry {
	if loaded {
		return entries[file]
	}
	loaded = true
	f, e := os.Open(filepath.Join(folder, "gamelist.xml"))
	if e != nil {
		return Entry{}
	}
	defer f.Close()
	d := xml.NewDecoder(io.LimitReader(f, 16<<20))
	for {
		t, e := d.Token()
		if e != nil {
			return entries[file]
		}
		if v, ok := t.(xml.StartElement); ok && v.Name.Local == "game" {
			var g Entry
			if d.DecodeElement(&g, &v) != nil {
				return Entry{}
			}
			entries[filepath.Clean(g.Path)] = g
		}
	}
}
func convert(r io.Reader, out string) bool {
	b, e := io.ReadAll(io.LimitReader(r, 4<<20))
	if e != nil {
		return false
	}
	c, _, e := image.DecodeConfig(bytes.NewReader(b))
	if e != nil || c.Width < 1 || c.Height < 1 || c.Width > 4096 || c.Height > 4096 || c.Width*c.Height > 4000000 {
		return false
	}
	im, _, e := image.Decode(bytes.NewReader(b))
	if e != nil {
		return false
	}
	w, h := 240, 208
	if c.Width*h > c.Height*w {
		h = max(1, w*c.Height/c.Width)
	} else {
		w = max(1, h*c.Width/c.Height)
	}
	raw := make([]byte, 240*208*3)
	for y := 0; y < h; y++ {
		for x := 0; x < w; x++ {
			r, g, b, _ := im.At(x*c.Width/w, y*c.Height/h).RGBA()
			i := ((y+(208-h)/2)*240 + x + (240-w)/2) * 3
			raw[i] = byte(r >> 8)
			raw[i+1] = byte(g >> 8)
			raw[i+2] = byte(b >> 8)
		}
	}
	return os.WriteFile(out+".tmp", raw, 0644) == nil && os.Rename(out+".tmp", out) == nil
}

func clean(n string) string {
	if i := strings.IndexAny(n, "(["); i > 0 {
		n = n[:i]
	}
	return strings.ToLower(strings.Join(strings.Fields(n), " "))
}

var client = http.Client{Timeout: 15 * time.Second}
var catalogs = map[string]map[string]string{}

func download(repo, kind, stem, title, out string) int {
	base := "https://thumbnails.libretro.com/" + url.PathEscape(strings.ReplaceAll(repo, "_", " ")) + "/" + kind + "/"
	idx := catalogs[base]
	if idx == nil {
		resp, e := client.Get(base)
		if e != nil {
			return 5
		}
		defer resp.Body.Close()
		if resp.StatusCode == 404 {
			return 3
		}
		if resp.StatusCode != 200 {
			return 5
		}
		idx = map[string]string{}
		scan := bufio.NewScanner(io.LimitReader(resp.Body, 16<<20))
		for scan.Scan() {
			_, t, ok := strings.Cut(scan.Text(), `href="`)
			if !ok {
				continue
			}
			v, _, _ := strings.Cut(t, `"`)
			n, e := url.PathUnescape(v)
			if e != nil || !strings.HasSuffix(n, ".png") || strings.ContainsAny(n, "/\\") {
				continue
			}
			n = strings.TrimSuffix(n, ".png")
			idx["="+strings.ToLower(n)] = v
			k := clean(n)
			if idx[k] == "" || strings.HasSuffix(n, "(USA)") || strings.HasSuffix(n, "(World)") {
				idx[k] = v
			}
		}
		if scan.Err() != nil {
			return 5
		}
		catalogs[base] = idx
	}
	for _, k := range []string{"=" + strings.ToLower(stem), "=" + strings.ToLower(title), clean(stem), clean(title)} {
		if k == "" || idx[k] == "" {
			continue
		}
		resp, e := client.Get(base + idx[k])
		if e != nil {
			return 5
		}
		ok := resp.StatusCode == 200 && convert(resp.Body, out)
		resp.Body.Close()
		if ok {
			return 0
		}
		if resp.StatusCode != 200 {
			return 5
		}
		return 6
	}
	return 3
}

// Decode at most 24 small Motion JPEG frames. Store RGB565 for sequential reads.
func video(path, out string) bool {
	f, e := os.Open(path)
	if e != nil {
		return false
	}
	defer f.Close()
	r := bufio.NewReader(io.LimitReader(f, 8<<20))
	w, e := os.Create(out + ".part")
	if e != nil {
		return false
	}
	defer os.Remove(out + ".part")
	defer w.Close()
	b := make([]byte, 240*180*2)
	count := 0
	for ; count < 24; count++ {
		data, e := r.Peek(2)
		if e != nil {
			break
		}
		if data[0] != 255 || data[1] != 216 {
			return false
		}
		var frame bytes.Buffer
		for frame.Len() < 512<<10 {
			v, e := r.ReadBytes(217)
			if e != nil {
				return false
			}
			frame.Write(v)
			if frame.Len() > 1 && frame.Bytes()[frame.Len()-2] == 255 {
				break
			}
		}
		c, e := jpeg.DecodeConfig(bytes.NewReader(frame.Bytes()))
		if e != nil || c.Width > 640 || c.Height > 480 {
			return false
		}
		im, e := jpeg.Decode(bytes.NewReader(frame.Bytes()))
		if e != nil {
			return false
		}
		clear(b)
		width, height := 240, 180
		if c.Width*180 > c.Height*240 {
			height = 240 * c.Height / c.Width
		} else {
			width = 180 * c.Width / c.Height
		}
		for y := 0; y < height; y++ {
			for x := 0; x < width; x++ {
				red, g, blue, _ := im.At(x*c.Width/width, y*c.Height/height).RGBA()
				v := uint16(red>>11<<11 | g>>10<<5 | blue>>11)
				i := ((y+(180-height)/2)*240 + x + (240-width)/2) * 2
				b[i] = byte(v)
				b[i+1] = byte(v >> 8)
			}
		}
		if _, e = w.Write(b); e != nil {
			return false
		}
	}
	return count >= 2 && w.Close() == nil && os.Rename(out+".part", out) == nil
}
func main() {
	if len(os.Args) != 3 {
		os.Exit(2)
	}
	mode, p := os.Args[1], os.Args[2]
	if mode != "batch" && mode != "import" {
		os.Exit(one(mode, p))
	}
	f, e := os.Open("index.tsv")
	if e != nil {
		os.Exit(2)
	}
	defer f.Close()
	system, _, _ := strings.Cut(p, "/")
	scan := bufio.NewScanner(f)
	started := mode == "import"
	hits, tries := 0, 0
	for scan.Scan() {
		fields := strings.Split(scan.Text(), "\t")
		if len(fields) < 2 || !strings.HasPrefix(fields[1], system+"/") {
			continue
		}
		if fields[1] == p {
			started = true
		}
		if !started {
			continue
		}
		result := one(mode, fields[1])
		if result == 8 {
			continue
		}
		if result == 5 || result == 4 {
			os.Exit(result)
		}
		tries++
		if result == 0 {
			hits++
		}
		os.WriteFile("media.progress", []byte(fmt.Sprintf("%d encontrados   /   %d testados", hits, tries)), 0644)
		if mode == "batch" {
			if tries >= 20 {
				break
			}
			time.Sleep(300 * time.Millisecond)
		}
	}
	if scan.Err() != nil {
		os.Exit(6)
	}
	if tries == 0 {
		os.Exit(9)
	}
	if hits == 0 {
		os.Exit(3)
	}
}
func one(mode, p string) int {
	parts := strings.Split(p, "/")
	if len(parts) != 2 || !filepath.IsLocal(p) || parts[0] == ".." || parts[1] == ".." {
		return 2
	}
	root := "/sdcard/Games"
	if v := os.Getenv("ORBIT_TEST_GAMES"); v != "" {
		root = v
	}
	folder := filepath.Join(root, parts[0])
	file := parts[1]
	stem := strings.TrimSuffix(file, filepath.Ext(file))

	var hash uint32 = 5381
	for _, c := range []byte(p) {
		hash = hash*33 + uint32(c)
	}
	if mode == "snapshot" {
		dir := fmt.Sprintf("sessions/%08x", hash)
		f, err := os.Open(filepath.Join(dir, stem+".state.auto.png"))
		if err != nil {
			return 3
		}
		defer f.Close()
		if !convert(f, filepath.Join(dir, "preview.rgb")) {
			return 3
		}
		return 0
	}

	if os.MkdirAll("covers", 0755) != nil {
		return 2
	}
	out := fmt.Sprintf("covers/%08x.rgb", hash)
	if mode == "info" {
		m := info(folder, file)
		if m.Dev == "" {
			m.Dev = m.Publisher
		}
		if m.Date+m.Genre+m.Dev+m.Desc == "" {
			return 3
		}
		lines := make([]string, 6)
		for i, v := range []string{m.Date, m.Genre, m.Dev} {
			t := []rune(strings.Join(strings.Fields(v), " "))
			limit := 60
			if i == 0 {
				limit = 4
			}
			lines[i] = string(t[:min(len(t), limit)])
		}
		i := 3
		for _, word := range strings.Fields(m.Desc) {
			if len([]rune(lines[i]+word)) > 69 {
				i++
				if i >= 6 {
					break
				}
			}
			lines[i] += word + " "
		}
		path := fmt.Sprintf("covers/%08x.info", hash)
		if os.WriteFile(path+".tmp", []byte(strings.Join(lines, "\n")+"\n"), 0644) != nil || os.Rename(path+".tmp", path) != nil {
			return 6
		}
		return 0
	}
	clip := fmt.Sprintf("covers/%08x.vid", hash)
	if mode == "batch" {
		if _, err := os.Stat(out); err == nil {
			return 8
		}
	}
	got := false
	if mode == "import" || mode == "local" {
		if _, err := os.Stat(clip); err != nil {
			got = video(filepath.Join(folder, "videos", stem+".mjpg"), clip)
		}
		if mode == "import" {
			if _, err := os.Stat(out); err == nil {
				if got {
					return 0
				}
				return 8
			}
		}
	}
	meta := info(folder, file)
	candidates := []string{}
	if filepath.IsLocal(meta.Image) {
		candidates = append(candidates, meta.Image)
	}
	for _, dir := range []string{"boxart", "images", "screenshots"} {
		for _, ext := range []string{".png", ".jpg", ".jpeg"} {
			candidates = append(candidates, dir+"/"+stem+ext)
		}
	}
	for _, v := range candidates {
		f, e := os.Open(filepath.Join(folder, v))
		if e != nil {
			continue
		}
		ok := convert(f, out)
		f.Close()
		if ok {
			return 0
		}
	}
	if got {
		return 0
	}
	if mode != "online" && mode != "batch" {
		return 3
	}
	repo := repos[strings.ToLower(strings.ReplaceAll(parts[0], " ", ""))]
	if repo == "" {
		return 4
	}
	for _, kind := range []string{"Named_Boxarts", "Named_Snaps", "Named_Titles"} {
		code := download(repo, kind, stem, meta.Name, out)
		if code != 3 {
			return code
		}
	}
	return 3
}
