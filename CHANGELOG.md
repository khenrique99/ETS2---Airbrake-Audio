# Changelog

Todas as mudanças relevantes do projeto são documentadas aqui.
All notable changes to this project are documented here.

O formato segue o [Keep a Changelog](https://keepachangelog.com/pt-BR/) e o projeto usa
[Versionamento Semântico](https://semver.org/lang/pt-BR/). Versões anteriores à 1.0.0 podem
mudar sem aviso.

The format follows [Keep a Changelog](https://keepachangelog.com/) and the project uses
[Semantic Versioning](https://semver.org/). Versions before 1.0.0 may change without notice.

## [Unreleased]

### Desempenho / Performance

- **Mudar o Ganho não trava mais o jogo**: o recálculo dos sons (milhões de amostras) saía na thread do jogo a cada passo do controle. Agora roda em outra thread e a troca é feita quando termina; o freio ainda cala um instante e volta com o ganho novo.
  / **Changing Gain no longer freezes the game**: the sound recalculation (millions of samples) used to run on the game thread at every step of the control. It now runs on another thread and the swap happens when it finishes; the brake still goes quiet for a moment and returns with the new gain.
- **Sons carregam em segundo plano**, sem segurar a abertura do jogo; o resultado vai para o log (`Sons carregados em N ms`).
  / **Sounds load in the background**, without holding the game start; the result goes to the log (`Sons carregados em N ms`).
- **Cerca de 10 MB a menos de memória**: sem a cópia "crua" dos sons e sem a cópia temporária do arquivo ao carregar (o ganho novo relê o WAV do disco).
  / **About 10 MB less memory**: no "raw" copy of the sounds and no temporary copy of the file while loading (a new gain re-reads the WAV from disk).
- **`status.json` só é gravado quando alguém lê**: na partida, a cada comando e enquanto a janela do `TrailerSounds.exe` existir. Antes era regravado todo segundo em `Documentos\ETS2TrailerSounds` (OneDrive/antivírus). A thread da ponte dorme até ter o que fazer (comando do painel, arquivo novo ou janela do app) em vez de acordar 20 vezes por segundo.
  / **`status.json` is written only when someone reads it**: at start, on every command and while the `TrailerSounds.exe` window exists. It used to be rewritten every second in `Documents\ETS2TrailerSounds` (OneDrive/antivirus). The bridge thread sleeps until there is work (panel command, new file or the app window) instead of waking 20 times a second.
- **Menos chamadas por frame**: o volume do freio só vai ao XAudio2 quando muda; o `frame_end` consulta um atomic em vez de montar uma `Config`; métricas com `memory_order_relaxed`.
  / **Fewer calls per frame**: the brake volume goes to XAudio2 only when it changes; `frame_end` checks an atomic instead of building a `Config`; metrics use `memory_order_relaxed`.
- **Atalho**: consulta a tecla principal primeiro e confere a cada 25 ms (antes, 3 chamadas a cada 15 ms). **Build**: otimização entre arquivos (LTCG) no Release.
  / **Shortcut**: queries the main key first and polls every 25 ms (it used to make 3 calls every 15 ms). **Build**: link-time optimization (LTCG) in Release.

### Mudou / Changed

- Só o carregamento ficou assíncrono: se o freio for apertado no primeiro instante depois de o jogo abrir, o som pode entrar um momento depois. Todos os sons e ajustes seguem iguais. Falta medir/ouvir no ETS2 (roteiro: itens 34 a 41).
  / Only loading became asynchronous: if the brake is pressed in the very first moment after the game opens, the sound may come in a moment late. All sounds and settings are unchanged. Still to be measured/heard in ETS2 (test script: items 34 to 41).

## [1.0.0] - 2026-12-04

> **Numeração reiniciada / Numbering restarted:** a primeira release pública do Trailer Sounds será a **1.0.0**
> (tag `v1.0.0+ets2.1.62.x`). As releases e tags antigas (2.0.0 a 2.2.0-beta-experimental, ainda como Airbrake Audio) foram
> apagadas do GitHub; as seções abaixo, de 0.0.1 a 2.2.0, ficam só como histórico de desenvolvimento.
> / The first public Trailer Sounds release will be **1.0.0** (tag `v1.0.0+ets2.1.62.x`). The old releases and tags
> (2.0.0 to 2.2.0-beta-experimental, still as Airbrake Audio) were deleted from GitHub; the sections below, from 0.0.1
> to 2.2.0, are kept only as development history.

### Padronizado / Standardized

- **Padrão de release para o site**: tag `v<versão>+ets2.<jogo>` (jogo no formato `major.minor.x`, ex.: `1.62.x`, o `.x` é obrigatório), título `Trailer Sounds <versão> — ETS2 <jogo>`, um único `TrailerSounds-v<versão>-ETS2-<jogo>-plugins.zip`, status Atual/Experimental sem escrever na release (`-experimental` = pré-lançamento; Atual = estável mais nova, o GitHub tira o "Latest" da anterior) e corpo bilíngue com os blocos curtos `### Mudanças` / `### Changes` (modelo em `docs/release-notes-TEMPLATE.md`). `scripts/build.ps1` e `scripts/publish-release.ps1` conferem tudo antes de publicar; o zip de experimental leva a versão completa (`v1.1.0-experimental`), e `-ZipSuffix` deixou de existir.
  / **Release standard for the website**: tag `v<version>+ets2.<game>` (game as `major.minor.x`, e.g. `1.62.x`, the `.x` is required), title `Trailer Sounds <version> — ETS2 <game>`, a single `TrailerSounds-v<version>-ETS2-<game>-plugins.zip`, status Current/Experimental never written in the release (`-experimental` = pre-release; Current = newest stable, GitHub removes "Latest" from the previous one), and a bilingual body with the short `### Mudanças` / `### Changes` blocks (template in `docs/release-notes-TEMPLATE.md`). `scripts/build.ps1` and `scripts/publish-release.ps1` check everything before publishing; the experimental zip carries the full version (`v1.1.0-experimental`), and `-ZipSuffix` is gone.

### Renomeado / Renamed

- **Airbrake Audio agora é Trailer Sounds**: o plugin deixou de ser só de freio e concentra os sons do Kelvin (freio, saída de ar, alarme da seta). Repositório `ETS2---Trailer-Sounds`; arquivos `trailer_sounds.dll`, `trailer_sounds.ini`, `TrailerSounds.exe`, pasta `trailer_sounds\` e `Documentos\ETS2TrailerSounds`; log `[TrailerSounds]`. Na primeira execução o plugin **copia os ajustes** do `airbrake_audio.ini` antigo (uma vez), acha WAV próprios na pasta `airbrake_audio\` e **se recusa a ligar** se o `airbrake_audio.dll` antigo ainda estiver na pasta `plugins` (os dois disputariam o atalho e o desvio do `Present`). Passos no README. A variável de teste passou a `TRAILER_SOUNDS_IPC_DIR`.
  / **Airbrake Audio is now Trailer Sounds**: the plugin is no longer brake-only and gathers Kelvin's sounds (brake, air release, turn-signal alarm). Repository `ETS2---Trailer-Sounds`; files `trailer_sounds.dll`, `trailer_sounds.ini`, `TrailerSounds.exe`, `trailer_sounds\` folder and `Documents\ETS2TrailerSounds`; log tag `[TrailerSounds]`. On first run the plugin **copies the settings** from the old `airbrake_audio.ini` (once), finds custom WAVs in the `airbrake_audio\` folder, and **refuses to start** if the old `airbrake_audio.dll` is still in `plugins` (the two would fight over the shortcut and the `Present` detour). Steps in the README. The test variable is now `TRAILER_SOUNDS_IPC_DIR`.

### Adicionado / Added

- **Alarme sonoro da seta**, que vinha do Trailer Control: um apito a cada acendida da luz da seta ou do pisca-alerta enquanto houver reboque engatado. Agora usa o motor de áudio (XAudio2) do plugin: volume por voz e WAV próprio opcional (`[blinker] file`), em vez do `PlaySound` do Windows. Aba **Seta** no painel e no `TrailerSounds.exe`, com volume (`[blinker] volume`, **0 = desligado**) e uma prévia ao ajustar. Lê os canais `truck.light.lblinker`/`rblinker` e `trailer.0.connected` (com `trailer.connected` de reserva); sem eles, só o alarme deixa de tocar. Lógica testada sem o jogo; falta ouvir no ETS2.
  / **Turn-signal sound alarm**, moved here from Trailer Control: one beep each time the turn-signal or hazard lamp lights while a trailer is coupled. It now uses the plugin's audio engine (XAudio2): per-voice volume and an optional custom WAV (`[blinker] file`), instead of Windows `PlaySound`. A **Turn signal** tab in the panel and in `TrailerSounds.exe`, with volume (`[blinker] volume`, **0 = off**) and a preview while adjusting. It reads the `truck.light.lblinker`/`rblinker` and `trailer.0.connected` channels (with `trailer.connected` as a fallback); without them, only the alarm stops playing. Logic tested without the game; not yet heard in ETS2.

### Mudou / Changed

- Quem usava `alarme_seta`/volume no `trailer_control.ini` precisa ajustar o `[blinker]` do `airbrake_audio.ini` (o padrão é ligado, 60%, como era no Trailer Control).
  / If you used `alarme_seta`/volume in `trailer_control.ini`, set `[blinker]` in `airbrake_audio.ini` instead (default is on, 60%, as it was in Trailer Control).

### Corrigido / Fixed

- **Painel dentro do jogo** (beta): o desenho do painel e o tratamento de teclado/mouse da janela do jogo agora capturam exceções C++ e falhas do Windows; em vez de derrubar o jogo, o painel desliga naquela sessão e o motivo vai para o `game.log.txt`. A inicialização do painel registra cada etapa no log, para diagnosticar o fechamento do jogo ao apertar o atalho.
  / **In-game panel** (beta): panel drawing and the game window's keyboard/mouse handling now catch C++ exceptions and Windows faults; instead of taking the game down, the panel turns off for that session and the reason goes to `game.log.txt`. Panel startup logs each step, to diagnose the game closing when the shortcut is pressed.

## [2.2.0-beta-experimental] - 2026-11-27

**Português:** a tela de ajustes agora abre **dentro do jogo**, como no Trailer Control (beta).

**English:** the settings screen now opens **inside the game**, like in Trailer Control (beta).

### Adicionado / Added

- **Painel dentro do jogo** (beta): **Ctrl + =** abre o painel por cima da imagem do ETS2, sem tirar o jogo de primeiro plano. Desenhado com Dear ImGui (MIT) por um desvio no `Present` do DirectX 11 (tabela de funções do `dxgi.dll`; nenhum código do exe do jogo é alterado e nada é lido da memória). Com ele aberto, mouse e teclado vão só para o painel (o jogo segue rodando atrás); **Esc**, **Fechar** ou o atalho fecham; setas, Tab e Ctrl + S são a alternativa ao mouse. Mesmo visual e funções do app externo: pedal, velocidade, tempo de freada, som tocando, ajustes por aba, Salvar, Restaurar padrão e PT/EN.
  / **In-game panel** (beta): **Ctrl + =** opens the panel over the ETS2 image without taking the game out of the foreground. Drawn with Dear ImGui (MIT) through a detour on DirectX 11's `Present` (the `dxgi.dll` function table; no game exe code is modified and nothing is read from memory). While open, mouse and keyboard go only to the panel (the game keeps running behind it); **Esc**, **Close** or the shortcut closes it; arrows, Tab and Ctrl + S replace the mouse. Same look and features as the external app: pedal, speed, brake time, sound playing, settings by tab, Save, Restore defaults and PT/EN.
- `[ui] mode = game | external` no `.ini`. Se o desvio não instalar (jogo fora do DX11, erro) o plugin abre o `AirbrakeAudio.exe` sozinho; desligado no TruckersMP.
  / `[ui] mode = game | external` in the `.ini`. If the detour cannot install (game not on DX11, error) the plugin opens `AirbrakeAudio.exe` by itself; off on TruckersMP.
- `fake_game --overlay [--mouse]`: janela DirectX 11 de verdade que abre o painel, tira fotos, ajusta controles por teclado, clique e arrasto e confere o `status.json`. Testado **só com o jogo falso**; falta o ETS2 de verdade.
  / `fake_game --overlay [--mouse]`: a real DirectX 11 window that opens the panel, takes photos, adjusts controls by keyboard, click and drag and checks `status.json`. Tested **only with the fake game**; the real ETS2 is still missing.
- `THIRD-PARTY-NOTICES.txt` (licença do Dear ImGui) junto da release. / `THIRD-PARTY-NOTICES.txt` (Dear ImGui license) shipped with the release.

### Alterado / Changed

- O idioma e a aba do painel ficam no `app.ini` (`Documentos\ETS2AirbrakeAudio`), compartilhados com o `AirbrakeAudio.exe`. / The panel's language and tab live in `app.ini` (`Documents\ETS2AirbrakeAudio`), shared with `AirbrakeAudio.exe`.
- O `AppBridge` atende também os comandos do painel (mesma lógica do `command.txt`), e o CMake baixa o Dear ImGui na primeira configuração. / `AppBridge` also serves the panel's commands (same logic as `command.txt`), and CMake downloads Dear ImGui on the first configure.

## [2.1.0] - 2026-11-26

**Português:** o freio passa a ter dois sons (temperatura baixa e alta, conforme a força no pedal) e a saída de ar só toca depois de uma freada forte.

**English:** the brake now has two sounds (low and high temperature, by pedal force) and the air release only plays after a hard brake application.

### Adicionado / Added

- Dois sons de freio: com o pedal até **65%** toca o de **temperatura baixa** (`brake_loop_low.wav`); a partir disso, o de **temperatura alta** (`brake_loop.wav`), com troca cruzada pelos fades e histerese de 3 pontos. Limite ajustável na aba Freio (`brake.high_from`); a tela mostra qual dos dois está tocando.
  / Two brake sounds: with the pedal up to **65%** the **low temperature** one plays (`brake_loop_low.wav`); from there on, the **high temperature** one (`brake_loop.wav`), crossfaded through the fades with 3-point hysteresis. Threshold adjustable in the Brake tab (`brake.high_from`); the window shows which one is playing.

### Alterado / Changed

- A saída de ar só toca se a freada passou pelo menos **2 s** (somados) no som de temperatura alta (pedal acima de 65%); freada leve não solta ar. Ajustável na aba Saída de ar (`air_release.min_high_time_s`, 0 = comportamento antigo).
  / The air release only plays if the brake application spent at least **2 s** (summed) on the high temperature sound (pedal above 65%); light braking releases no air. Adjustable in the Air release tab (`air_release.min_high_time_s`, 0 = old behavior).

## [2.0.0] - 2026-11-25

**Português:** a tela de configuração deixa de ser uma página no navegador e vira o **AirbrakeAudio.exe**, com a mesma identidade visual do Trailer Control. O código do plugin foi dividido em componentes e ganhou testes.

**English:** the settings page is no longer a browser page: it is now **AirbrakeAudio.exe**, with the same look as Trailer Control. The plugin code was split into components and now has tests.

### Adicionado / Added

- App **AirbrakeAudio.exe** (Win32 + GDI+): métricas ao vivo, ajustes em abas (Freio, Saída de ar, Geral), salvar no `.ini` preservando comentários, restaurar padrão, português/inglês, sempre no topo e modo demonstração (`--demo`).
  / **AirbrakeAudio.exe** app (Win32 + GDI+): live metrics, tabbed settings, save to the `.ini` keeping comments, restore defaults, Portuguese/English, always on top and demo mode (`--demo`).
- Atalho **Ctrl + =** abre a tela no jogo (convive com o **Ctrl + -** do Trailer Control); trocável em Configurações.
  / **Ctrl + =** opens the window in game (coexists with the **Ctrl + -** of Trailer Control); changeable under Settings.
- Comunicação plugin ↔ tela por `status.json` e `command.txt` em `Documentos\ETS2AirbrakeAudio` (`src/shared/ipc.h`).
  / Plugin ↔ window communication via `status.json` and `command.txt` in `Documents\ETS2AirbrakeAudio`.
- Testes sem o jogo (`aa_tests`) e o "jogo falso" (`plugin_selftest`) que carrega a DLL real.
  / Tests without the game (`aa_tests`) and the "fake game" (`plugin_selftest`) that loads the real DLL.
- `scripts/build.ps1` (compila, testa, empacota), `scripts/publish-release.ps1` e `scripts/promote-to-main.ps1`.
  / `scripts/build.ps1` (build, test, package), `scripts/publish-release.ps1` and `scripts/promote-to-main.ps1`.
- Release com a versão do jogo no nome: tag `v2.0.0+ets2.1.62`, arquivo `AirbrakeAudio-v2.0.0-ETS2-1.62-plugins.zip`.
  / Releases carry the game version: tag `v2.0.0+ets2.1.62`, file `AirbrakeAudio-v2.0.0-ETS2-1.62-plugins.zip`.
- README em português e inglês separados e roteiros de teste no jogo (`docs/`).
  / Separate Portuguese and English READMEs and in-game test scripts (`docs/`).

### Alterado / Changed

- `[ui]` do `.ini`: `web_ui`/`port` saíram; agora `app=on|off` e `hotkey=CTRL+PLUS`. O `.ini` antigo continua lido (`web_ui`, `hotkey=Minus`), mas sem o servidor.
  / `[ui]` in the `.ini`: `web_ui`/`port` are gone; now `app=on|off` and `hotkey=CTRL+PLUS`. Old `.ini` files are still read (`web_ui`, `hotkey=Minus`), without the server.
- O plugin segue carregando sem placa de som ou com arquivo faltando: o motivo aparece na tela e no `game.log.txt`.
  / The plugin keeps loading without an audio device or with a missing file: the reason shows in the window and in `game.log.txt`.
- Licença: de MIT para **PolyForm Noncommercial 1.0.0** (copyright de Kelvin Henrique Ferreira): uso pessoal e não comercial liberado, venda e uso comercial não. As versões anteriores já distribuídas sob MIT continuam MIT.
  / License: from MIT to **PolyForm Noncommercial 1.0.0** (copyright Kelvin Henrique Ferreira): personal and non-commercial use is free, selling and commercial use are not. Earlier versions already distributed under MIT stay MIT.
- Mensagens de log usam o prefixo `[AirbrakeAudio]`.
  / Log messages use the `[AirbrakeAudio]` prefix.
- Código dividido em componentes (`brake_sounds`, `audio_engine`, `wav`, `config`, `app_bridge`...), compilado com `/W4 /WX`.
  / Code split into components, built with `/W4 /WX`.

### Removido / Removed

- Servidor HTTP local e página HTML embutida na DLL (`web.h`, `webpage.h`) e a dependência de `ws2_32`.
  / The local HTTP server and the HTML page embedded in the DLL, and the `ws2_32` dependency.
- `build.bat` (substituído por `scripts/build.ps1`).
  / `build.bat` (replaced by `scripts/build.ps1`).

## [Airbrake Audio 1.0.0 (histórico)] - 2026-11-18

**Português:** primeira versão estável. Tela de configuração em HTML, aberta por uma tecla dentro do jogo (padrão: `-`).

**English:** first stable release. HTML settings page, opened with a key inside the game (default: `-`).

### Adicionado / Added

- Tela de configuração com métricas ao vivo e controles deslizantes (ganho, volumes, tempos), com
  botões para salvar no `.ini` e restaurar o padrão; português e inglês.
  / Settings page with live metrics and sliders (gain, volumes, timings), with buttons to save to the
  `.ini` and restore defaults; Portuguese and English.
- Tecla de atalho configurável (padrão `-`), na tela ou em `hotkey=`. Seção `[ui]` no `.ini`.
  / Configurable hotkey (default `-`), on the page or via `hotkey=`. New `[ui]` section in the `.ini`.
- Servidor local só em `127.0.0.1`, sob demanda e com desligamento por inatividade.
  / Local server on `127.0.0.1` only, on demand, shutting down when idle.
- O ganho (`boost_db`) agora pode ser mudado com o jogo rodando.
  / The gain (`boost_db`) can now be changed while the game is running.

## [0.1.0] - 2026-11-18

**Português:** plugin validado dentro do jogo. O som de freio padrão passou a ser o áudio do
mod de terceiro ETS Brake Fade (veja [CREDITS.md](CREDITS.md); não coberto pela MIT).

**English:** plugin validated in-game. The default brake sound is now the audio from the
third-party ETS Brake Fade mod (see [CREDITS.md](CREDITS.md); not covered by MIT).

### Alterado / Changed

- Som de freio padrão (`brake_loop.wav`) trocado pelo áudio do mod de terceiro.
  / Default brake sound (`brake_loop.wav`) replaced with the third-party mod's audio.
- Documentação atualizada: plugin validado no jogo e aviso de licença do som.
  / Documentation updated: plugin validated in-game and sound licensing notice.

## [0.0.1] - 2026-11-17

**Português:** primeira versão de pré-lançamento. Compila e carrega como plugin de
telemetria; ainda não validada dentro do jogo.

**English:** first preview release. Built and loaded as a telemetry plugin; not yet
validated in-game.

### Adicionado / Added

- Plugin de telemetria que lê o pedal de freio e a velocidade (somente leitura).
  / Telemetry plugin that reads the brake pedal and speed (read-only).
- Som de freio em loop com volume pelo pedal, fade de entrada/saída e silêncio abaixo de
  uma velocidade mínima.
  / Looping brake sound with pedal-driven volume, fade in/out and a minimum-speed mute.
- Saída de ar ao soltar o freio: som inteiro após freada longa; mais baixo e cortado cedo
  após freada curta.
  / Air release on brake release: full sound after a long application, quieter and cut
  early after a short one.
- Ganho com limitador suave (`boost_db`), independente do volume do jogo.
  / Gain stage with a soft limiter (`boost_db`), independent of the game volume.
- Configuração em `.ini` comentado, em português e inglês.
  / Commented `.ini` configuration, in Portuguese and English.
- Sons padrão, script de build MSVC, projeto CMake e documentação em português/inglês.
  / Default sounds, MSVC build script, CMake project and Portuguese/English documentation.

