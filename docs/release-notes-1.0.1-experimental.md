**🇧🇷 Português** · [🇺🇸 English](#-english)

## Trailer Sounds 1.0.1-experimental — ETS2 1.62.x

Versão de desempenho: o plugin fica mais leve e deixa de causar engasgos, sem mudar nenhum som nem ajuste.

> 🧪 **Versão de teste.** Para uso normal, prefira a estável [1.0.0](https://github.com/khenrique99/ETS2---Trailer-Sounds/releases). Salve o jogo antes de usar.

### Mudanças
- Mudar o **Ganho** no painel não engasga mais o jogo, e o plugin usa cerca de 10 MB a menos de memória.
- Os sons carregam em segundo plano (o jogo abre sem esperar por eles) e o plugin deixa de gravar em `Documentos` o tempo todo.

### Compatibilidade

| | |
|---|---|
| Jogo | Euro Truck Simulator 2 **1.62.x** (Steam, 64 bits) |
| Sistema | Windows 10/11 64 bits |
| Multiplayer | single-player e multiplayer; no TruckersMP o painel dentro do jogo fica desligado (só toca áudio local) |

### Instalação

1. Baixe **`TrailerSounds-v1.0.1-experimental-ETS2-1.62.x-plugins.zip`** (abaixo, em *Assets*).
2. Extraia **dentro** de `...\steamapps\common\Euro Truck Simulator 2\bin\win_x64\plugins\` (crie a pasta `plugins` se não existir).
3. Abra o jogo e aceite o aviso de **"SDK features"**.
4. Dentro do jogo, **Ctrl + =** abre o painel.

### Arquivos

| Arquivo | Para quê |
|---|---|
| `TrailerSounds-v1.0.1-experimental-ETS2-1.62.x-plugins.zip` | **tudo que vai na pasta `plugins`** (DLL, `.ini`, app, sons e licenças) |

Roteiro de teste no jogo (itens 34 a 41 são desta versão): [docs/TESTE-NO-JOGO.md](https://github.com/khenrique99/ETS2---Trailer-Sounds/blob/main/docs/TESTE-NO-JOGO.md) · Problemas: abra uma [issue](https://github.com/khenrique99/ETS2---Trailer-Sounds/issues).

### Novidades (detalhe)

- O recálculo do ganho (milhões de amostras) saía na thread do jogo a cada passo do controle; agora roda em outra thread e o freio só volta com o ganho novo quando termina.
- Carga dos sons e abertura do dispositivo de áudio em segundo plano: se o freio for apertado no primeiríssimo instante depois de o jogo abrir, o som pode entrar um momento depois.
- `status.json` só é gravado na partida, a cada comando e enquanto o `TrailerSounds.exe` estiver aberto (antes, todo segundo).
- Menos trabalho por frame: volume do freio enviado só quando muda, sem montar a configuração a cada frame, atalho consultando o teclado com menos chamadas.

---

## 🇺🇸 English

## Trailer Sounds 1.0.1-experimental — ETS2 1.62.x

Performance build: the plugin gets lighter and stops causing stutter, without changing any sound or setting.

> 🧪 **Test version.** For normal use, prefer the stable [1.0.0](https://github.com/khenrique99/ETS2---Trailer-Sounds/releases). Save your game before using it.

### Changes
- Changing **Gain** in the panel no longer stutters the game, and the plugin uses about 10 MB less memory.
- Sounds load in the background (the game starts without waiting for them) and the plugin stops writing to `Documents` all the time.

### Compatibility

| | |
|---|---|
| Game | Euro Truck Simulator 2 **1.62.x** (Steam, 64-bit) |
| System | Windows 10/11 64-bit |
| Multiplayer | single-player and multiplayer; on TruckersMP the in-game panel is off (it only plays local audio) |

### Install

1. Download **`TrailerSounds-v1.0.1-experimental-ETS2-1.62.x-plugins.zip`** (below, under *Assets*).
2. Extract it **into** `...\steamapps\common\Euro Truck Simulator 2\bin\win_x64\plugins\` (create the `plugins` folder if needed).
3. Start the game and accept the **"SDK features"** prompt.
4. In game, **Ctrl + =** opens the panel.

### Files

| File | Purpose |
|---|---|
| `TrailerSounds-v1.0.1-experimental-ETS2-1.62.x-plugins.zip` | **everything for the `plugins` folder** (DLL, `.ini`, app, sounds and licenses) |

In-game test script (items 34 to 41 are for this version): [docs/TESTING-IN-GAME.md](https://github.com/khenrique99/ETS2---Trailer-Sounds/blob/main/docs/TESTING-IN-GAME.md) · Problems: open an [issue](https://github.com/khenrique99/ETS2---Trailer-Sounds/issues).

### What's new (details)

- The gain recalculation (millions of samples) used to run on the game thread at every step of the control; it now runs on another thread and the brake only returns with the new gain when it finishes.
- Sound loading and audio device opening happen in the background: if the brake is pressed in the very first moment after the game opens, the sound may come in a moment late.
- `status.json` is written only at start, on every command and while `TrailerSounds.exe` is open (it used to be every second).
- Less work per frame: brake volume sent only when it changes, no configuration built every frame, and the shortcut polls the keyboard with fewer calls.
