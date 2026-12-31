## Orbit 0.19 — lista e vídeo

Em Ajustes → Aparência → Densidade da lista, escolha Compacta (14 jogos), Confortável (10) ou Espaçada (7). O tamanho da fonte continua em Aparência → Tamanho.

Em Ajustes → Video Studio, altere Proporção e Moldura com esquerda/direita ou A. Esticado preenche a tela. As molduras Grafite, Neon e Âmbar estão disponíveis para 4:3, 8:7 e 3:4. Escolher uma moldura com outra proporção seleciona 4:3. As opções são globais para jogos libretro iniciados pelo Orbit. O padrão preserva as configurações existentes. Os acabamentos substituem o overlay de controles quando selecionados. A resolução de referência das molduras é 1024×600. O resultado depende do driver e do firmware, especialmente em HDMI e com rotação.

Para atualizar cartões 0.17 ou 0.18, use `python3 update-card19.py /Volumes/atari` nesta pasta. Para restaurar, acrescente `--restore`. A atualização verifica os arquivos anteriores e mantém uma cópia em bin/OrbitUI/backup-video-19. O instalador completo também reconhece essas versões.

# Orbit Go 0.14 alpha

Em Ajustes → Scraper de jogos e capas → Conta ScreenScraper, informe usuário e senha pelo teclado do aparelho. START salva cada campo. Depois selecione Buscar capas da biblioteca. O serviço recebe nome, tamanho e SHA-1 do arquivo para identificar o jogo. A busca preserva capas existentes e usa uma consulta por vez. B cancela a operação.

A [API ScreenScraper](https://www.screenscraper.fr/webapi2.php) exige credenciais de desenvolvedor. O aplicativo ainda precisa de credenciais próprias de desenvolvedor autorizadas. A configuração avançada existente usa quatro linhas em screenscraper.cfg, com usuário, senha, ID do aplicativo e senha do aplicativo. Sem o registro do aplicativo, a busca ScreenScraper permanece indisponível. O scraper Libretro continua disponível em Media Center. A conta de usuário é opcional conforme o serviço. As credenciais ficam em screenscraper.cfg no cartão em texto simples. Evite compartilhar esse arquivo. A autenticação real depende da conta e ainda precisa ser testada no aparelho.

Aparência oferece 25 fontes, 19 fundos e seleção de idioma em português, inglês, espanhol, francês e alemão. A tradução cobre os principais rótulos da interface. Algumas mensagens permanecem em português. L/R ajustam opções em Aparência e navegam nas opções de Ajustes.

Para instalar em um cartão 0.13 execute `python3 upgrade14.py /Volumes/atari`. Use `--restore` para restaurar os arquivos anteriores.

![ARMv7 catalog](cores.png)

Em Ajustes → Catálogo de cores, consulte 204 entradas do [índice ARMv7 da comunidade](https://zoltanvb.github.io/armv7-hf-neon/.index-extended) mesmo offline. A baixa um core ausente para o RetroArch Net. L/R navega por páginas. O download exige rede e relógio correto. O Orbit confere o nome, o CRC do índice e o cabeçalho ARM de 32 bits antes de instalar. Arquivos existentes são preservados. Se o servidor trocar um arquivo, esta edição recusa o CRC novo. Use o atualizador do RetroArch Net para versões posteriores. A disponibilidade de cada build não garante desempenho ou compatibilidade com o GameStation Go. [Discussão no AtariAge](https://forums.atariage.com/topic/392066-nes-zapper-support-for-gamestation-go/).

No perfil Net existente, confira libretro_info_path apontando para /mnt/sdcard/bin/OrbitNet/info e core_updater_show_experimental_cores ativado. O gerador já inclui esses ajustes. O instalador abaixo conserva a configuração existente. O RetroArch clássico permanece separado. A inicialização direta depende do [patch de boot do firmware](https://forums.atariage.com/topic/389461-manual-firmware-patching-guide-atari-gamestation-go/).

Aparência oferece 23 fontes, cinco tamanhos e 16 fundos. A densidade da lista pode ser ajustada em Aparência. Só uma fonte fica ativa. O cache comporta 48 texturas de texto. Os novos atlas foram gerados com atlas.c a partir de [Google Fonts](https://github.com/google/fonts), com as licenças OFL incluídas. Imagens de teste geradas no Mac. Validação no console pendente.

Crie Games/Pinball e Games/Ports se necessário. Pinball reúne os títulos marcados e Balls of Steel. Na pasta Pinball, ZIP e DOSZ usam DOSBox Pure. NES, GB, GBC, GBA, SFC, SMC, MD e GEN usam o core do console correspondente. As exceções de arcade pbaction.zip, pbactio2.zip, pinbo.zip e pinbos.zip usam [MAME 2000](https://github.com/libretro/mame2000-libretro) no Net quando instalado e MAME 2003 nos demais casos. Use conjuntos correspondentes ao core selecionado (0.37b5 para MAME 2000). Mesas VPX não estão incluídas. Ports reúne Doom, os pacotes Wolfenstein_3D com VSWAP e arquivos WAD, DOSZ e dados de ECWolf (WL1, WL6, SDM e SOD) em Games/Ports. Use apenas o arquivo de entrada de cada conjunto nessa pasta. Jogos podem precisar de arquivos adicionais. O launcher não executa scripts de PortMaster.

Em um cartão 0.10 com a correção de dois toques no Home, execute `python3 upgrade11.py /Volumes/atari` nesta pasta. Acrescente `--restore` para recuperar os quatro arquivos anteriores. O procedimento não instala cores nem modifica o firmware.

### FBNeo

Ao abrir o Orbit, a seção FBNeo procura arquivos ZIP e 7z diretamente nas pastas Arcade, FBNeo, FinalBurn Neo, CPS1, CPS2, CPS3 e Neo Geo em Games. Alguns arquivos de BIOS são excluídos. Se não encontrar jogos nessas pastas, a seção reutiliza os caminhos de MAME. O índice original e as ROMs permanecem intactos. A seleção pela seção MAME continua usando o emulador original. Jogos compartilhados com MAME usam o sistema original na busca e nos favoritos. Para abrir com FBNeo, entre pela seção FBNeo.

Requer fbneo_libretro.so no motor selecionado. A lista mostra candidatos. A versão do conjunto e as BIOS necessárias variam conforme o jogo e o core. Consulte o [guia do FBNeo](https://docs.libretro.com/library/fbneo/). Ao adicionar jogos, reinicie o Orbit e rode o scraper de títulos se desejar.

### Wi-Fi

Ajustes → Wi-Fi → Reconectar à rede salva usa o perfil existente do Atari sem copiar sua senha para o cartão. Se não houver rede salva, configure-a no sistema do aparelho. Testar internet verifica IP, DNS, data e uma conexão HTTPS com thumbnails.libretro.com. A reconexão pode consultar pool.ntp.org para corrigir a data. O código considera wlan0, wpa_supplicant e dhcpcd conforme o [launcher comunitário](https://github.com/kefren68/AGSG_CCF_FE). A compatibilidade com cada firmware precisa de teste no aparelho.

## Orbit 0.10

### Home no RetroArch Net

Na pasta frontend, use `python3 home_fix.py /Volumes/atari` para atualizar uma instalação 0.10. O botão Home (SDL 28) solicita confirmação no primeiro toque e sai no segundo. MENU (13) permanece separado. O Orbit volta quando o jogo foi aberto pela biblioteca. A confirmação dupla segue o perfil clássico. O perfil clássico e emuladores independentes não são alterados. Para desfazer, acrescente `--restore` enquanto os dois arquivos permanecerem iguais aos instalados. Referência de botões no [launcher comunitário](https://github.com/kefren68/AGSG_CCF_FE).

Para atualizar um cartão 0.9 original, execute `python3 upgrade10.py /Volumes/atari` nesta pasta. Para restaurar os quatro arquivos da versão anterior, use o mesmo comando com `--restore`. Fontes e dados locais permanecem no cartão. Os scripts antigos são históricos e não instalam todos os recursos da 0.10.

- Ajustes → Scraper de títulos. O modo local lê gamelist.xml e limpa sufixos de arquivos. O modo online lê os catálogos [No-Intro](https://github.com/libretro/libretro-database/tree/master/metadat/no-intro) e [MAME 2003](https://github.com/libretro/mame2003-libretro/blob/master/metadata/mame2003.xml) por sistema. Não envia ROMs. O nome normalizado é uma aproximação, sem verificação da edição por hash. Alguns sistemas só têm limpeza local. O cache titles.tsv não altera os arquivos originais. Para desfazer, escolha Restaurar nomes originais.
- Ajustes → Motor dos jogos. No layout comunitário com a chamada de profile.sh, o Orbit seleciona o Net quando o executável, a configuração e o core estão presentes. O clássico permanece disponível. Binários independentes seguem o script comunitário. O histórico da última execução fica em game.log. A instalação pública não transfere saves entre motores. O Net usa sua própria pasta. Mantenha cópias de segurança antes de trocar de motor e evite misturar estados de versões diferentes.
- Ajustes → Aparência → Indicadores alterna ícones, texto e ícones com porcentagem. A interrogação indica sensor indisponível.
- São 25 paletas e 12 fontes, com uma combinação de tamanho e fonte carregada por vez. Fontes adicionais do [Google Fonts](https://github.com/google/fonts/tree/main/ofl) acompanham as licenças OFL. Use atlas.c para gerar os arquivos de glifos.
- A tela de instruções de conquistas foi removida. O diagnóstico de inicialização registra referências ao launcher em startup-check.txt. A presença de .useLauncher sozinha não confirma suporte do firmware.

## Orbit 0.9 · Biblioteca

Para instalar a versão atual sobre a 0.7, use `python3 upgrade08.py /Volumes/atari` na pasta frontend. Sobre a versão 0.8, use `python3 upgrade09.py /Volumes/atari`. Para restaurar, repita o comando com `--restore`. O cartão deve estar montado e ter os arquivos originais da versão indicada.

![Carrossel com dados de demonstração](wheel.png)

- Em Consoles, MENU (botão de configurações, código 13) alterna entre carrossel vertical e lista. Cima e baixo mudam de sistema. A prévia mostra o título mais recente do sistema entre os últimos 30 jogos, ou o primeiro do índice.
- Na lista de jogos, MENU abre opções. Outra forma de chegar lá é SELECT e Y na primeira linha do Control Studio. A ficha tenta ler o gamelist.xml local quando o cache está vazio. A busca não envia dados para a internet.
- Em Ordenar, use esquerda e direita para alternar entre a ordem do cartão, A–Z, Z–A e favoritos primeiro. B fecha. O arquivo browse.cfg guarda a vista e a ordem. O Game Switcher mantém a ordem cronológica.
- Surpreenda-me sorteia outro título na lista atual, inclusive com filtro ou busca T9. Aperte A para iniciar o jogo escolhido.

## Orbit 0.8 · Aparência

Em um cartão original do Orbit 0.7, na pasta frontend, execute `python3 upgrade08.py /Volumes/atari`. Para voltar aos executáveis antigos, acrescente `--restore`. O backup fica em bin/OrbitUI/backup-0.7. As fontes e preferências permanecem no cartão. Este instalador não altera o boot nem o RetroArch.

Em Ajustes → Aparência, use cima e baixo para navegar, esquerda e direita ou L/R para ajustar. A avança. X repõe os padrões na prévia, B salva e START cancela. As preferências ficam em appearance.cfg.

- Escolha Space Grotesk, Oxanium ou Barlow Semi Condensed, três tamanhos e reforço do traço. Apenas uma combinação fica na memória por vez.
- Transparência dos painéis de 0 a 80% em passos de 20%. O texto e a seleção continuam opacos.
- Fundo fixo, estrelas, grade neon ou ondas, com três velocidades. A animação continua com capa ou vídeo na tela. Economia pausa o fundo após oito segundos de inatividade fora da prévia.

![Aparência no tema TRON](appearance.png)

Para gerar os arquivos .font, compile atlas.c no macOS e execute `./atlas fonte.ttf saida.font` com SpaceGrotesk.ttf, [Oxanium](https://github.com/google/fonts/tree/main/ofl/oxanium) ou [Barlow Semi Condensed SemiBold](https://github.com/google/fonts/tree/main/ofl/barlowsemicondensed). Mantenha os arquivos OFL de cada fonte junto à distribuição. O arquivo orbit.atlas é a reserva.

## Orbit 0.7

A biblioteca mostra os jogos à esquerda e procura os arquivos locais boxart/Nome.png e videos/Nome.mp4 à direita. Após 900 ms a capa diminui e o vídeo toca sem áudio por até 144 quadros. O teste de renderização no Mac usa um decodificador local de teste. No Atari o programa preview-armhf usa as bibliotecas FFmpeg 4 do aparelho. Compile preview.c com um compilador ARM hard-float e -fPIE -pie -lavformat -lavcodec -lavutil -lswscale. A interface usa SDL2_image da pasta bin/AGSG_CCF_FE/libs. Os arquivos de mídia não são distribuídos.

L/R pula cinco sistemas ou dez jogos em listas longas. Em listas curtas alterna seções. Na tela inicial X abre T9 e SELECT abre Ajustes. A barra mostra traços quando o aparelho não informa um valor. Se o relógio iniciar em 1970, o script tenta uma sincronização com pool.ntp.org usando ntpd e timeout quando disponíveis.

O adaptador experimental net/orbit_pad.h depende de integração no driver udev_joypad.c do RetroArch 1.22.2. Inclua após udev_pads, chame orbitStart após enumerar os controles, orbitPoll no fim de cada leitura e orbitStop ao encerrar. Considere a porta zero conectada quando orbitStick estiver ativo. O perfil Net usa B/A/Y/X = 1/3/0/4, L/R = 2/5, cima/esquerda/direita/baixo = 29/30/31/32, select/start = 6/7 e menu = 13. Não é uma alteração do RetroArch clássico. Consulte o [launcher comunitário](https://github.com/kefren68/AGSG_CCF_FE) e o [guia de boot](https://forums.atariage.com/topic/389461-manual-firmware-patching-guide-atari-gamestation-go/).

## Atualização

Com a versão original 0.4, rode `python3 upgrade05.py /Volumes/atari`. Com a versão 0.5, use `python3 upgrade06.py /Volumes/atari`. Ambos instalam o código atual. Para desfazer, use o mesmo comando com `--restore`. O [boot automático opcional](../BOOT.md) é separado.

- A barra mostra hora local, bateria e conexão de wlan0. Dois traços indicam leitura indisponível. A conexão não garante internet.
- Em Ajustes, Tema alterna treze paletas. TRON usa uma grade procedural. As outras nove novas paletas são Sakura, Matrix, Âmbar, Gelo, Lava, Mono, Lima, Cosmo e Oceano.
- Arcade Explorer conta e abre listas por controle e orientação. Os dados dependem das marcações do índice e dos perfis manuais. LED Studio escolhe entre cinco perfis para o menu. A iluminação durante a partida continua sob controle do script do jogo.
- Em um jogo, SELECT e esquerda abre Game Info. A lê ano, gênero, fabricante e descrição do gamelist.xml local. SELECT e direita abre Media Center. Os controles de vídeo e a busca estão abaixo.

![Media Center](media.png)

## Mídia



Selecione um jogo e abra SELECT. Em **Mídia local**, A importa um jogo, X percorre todo o sistema e Y liga ou desliga vídeos. Em **Capa online**, A busca um jogo e X tenta até 20 sem capa a partir do selecionado no índice do sistema. B cancela e mantém os itens concluídos. Selecione outro ponto para o próximo lote. O modo online consulta o [catálogo do Libretro](https://docs.libretro.com/guides/roms-playlists-thumbnails/) por HTTPS. O servidor recebe o sistema e os arquivos de imagem solicitados. A busca prioriza imagens locais, depois capa, captura e tela de título. A aproximação por título pode escolher outra região ou edição. Sem capa, jogos com retomada podem mostrar a captura da sessão.

No diretório do sistema, use boxart, images ou screenshots com o nome do jogo sem extensão e PNG ou JPEG. Para vídeos próprios, use videos/Nome.mjpg junto de Nome.nes na pasta do sistema. O aparelho importa Motion JPEG bruto, até 24 quadros, 640 × 480 de entrada e 8 MiB por arquivo. A prévia é muda, 240 × 180 a 8 fps, até 2 MiB de cache por clipe. Não há download de vídeo. MP4 tem prioridade sobre MJPEG. Exemplo opcional de conversão com FFmpeg:

```sh
ffmpeg -i entrada.mp4 -t 3 -an -vf "fps=8,scale=240:180:force_original_aspect_ratio=decrease" -f mjpeg Nome.mjpg
```

## Orbit 0.4

A interface desenha em 1024 × 600 com fontes pré-renderizadas e um planeta em textura reutilizável. Em um cartão com Orbit 0.3 original, execute `python3 upgrade04.py /Volumes/atari` nesta pasta. Para voltar à interface anterior, acrescente `--restore`. Esse programa só atualiza a interface.

### RetroArch Net opcional

Ajustes mostra RetroArch Net quando existe bin/OrbitNet/net.sh. Desde a versão 0.10, o Orbit prioriza o Net nos jogos libretro compatíveis. A integração experimental requer uma compilação própria do [RetroArch 1.22.2](https://github.com/libretro/RetroArch/tree/v1.22.2) ARMv7 hard-float PIE com KMS, GLES2, XMB, rede, SSL, certificados atuais, verificação TLS obrigatória e atualizador online. O pacote público não inclui RetroArch nem cores.

Em bin/OrbitNet, o script net.sh espera retroarch-net, recursos e cores locais e config/net.cfg gerado por net/settings.py com profile(texto_da_configuração_XMB). Crie diretórios separados para saves e estados. Com Wi-Fi e data corretos, abra Online Updater → Core Downloader. O [catálogo comunitário ARMv7](https://github.com/zoltanvb/retroarch-cross-compile) distribui código executável de terceiros. Nem todo core é compatível. O teste no Mac verificou o índice e um arquivo via HTTPS. O teste no portátil continua pendente. Consulte last.log se falhar.

Referências do aparelho em [firmware comunitário](https://sites.google.com/view/agsg-community-firmware/firmware) e [AtariAge](https://forums.atariage.com/topic/390529-gamestation-go-sd-card-25-beta-release-notes/).

## Atualizar a versão 0.2

Na pasta frontend, execute `python3 upgrade.py /Volumes/atari` em uma instalação 0.2 original. Para restaurar os executáveis e scripts anteriores, use `python3 upgrade.py /Volumes/atari --restore`. A pasta backup-0.2 fica no cartão. Preserve essa pasta e suas configurações antes de repetir uma instalação. O procedimento não substitui o RetroArch. Se o menu fechar, confira bin/OrbitUI/ui.log e retroarch-features.txt. A primeira abertura consulta o executável local com --features.

## Novidades

- **T9**. Digite 62746 na biblioteca para procurar Mario. B apaga um dígito e X limpa. Os números também podem representar dígitos do título.
- **Control Studio**. Select sobre um jogo abre o painel. Mouse escolhe o índice do dispositivo para o perfil de jogo. Passo e inversão são globais e afetam a navegação por movimento no menu. X e depois A na última linha limpa o perfil sem apagar estados.
- **Game Switcher**. Start abre os últimos 30 jogos. Ative Retomada no Control Studio antes de iniciar um título compatível e use Quit RetroArch para retornar. O menu é encerrado durante a emulação. Quando o core gera um estado automático e uma miniatura, a imagem aparece na lista. Estados do Orbit ficam em bin/OrbitUI/sessions, separados por jogo. Saves de bateria continuam sendo os do próprio emulador. Evite alternar versões de cores com estados ativos. A retomada é experimental e fica desligada por padrão. MAME e binários independentes apenas reabrem o jogo.
- A busca local usa o índice existente. O menu não carrega o catálogo de imagens inteiro. O teste local no Mac com SDL dummy e 4.767 entradas registrou aproximadamente 28 MiB de pico residente ao renderizar uma busca. Esse valor não mede o consumo real no console.

![Control Studio](studio.png)

## Instalação e recuperação

Faça uma cópia do microSD. Com o cartão Orbit 0.1 montado e Python 3.9 ou superior, abra esta pasta no terminal. Troque o caminho do volume se necessário.

```sh
python3 setup.py /Volumes/atari
```

Ejete e abra **Micro SD Card → Orbit → OrbitGo.zip**. O instalador cria bin/OrbitUI e o novo atalho, guarda o script anterior e acrescenta uma chamada ao menu e outra aos perfis. Não troca o firmware, cores, ROMs ou configurações globais. O script comunitário preexistente continua controlando o lançamento. Se o layout divergir, pare e confira a versão. O boot automático opcional da versão 0.1 não faz parte deste teste.

Para atualizar a biblioteca, use `python3 setup.py /Volumes/atari --index`. Para restaurar o script anterior e retirar o atalho, use `python3 setup.py /Volumes/atari --restore`. A pasta bin/OrbitUI fica preservada com suas preferências e backups. Antes de reinstalar, mova essa pasta para fora do cartão. Restaure a versão do frontend antes de remover a 0.1.

## Primeiro teste

1. Abra Ajustes e aperte Select. Teste Y, 0 e o direcional. O perfil espera Y = 4 e 0 = 23. B volta. Ative Trackball ou Spinner individualmente e confira se aparecem movimentos. Ativar um deles reinicia apenas o menu. A navegação usa movimento vertical do mouse para trackball e horizontal ou roda para spinner.
2. Na aba Consoles, use Y para alternar entre todos, spinner, paddle, trackball, vertical e pinball. A abre. B volta. X alterna favoritos. L/R paginam. A lista indexa arquivos diretamente dentro das pastas reconhecidas pelo script. Subpastas e formatos não listados ficam de fora.
3. Sobre um jogo, pressione Select. Em Controle, escolha Pinball para começar com 90° e Y/0. Ajuste para 270° ou normal se necessário. As combinações são L/R, esquerda/direita, B/A, esquerda/A e seus inversos. O primeiro comando fica em Y, o segundo em 0. O perfil NES começa em esquerda/A. O mapeamento é experimental e depende do core e de seus overrides. A rotação não transforma uma mesa horizontal em mesa retrato. Saia com B e use A para jogar.
4. Veja Mídia para importar capas e vídeos.
5. Em Ajustes, Abrir RetroArch usa o perfil existente do Orbit. Os jogos da biblioteca usam o script comunitário. O atualizador online de cores não foi validado. Os perfis de rotação e flippers se aplicam à rota libretro, não aos emuladores independentes.

A identificação de controles usa uma lista parcial, nomes de arquivos, opcionais perfis por jogo e, para MAME, um arquivo mame.xml de -listxml na raiz do cartão, se disponível. A classificação indica candidatos. LEDs e eixos precisam de teste físico. Se a volta ao menu falhar, guarde bin/OrbitUI/ui.log e game.log. Não publique ROMs ou dados pessoais.

## Build and checks

The supplied ARM binaries target Linux armhf. The UI loads SDL2. The bundled orbit.atlas contains glyphs rendered from the included font using atlas.c with SDL2_ttf on macOS. The Go helper runs only while scraping. Use Zig 0.13 with the SDL 2.30.9 include directory, and Go 1.27 or compatible.

```sh
zig cc -target arm-linux-gnueabihf.2.17 -mcpu=arm1176jzf_s -I"$SDL_INCLUDE" -fPIE -pie -Os -s orbit.c -ldl -o orbit-armhf
CGO_ENABLED=0 GOOS=linux GOARCH=arm GOARM=7 go build -trimpath -ldflags="-s -w" -o scrape-armhf scrape.go
cc -I"$SDL_INCLUDE" -O2 orbit.c -o /tmp/orbit-test
python3 check.py /tmp/orbit-test
```

The tests cover navigation, 50,000 sample entries, favorites, recent games, filters and configuration output for two rotations and eight button pairs. They do not measure device RAM or input latency. Trackball and spinner support depends on firmware events. [Community controls](https://forums.atariage.com/topic/388617-gamestation-go-sd-card-20-beta-release-notes/?comment=5804631&do=findComment) · [Community frontend](https://github.com/kefren68/AGSG_CCF_FE) · [FCEUmm paddle support](https://docs.libretro.com/library/fceumm/) · [MAME 2003 input definitions](https://github.com/libretro/mame2003-libretro/tree/master/src/drivers)

[Space Grotesk](https://github.com/google/fonts/tree/main/ofl/spacegrotesk) is instantiated at weight 600 under the included SIL OFL. The [Mozilla CA bundle distributed by curl](https://curl.se/docs/caextract.html) is used for HTTPS. [Cover source](https://github.com/libretro-thumbnails). No games, downloaded covers, firmware, cores or personal profiles are distributed.
