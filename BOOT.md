# Orbit Go 0.6 · Boot pelo cartão

O [guia comunitário](https://forums.atariage.com/topic/389461-manual-firmware-patching-guide-atari-gamestation-go/) descreve variantes de inicialização. Só teste a opção com patch que verifica .useLauncher e chama bin/AGSG_CCF_FE/launcher.sh. A versão que abre diretamente o binário pode ignorar o Orbit. Teste primeiro OrbitGo.zip e mantenha um backup do cartão.

Na pasta frontend, execute `python3 autostart.py /Volumes/atari`. O instalador preserva o launcher em bin/OrbitUI/launcher.original e cria .useLauncher. Não modifica o firmware. Ao ligar, confira se Orbit apareceu antes de abrir qualquer atalho. O log bin/OrbitUI/boot.log indica a execução do script, inclusive quando chamado manualmente.

Para desativar, remova o marcador .useLauncher criado pelo instalador. Para restaurar o launcher, rode `python3 autostart.py /Volumes/atari --restore` antes de voltar à interface anterior. O arquivo .orbit-off na raiz também faz o script chamar o launcher original. A simulação local cobriu falha de inicialização e restauração. O teste de boot físico permanece pendente.

## Histórico do teste com RetroArch 0.1



O teste requer Orbit 0.1 instalado e firmware comunitário que chama bin/AGSG_CCF_FE/launcher.sh ao encontrar .useLauncher na raiz. Confirme a versão do patch antes de instalar. Versões que abrem o binário diretamente podem abrir o launcher antigo. O instalador não grava firmware. [Discussão do patch](https://forums.atariage.com/topic/392285-gamestation-go-and-mega-firmware-patcher-information/)

Use primeiro o atalho Orbit/RetroArch.zip e confirme que o menu responde e sai. Depois, no Mac, execute `python3 boot.py /Volumes/atari`. O instalador recusa um marcador preexistente. Ejete o cartão e teste primeiro sem HDMI. Ao sair do RetroArch, espera-se o launcher comunitário. O teste depende da execução direta de binários no cartão. Se o firmware ignorar o marcador, a primeira abertura manual do launcher antigo também poderá chamar o Orbit. Isso não confirma boot automático.

Para desativar, remova apenas o marcador .useLauncher criado pelo teste. Para restaurar o script também, execute `python3 boot.py /Volumes/atari --restore` antes de desinstalar o Orbit. Se necessário, recupere bin/AGSG_CCF_FE/launcher.sh a partir de bin/Orbit/launcher.original. Guarde uma cópia do cartão.

## Testes para o fórum

Registre versão do patch, tempo até o menu, retorno após sair, áudio, botões e eventuais erros de bin/Orbit/boot.log. Compare o mesmo jogo e core pelo launcher original e pelo Orbit. Confira os dois eixos e a sensibilidade do trackball, o sentido e a precisão do spinner e o teclado numérico. O boot usa controles genéricos. Os ajustes específicos por jogo do script original ainda não estão integrados. Não há medições de RAM nem confirmação de funcionamento no console.

A [discussão da versão 2.9.1](https://forums.atariage.com/topic/392085-gamestation-gomega-sd-card-291-official-release/page/25/) menciona o patcher v3 para Go e o marcador .useLauncher. O [guia de alterações](https://forums.atariage.com/topic/389461-manual-firmware-patching-guide-atari-gamestation-go/) mostra variantes com script ou binário. Nenhuma dessas referências valida o Orbit no aparelho.
