# Orbit Go · Atari GameStation Go

[**0.12 alpha · ARMv7 core catalog, Pinball, Ports, FBNeo, Wi-Fi diagnostics, Title scraper, Net game routing, System carousel, list options, Arcade Explorer, Media Center, LED Studio and 25 palettes**](frontend/README.md)

![System carousel with sample data](frontend/wheel.png)

## Orbit Go · 0.1 experimental

Atalhos para o menu RGUI do RetroArch 1.22.2 no Atari GameStation Go com firmware comunitário e AGSG CCF FE. Ainda não validado no console.

| RetroArch | Aurora | Sunset |
|---|---|---|
| ![Planeta](art/RetroArch.png) | ![Aurora](art/Aurora.png) | ![Sol](art/Sunset.png) |

Os fundos são gerados em 320 × 240. Cada perfil inicia sem shaders globais, rewind, run-ahead, partículas ou miniaturas automáticas. Overrides de jogos podem alterar esses padrões.

## Uso

No navegador do cartão, abra Orbit e escolha um ZIP vazio. Selecione Load Core e Load Content. Para voltar ao menu sem fechar o RetroArch, use Close Content. Para sair, use Quit RetroArch. Cada tema tem uma configuração própria. Saves, históricos, playlists e opções de cores continuam compartilhados. O acesso direto pula ajustes específicos por jogo do script comunitário, inclusive para paddle, trackball, LEDs e DOSBox. Use o launcher antigo para esses casos até testar. O último registro fica em bin/Orbit/last.log no cartão.

## Instalação com Python 3.9+ em macOS ou Linux

Faça backup do cartão. Na pasta do projeto, execute `python3 install.py /Volumes/atari` ajustando o caminho do volume. Use somente no layout compatível com o script comunitário que prepara RETRO_BINARY e APPEND_CFG. O instalador modifica start_local_sd.sh, guarda o original em bin/Orbit/original.sh e cria Games/Orbit e bin/Orbit. Não reinstale por cima.

Para restaurar, execute `python3 install.py /Volumes/atari --restore` e guarde seus perfis antes de remover as duas pastas Orbit. Se o script mudou após a instalação, compare as versões antes de restaurar manualmente. Ejete o cartão pelo sistema antes de retirar.

A instalação base não inclui firmware, jogos ou configurações pessoais. Testes locais cobriram roteamento simulado, sintaxe, instalação e restauração. Ainda faltam testes de controles, HDMI, memória, troca de core e retorno ao menu no hardware.

[Teste opcional de inicialização e recuperação](BOOT.md)
