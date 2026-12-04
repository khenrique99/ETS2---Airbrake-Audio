# ETS2 Trailer Sounds

**🇧🇷 Português** · [🇺🇸 English](README.en.md)

Plugin de **som** para **Euro Truck Simulator 2** (e ATS) com um **painel dentro do jogo** para ajustar tudo
(e o **TrailerSounds.exe**, a mesma tela numa janela separada). Toca um ranger de freio com lona vitrificada enquanto o pedal está apertado e uma saída de ar
quando ele é solto, e um **alarme sonoro da seta** (apito externo de carreta) quando há reboque engatado.

| | |
|---|---|
| **Versão** | 2.2.0-beta-experimental (beta do painel no jogo; estável: 2.1.0) |
| **Jogo** | ETS2 **1.62.x** (Steam, 64 bits); só lê pedal e velocidade pelo Telemetry SDK |
| **Sistema** | Windows 10/11 64 bits |
| **Modo** | single-player e multiplayer (só toca áudio local, não altera nada do jogo) |

## Download e instalação

1. Baixe **`TrailerSounds-...-plugins.zip`** na página de
   [Releases](https://github.com/khenrique99/ETS2---Trailer-Sounds/releases). O nome da versão indica o jogo
   (`v2.0.0+ets2.1.62` = plugin 2.0.0 feito para o ETS2 1.62.x).
2. Extraia o conteúdo **dentro da pasta `plugins`** do jogo:
   `...\steamapps\common\Euro Truck Simulator 2\bin\win_x64\plugins\` (crie a pasta se não existir).
   Devem ficar lá:

   ```
   plugins\trailer_sounds.dll
   plugins\trailer_sounds.ini
   plugins\TrailerSounds.exe
   plugins\trailer_sounds\brake_loop.wav
   plugins\trailer_sounds\brake_loop_low.wav
   plugins\trailer_sounds\air_release.wav
   ```

3. Abra o jogo e aceite o aviso de **"SDK features"**.
4. Confira no `game.log.txt` (`Documentos\Euro Truck Simulator 2`) a linha `[TrailerSounds] v... pronto`.
   Se der problema, a mesma linha diz o motivo (arquivo de som não encontrado, formato não suportado, sem dispositivo de áudio).

### Vindo do Airbrake Audio

O **Trailer Sounds** é o antigo **Airbrake Audio** com novo nome (agora também com o alarme da seta). Para trocar:

1. **Apague** da pasta `plugins` o `airbrake_audio.dll`, o `AirbrakeAudio.exe` e a pasta `airbrake_audio` (guarde o
   `airbrake_audio.ini` e os WAV próprios, se tiver, até conferir que deu certo). Com o `airbrake_audio.dll` ainda lá,
   o Trailer Sounds **não liga** — os dois abririam o mesmo atalho e o mesmo painel — e o `game.log.txt` avisa.
2. Extraia o zip novo na mesma pasta. Na primeira vez que o jogo abrir, os ajustes do `airbrake_audio.ini` são
   **copiados sozinhos** para o `trailer_sounds.ini` (uma vez só; se o `airbrake_audio.ini` ainda existir, nada é perdido).
3. WAV próprios que estavam em `airbrake_audio\` continuam sendo achados lá se não houver um arquivo igual em
   `trailer_sounds\`; pode movê-los para a pasta nova quando quiser.
4. O idioma e a aba do painel voltam ao padrão (as preferências agora ficam em `Documentos\ETS2TrailerSounds`).

## Como usar

- **Ctrl + =** dentro do jogo abre o painel **por cima da imagem do jogo**, sem tirar o jogo de primeiro plano.
  Precisa do ETS2 em **DirectX 11** (o padrão). Com o painel aberto, mouse e teclado vão só para ele e o jogo
  continua rodando atrás (dá para frear e ouvir o ajuste). **Esc**, **Fechar** ou o mesmo atalho fecham.
- O painel mostra ao vivo o pedal, a velocidade, o tempo de freada e o som que está tocando.
- Os **Ajustes** (abas Freio, Saída de ar, Geral) valem na hora; **Salvar** grava no `trailer_sounds.ini`
  sem apagar os comentários. **Restaurar padrão** volta tudo ao original (e só grava se você salvar).
- Sem mouse: **↑ ↓** escolhem o ajuste, **← →** mudam o valor, **Tab** troca de aba e **Ctrl + S** salva.
- **PT/EN** troca o idioma do painel.
- O atalho que abre o painel fica em `[ui] hotkey` no `trailer_sounds.ini`. `[ui] mode = external` volta para a
  janela separada **TrailerSounds.exe** (com **Configurações** para trocar o atalho e **Demonstração**, que simula
  freadas sem o jogo aberto). Se o painel dentro do jogo não conseguir instalar (jogo fora do DirectX 11), o plugin
  abre o `TrailerSounds.exe` sozinho. No **TruckersMP** o painel dentro do jogo fica desligado.
- O atalho padrão (**Ctrl + =**) convive com o do [Trailer Control](https://github.com/khenrique99/ETS2---Trailer-Control) (**Ctrl + -**).

Para usar seus próprios sons, coloque arquivos WAV PCM 16 bits (mono ou estéreo) em `plugins\trailer_sounds` e
ajuste `file=` (temperatura alta) e `file_low=` (temperatura baixa) em `[brake]` e `file=` em `[air_release]`.
Para os loops de freio, defina `loop_start_s` / `loop_start_low_s` (valem ao reiniciar o jogo).

O freio tem dois sons: com o pedal até **65%** toca o de **temperatura baixa**; a partir disso, o de
**temperatura alta**. A troca é cruzada com os fades (sem corte seco) e o limite é ajustável na aba Freio
("Som de temperatura alta a partir de", `high_from` no `.ini`). A **saída de ar** só toca ao soltar o freio se a
freada passou pelo menos **2 s** no som de temperatura alta (`min_high_time_s` em `[air_release]`, 0 = sempre).

### Alarme da seta

Com **reboque engatado**, cada vez que a **luz** da seta (ou do pisca-alerta) acende toca um apito agudo, como o
alarme externo de algumas carretas; ao apagar a luz ou soltar o reboque, ele para. Ligue, desligue e ajuste o volume
na aba **Seta** do painel (`[blinker] volume` no `.ini`; **0 = desligado**) — ao mexer no volume toca uma prévia. Por
padrão usa um apito embutido; para trocar, ponha um WAV curto (PCM 16 bits, uns 0,35 s) em `plugins\trailer_sounds`
e aponte `file=` em `[blinker]`. O som sai pelo mesmo motor de áudio do freio, então não segue o volume do ETS2 e não
é 3D. Esse alarme **vinha do Trailer Control**: se você usava o dele, ele agora fica aqui (lá, `alarme_seta` foi removido).

## Não mexe na mecânica do jogo

O plugin só **lê** o pedal de freio, a velocidade, as luzes da seta e o engate do reboque pelo Telemetry SDK oficial da SCS e toca áudio. Não altera
temperatura do freio, força de frenagem nem física, e não lê nem modifica a memória do jogo. O painel dentro do
jogo desenha por cima do quadro desviando o `Present` do DirectX 11 (a tabela de funções do `dxgi.dll`, no processo
do jogo); nenhum código do `eurotrucks2.exe` é alterado. Convive com plugins de
aquecimento de freio. Se outro plugin também toca sons de freio, os dois tocam ao mesmo tempo: desative o som na
configuração do outro plugin em vez de apagar os arquivos dele.

## Para desenvolvedores

### Compilar

Requisitos: Visual Studio 2022 ou Build Tools (C++ desktop); o CMake vem junto. **Não precisa baixar o SCS SDK**
(`src/scs_sdk_min.h` declara só o que é usado). O [Dear ImGui](https://github.com/ocornut/imgui) (MIT, v1.91.9) do
painel é baixado pelo CMake na primeira configuração (precisa de internet e do `git`); não fica no repositório.

```powershell
powershell -ExecutionPolicy Bypass -File scripts\build.ps1
```

Compila, roda os testes e gera em `dist\` o zip da release. O nome leva a versão do plugin (`src/version.h`) e a do
jogo (`-GameTag ETS2-1.62`, padrão). `-SkipTests` pula os testes.

### Testes (sem o jogo)

- `aa_tests` — WAV, configuração, lógica do freio (com saída de áudio falsa), comandos, atalhos, JSON e modelo da tela.
- `plugin_selftest` — o **jogo falso** (`tests/fake_game.cpp`) carrega a DLL de verdade pelo SDK, simula pedal e
  manda comandos como a tela faria, conferindo o `status.json`.
- `fake_game --overlay` (manual, precisa de tela): abre uma janela DirectX 11 de verdade, abre o painel dentro dela,
  tira "fotos", ajusta controles pelo teclado e (com `--mouse`) por clique e arrasto, e confere o `status.json`:
  `build\Release\fake_game.exe build\Release\trailer_sounds.dll --overlay foto.bmp --mouse`.

Roteiro no jogo: [docs/TESTE-NO-JOGO.md](docs/TESTE-NO-JOGO.md).

### Comunicação plugin ↔ tela

Arquivos em `Documentos\ETS2TrailerSounds\`: `status.json` (plugin → tela) e `command.txt` (tela → plugin).
Protocolo em [src/shared/ipc.h](src/shared/ipc.h).

### Estrutura

```
src/
  plugin.cpp            entradas scs_telemetry_*; liga os componentes
  brake_sounds.*        lógica do freio e da saída de ar (sem Windows: testável)
  blinker_alarm.*       alarme sonoro da seta: quando apitar e o apito embutido (sem Windows: testável)
  sound_output.h        interface de saída de som (ISoundOutput)
  audio_engine.*        XAudio2: toca os WAV
  wav.*                 leitura de WAV e ganho com limitador
  config.*              trailer_sounds.ini (tabela única de ajustes)
  app_bridge.*          thread: command.txt, comandos do painel, status.json, atalho
  settings_commands.*   o que cada comando da tela faz
  command_inbox.* status_writer.* hotkeys.* app_launcher.* log.*
  overlay/              painel dentro do jogo: desvio do Present (DX11) e desenho (Dear ImGui)
  shared/               protocolo plugin <-> tela, edição de .ini, atalhos
app/                    TrailerSounds.exe (Win32 + GDI+): main, ui, model, texts, settings, prefs
tests/                  testes + jogo falso
assets/sounds/          sons padrão
```

## Contribuindo

Commits seguem [Conventional Commits](https://www.conventionalcommits.org/) e as versões seguem o
[Versionamento Semântico](https://semver.org/lang/pt-BR/); veja o [CHANGELOG.md](CHANGELOG.md).

## Licença

Código: © 2026 Kelvin Henrique Ferreira, sob a [PolyForm Noncommercial 1.0.0](LICENSE): uso pessoal e não comercial liberado; **vender ou usar comercialmente não é permitido** sem autorização do autor. Sons: veja [CREDITS.md](CREDITS.md) (o som de freio é de terceiros e **não** é coberto por esta licença).
Projeto de fã, sem vínculo com a SCS Software. Euro Truck Simulator 2 é marca da SCS Software.
