**🇧🇷 Português** · [🇺🇸 English](#-english)

## Trailer Sounds 1.0.0 — ETS2 1.62.x

O antigo Airbrake Audio agora é o **Trailer Sounds**: som de freio, saída de ar e o alarme sonoro da seta, com um painel de ajustes dentro do jogo.

### Mudanças
- Novo painel de ajustes dentro do jogo (**Ctrl + =**), com o `TrailerSounds.exe` como alternativa.
- Alarme sonoro da seta quando há reboque engatado, que antes ficava no Trailer Control.
- Freio com dois sons conforme a força no pedal, e saída de ar só depois de uma freada forte.

### Compatibilidade

| | |
|---|---|
| Jogo | Euro Truck Simulator 2 **1.62.x** (Steam, 64 bits) |
| Sistema | Windows 10/11 64 bits |
| Multiplayer | single-player e multiplayer; no TruckersMP o painel dentro do jogo fica desligado (só toca áudio local) |

> ⚠️ O painel dentro do jogo e o alarme da seta foram testados **só com um "jogo falso"** (sem o ETS2 de verdade). Salve o jogo antes de usar e, se algo estranho acontecer, avise por uma [issue](https://github.com/khenrique99/ETS2---Trailer-Sounds/issues).

### Instalação

1. Baixe **`TrailerSounds-v1.0.0-ETS2-1.62.x-plugins.zip`** (abaixo, em *Assets*).
2. Extraia **dentro** de `...\steamapps\common\Euro Truck Simulator 2\bin\win_x64\plugins\` (crie a pasta `plugins` se não existir).
3. Abra o jogo e aceite o aviso de **"SDK features"**.
4. Dentro do jogo, **Ctrl + =** abre o painel.

**Vindo do Airbrake Audio:** apague o `airbrake_audio.dll` antigo da pasta `plugins` (o Trailer Sounds não liga com os dois juntos). Os ajustes do `airbrake_audio.ini` são copiados na primeira execução. Passos no [README](https://github.com/khenrique99/ETS2---Trailer-Sounds#readme).

### Arquivos

| Arquivo | Para quê |
|---|---|
| `TrailerSounds-v1.0.0-ETS2-1.62.x-plugins.zip` | **tudo que vai na pasta `plugins`** (DLL, `.ini`, app, sons e licenças) |

Roteiro de teste no jogo: [docs/TESTE-NO-JOGO.md](https://github.com/khenrique99/ETS2---Trailer-Sounds/blob/main/docs/TESTE-NO-JOGO.md)

---

## 🇺🇸 English

## Trailer Sounds 1.0.0 — ETS2 1.62.x

The former Airbrake Audio is now **Trailer Sounds**: brake sound, air release and the turn-signal sound alarm, with a settings panel inside the game.

### Changes
- New in-game settings panel (**Ctrl + =**), with `TrailerSounds.exe` as an alternative.
- Turn-signal sound alarm while a trailer is coupled, which used to live in Trailer Control.
- Brake with two sounds depending on pedal force, and air release only after a hard brake application.

### Compatibility

| | |
|---|---|
| Game | Euro Truck Simulator 2 **1.62.x** (Steam, 64-bit) |
| System | Windows 10/11 64-bit |
| Multiplayer | single-player and multiplayer; on TruckersMP the in-game panel is off (it only plays local audio) |

> ⚠️ The in-game panel and the turn-signal alarm were tested **only with a "fake game"** (not the real ETS2). Save the game before using them and, if anything odd happens, report it in an [issue](https://github.com/khenrique99/ETS2---Trailer-Sounds/issues).

### Install

1. Download **`TrailerSounds-v1.0.0-ETS2-1.62.x-plugins.zip`** (below, under *Assets*).
2. Extract it **into** `...\steamapps\common\Euro Truck Simulator 2\bin\win_x64\plugins\` (create the `plugins` folder if needed).
3. Start the game and accept the **"SDK features"** prompt.
4. In game, **Ctrl + =** opens the panel.

**Coming from Airbrake Audio:** delete the old `airbrake_audio.dll` from the `plugins` folder (Trailer Sounds will not start with both). Your `airbrake_audio.ini` settings are copied on first run. Steps in the [README](https://github.com/khenrique99/ETS2---Trailer-Sounds/blob/main/README.en.md).

### Files

| File | Purpose |
|---|---|
| `TrailerSounds-v1.0.0-ETS2-1.62.x-plugins.zip` | **everything for the `plugins` folder** (DLL, `.ini`, app, sounds and licenses) |

In-game test script: [docs/TESTING-IN-GAME.md](https://github.com/khenrique99/ETS2---Trailer-Sounds/blob/main/docs/TESTING-IN-GAME.md)
