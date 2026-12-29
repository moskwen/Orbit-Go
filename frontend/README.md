# Orbit Go 0.2 alpha · Atari GameStation Go

![Orbit Go rendered with sample data](../preview.png)

This is a hardware test build for the GameStation Go with the community SD layout and Orbit 0.1 already installed. The screenshot uses sample data on macOS. The native frontend has **not** been verified on the handheld. Do not flash firmware to try it.

## Instalação e recuperação

Faça uma cópia do microSD. Com o cartão Orbit 0.1 montado e Python 3.9 ou superior, abra esta pasta no terminal. Troque o caminho do volume se necessário.

```sh
python3 setup.py /Volumes/atari
```

Ejete e abra **Micro SD Card → Orbit → OrbitGo.zip**. O instalador cria bin/OrbitUI e o novo atalho, guarda o script anterior e acrescenta uma chamada ao menu e outra aos perfis. Não troca o firmware, cores, ROMs ou configurações globais. O script comunitário preexistente continua controlando o lançamento. Se o layout divergir, pare e confira a versão. O boot automático opcional da versão 0.1 não faz parte deste teste.

Para atualizar a biblioteca, use `python3 setup.py /Volumes/atari --index`. Para restaurar o script anterior e retirar o atalho, use `python3 setup.py /Volumes/atari --restore`. A pasta bin/OrbitUI fica preservada com suas preferências e backups. Antes de reinstalar, mova essa pasta para fora do cartão. Restaure a versão 0.2 antes de remover a 0.1.

## Primeiro teste

1. Abra Ajustes e aperte Select. Teste Y, 0 e o direcional. O perfil espera Y = 4 e 0 = 23. B volta. Ative Trackball ou Spinner individualmente e confira se aparecem movimentos. Ativar um deles reinicia apenas o menu. A navegação usa movimento vertical do mouse para trackball e horizontal ou roda para spinner.
2. Na aba Consoles, use Y para alternar entre todos, spinner, paddle, trackball, vertical e pinball. A abre. B volta. X alterna favoritos. L/R paginam. A lista indexa arquivos diretamente dentro das pastas reconhecidas pelo script. Subpastas e formatos não listados ficam de fora.
3. Sobre um jogo, pressione Select. Em Controle, escolha Pinball para começar com 90° e Y/0. Ajuste para 270° ou normal se necessário. As combinações são L/R, esquerda/direita, B/A, esquerda/A e seus inversos. O primeiro comando fica em Y, o segundo em 0. O perfil NES começa em esquerda/A. O mapeamento é experimental e depende do core e de seus overrides. A rotação não transforma uma mesa horizontal em mesa retrato. Saia com B e use A para jogar.
4. No mesmo menu, Capa local procura imagens no cartão e no gamelist.xml. Capa online tenta primeiro a busca local e depois envia o nome do sistema e o título do jogo ao GitHub para procurar uma capa no projeto libretro-thumbnails. B cancela. Não envia a ROM. A busca requer rede, DNS, relógio correto e um nome correspondente. O cache usa 156 × 144 pixels por capa. Só uma capa é mostrada por vez.
5. Em Ajustes, Abrir RetroArch usa o perfil existente do Orbit. Os jogos da biblioteca usam o script comunitário. O atualizador online de cores não foi validado. Os perfis de rotação e flippers se aplicam à rota libretro, não aos emuladores independentes.

A identificação de controles usa uma lista parcial, nomes de arquivos, opcionais perfis por jogo e, para MAME, um arquivo mame.xml de -listxml na raiz do cartão, se disponível. A classificação indica candidatos. LEDs e eixos precisam de teste físico. Se a volta ao menu falhar, guarde bin/OrbitUI/ui.log e game.log. Não publique ROMs ou dados pessoais.

## Build and checks

The supplied ARM binaries target Linux armhf. The UI dynamically loads SDL2 and SDL2_ttf. The Go helper runs only while scraping. Use Zig 0.13 with the SDL 2.30.9 include directory, and Go 1.27 or compatible.

```sh
zig cc -target arm-linux-gnueabihf.2.17 -mcpu=arm1176jzf_s -I"$SDL_INCLUDE" -Os -s orbit.c -ldl -o orbit-armhf
CGO_ENABLED=0 GOOS=linux GOARCH=arm GOARM=7 go build -trimpath -ldflags="-s -w" -o scrape-armhf scrape.go
cc -I"$SDL_INCLUDE" -O2 orbit.c -o /tmp/orbit-test
python3 check.py /tmp/orbit-test
```

The tests cover navigation, 50,000 sample entries, favorites, recent games, filters and configuration output for two rotations and eight button pairs. They do not measure device RAM or input latency. Trackball and spinner support depends on firmware events. [Community controls](https://forums.atariage.com/topic/388617-gamestation-go-sd-card-20-beta-release-notes/?comment=5804631&do=findComment) · [Community frontend](https://github.com/kefren68/AGSG_CCF_FE) · [FCEUmm paddle support](https://docs.libretro.com/library/fceumm/) · [MAME 2003 input definitions](https://github.com/libretro/mame2003-libretro/tree/master/src/drivers)

[Space Grotesk](https://github.com/google/fonts/tree/main/ofl/spacegrotesk) is instantiated at weight 600 under the included SIL OFL. The [Mozilla CA bundle distributed by curl](https://curl.se/docs/caextract.html) is used for HTTPS. [Cover source](https://github.com/libretro-thumbnails). No games, downloaded covers, firmware, cores or personal profiles are distributed.
