// Single-title cover scraper for Orbit Go. Only "online" permits a network request.
package main

import (
	"bytes"
	"encoding/xml"
	"fmt"
	"image"
	_ "image/jpeg"
	_ "image/png"
	"io"
	"net/http"
	"net/url"
	"os"
	"path/filepath"
	"strings"
	"time"
)

var repos = map[string]string{"atari2600": "Atari_-_2600", "atari5200": "Atari_-_5200", "atari7800": "Atari_-_7800", "atarilynx": "Atari_-_Lynx", "nes": "Nintendo_-_Nintendo_Entertainment_System", "snes": "Nintendo_-_Super_Nintendo_Entertainment_System", "gameboy": "Nintendo_-_Game_Boy", "gameboycolor": "Nintendo_-_Game_Boy_Color", "gameboyadvance": "Nintendo_-_Game_Boy_Advance", "segagenesis": "Sega_-_Mega_Drive_-_Genesis", "segamastersystem": "Sega_-_Master_System_-_Mark_III", "segagamegear": "Sega_-_Game_Gear", "playstation": "Sony_-_PlayStation", "pcengine": "NEC_-_PC_Engine_-_TurboGrafx_16"}

type Entry struct {
	Path  string `xml:"path"`
	Name  string `xml:"name"`
	Image string `xml:"image"`
}

func info(folder, file string) Entry {
	f, e := os.Open(filepath.Join(folder, "gamelist.xml"))
	if e != nil {
		return Entry{}
	}
	defer f.Close()
	d := xml.NewDecoder(io.LimitReader(f, 16<<20))
	for {
		t, e := d.Token()
		if e != nil {
			return Entry{}
		}
		if v, ok := t.(xml.StartElement); ok && v.Name.Local == "game" {
			var g Entry
			if d.DecodeElement(&g, &v) != nil {
				return Entry{}
			}
			if filepath.Clean(g.Path) == file {
				return g
			}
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
func main() {
	if len(os.Args) != 3 {
		os.Exit(2)
	}
	p := os.Args[2]
	parts := strings.Split(p, "/")
	if len(parts) != 2 || !filepath.IsLocal(p) || parts[0] == ".." || parts[1] == ".." {
		os.Exit(2)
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
	if os.Args[1] == "snapshot" {
		dir := fmt.Sprintf("sessions/%08x", hash)
		f, err := os.Open(filepath.Join(dir, stem+".state.auto.png"))
		if err != nil {
			os.Exit(3)
		}
		defer f.Close()
		if !convert(f, filepath.Join(dir, "preview.rgb")) {
			os.Exit(3)
		}
		return
	}
	meta := info(folder, file)
	if os.MkdirAll("covers", 0755) != nil {
		os.Exit(2)
	}
	out := fmt.Sprintf("covers/%08x.rgb", hash)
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
			return
		}
	}
	if os.Args[1] != "online" {
		os.Exit(3)
	}
	repo := repos[strings.ToLower(strings.ReplaceAll(parts[0], " ", ""))]
	if repo == "" {
		os.Exit(4)
	}
	client := http.Client{Timeout: 9 * time.Second}
	for _, name := range []string{stem, meta.Name} {
		if name == "" || len(name) > 240 {
			continue
		}
		name = strings.Map(func(r rune) rune {
			if strings.ContainsRune("&*/:`<>?\u005c|", r) {
				return '_'
			}
			return r
		}, name)
		endpoint := "https://raw.githubusercontent.com/libretro-thumbnails/" + repo + "/master/Named_Boxarts/" + url.PathEscape(name+".png")
		resp, e := client.Get(endpoint)
		if e != nil {
			fmt.Fprintln(os.Stderr, e)
			os.Exit(5)
		}
		ok := resp.StatusCode == 200 && convert(resp.Body, out)
		resp.Body.Close()
		if ok {
			return
		}
		if resp.StatusCode != 404 {
			os.Exit(6)
		}
	}
	os.Exit(3)
}
