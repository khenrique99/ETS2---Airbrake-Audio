# Roteiro de teste no jogo (pt-BR)

Marque o resultado de cada item e cole no PR. Jogo: ETS2 1.62.x, Steam, 64 bits.

## Preparação

1. Extraia o zip em `...\Euro Truck Simulator 2\bin\win_x64\plugins\`. Devem ficar lá:
   `trailer_sounds.dll`, `trailer_sounds.ini`, `TrailerSounds.exe` e a pasta `trailer_sounds\` com os três `.wav`.
2. Abra o jogo com `-nointro -developer` e aceite o aviso de **"SDK features"**.
3. Abra `Documentos\Euro Truck Simulator 2\game.log.txt` e procure `[TrailerSounds] v... pronto`.
   Se aparecer `Sem som: ...`, o motivo vem na mesma linha (arquivo faltando, formato, sem dispositivo).

## Itens

| # | O que fazer | Esperado | OK? |
|---|---|---|---|
| 1 | Andar a ~50 km/h e frear forte | Ranger do freio em loop, volume segue o pedal | |
| 2 | Soltar o freio depois de uns 6 s | Saída de ar inteira, volume cheio | |
| 3 | Frear só por ~0,6 s e soltar | Saída de ar mais baixa e cortada cedo | |
| 4 | Frear parado (< 3 km/h) | Sem ranger | |
| 5 | Pausar com o freio apertado | Silêncio imediato; ao voltar, volta normal | |
| 6 | Apertar **Ctrl + =** no jogo | O painel abre **dentro do jogo**, por cima da imagem, e o jogo escurece atrás | |
| 7 | No painel, arrastar "Volume máximo" frenando | O volume muda na hora | |
| 8 | Mudar o **Ganho** e soltar o controle | Sons param um instante e voltam com o novo ganho | |
| 9 | **Salvar** e reabrir o jogo | Valores mantidos, comentários do `.ini` preservados | |
| 10 | **Esc**, **Fechar** e **Ctrl + =** (uma vez cada) | O painel fecha; o mouse volta a girar a câmera; nenhuma tecla fica "presa" | |
| 11 | Trocar `hotkey` em `[ui]` no `.ini`, reiniciar o jogo | O novo atalho abre o painel | |
| 12 | Abrir o painel com o jogo em **tela cheia**, **janela** e **sem bordas**; trocar a resolução | Aparece nos três; o tamanho acompanha a resolução | |
| 13 | Convive com o Trailer Control (**Ctrl + -**) | Cada atalho abre só o seu painel | |
| 14 | Frear com o pedal até ~50% | Som de **temperatura baixa**; tela mostra "freio · temp. baixa" | |
| 15 | Aprofundar o pedal para além de 65% | Troca para o som de **temperatura alta** sem corte seco; tela mostra "freio · temp. alta" | |
| 16 | Voltar o pedal para ~50% sem soltar | Volta ao som de temperatura baixa, cruzando suave | |
| 17 | Pisar direto no fundo | Começa já no som de temperatura alta | |
| 18 | Na tela, mudar "Som de temperatura alta a partir de" | O ponto da troca muda na hora | |
| 19 | Frear uns 6 s só abaixo de 65% e soltar | **Sem** saída de ar | |
| 20 | Frear acima de 65% por ~1 s e soltar | **Sem** saída de ar | |
| 21 | Frear acima de 65% por mais de 2 s e soltar | Saída de ar toca | |
| 22 | Com o painel aberto, mexer o mouse e apertar teclas do jogo (W, A, S, D, setas do jogo) | O cursor do painel segue o mouse; o caminhão e a câmera não reagem | |
| 23 | Painel aberto: **↑ ↓** escolhem o ajuste, **← →** mudam o valor, **Tab** troca de aba, **Ctrl + S** salva | Igual ao mouse; o ajuste escolhido fica destacado | |
| 24 | Com o painel aberto, frear e ouvir enquanto muda "Volume máximo" e "Som de temperatura alta a partir de" | O som muda ao vivo; o painel mostra pedal, velocidade e o som tocando | |
| 25 | Botão **EN/PT** no painel; fechar e reabrir | O idioma é lembrado (também vale para o `TrailerSounds.exe`) | |
| 26 | `mode = external` em `[ui]` no `.ini`; reiniciar e apertar **Ctrl + =** | Abre a janela separada `TrailerSounds.exe`, como antes | |
| 27 | Com carreta engatada, ligar a seta (e o pisca-alerta) | Um apito a cada acendida da luz; ao desligar a seta, para | |
| 28 | Sem reboque engatado, ligar a seta | Sem apito | |
| 29 | Com a seta ligada, soltar a carreta | O apito para na hora | |
| 30 | Painel aberto, aba **Seta**: arrastar o volume | Toca uma prévia (um apito por vez); o alarme muda de volume; **0** = mudo | |
| 31 | Pausar com a seta ligada e a carreta engatada | Silêncio imediato; ao voltar, volta a apitar na acendida seguinte | |
| 32 | Pôr um WAV curto em `[blinker] file=` e reiniciar | Toca o seu som; com arquivo inexistente, o `game.log.txt` avisa e toca o apito embutido | |
| 33 | Com o Trailer Control instalado junto | O apito toca **uma vez** por acendida (o Trailer Control não tem mais o alarme) | |
| 34 | Abrir o jogo e olhar o `game.log.txt` | Aparece `[TrailerSounds] Sons carregados em ... ms.` (ou `Sem som: ...` com o motivo); o jogo abre sem demorar mais que antes | |
| 35 | Logo após o jogo carregar, frear de imediato | O freio toca normalmente (se for no primeiro segundo, o som pode entrar um instante depois) | |
| 36 | Painel aberto, frear e **arrastar o Ganho** de um lado a outro | O jogo **não engasga** (sem queda de FPS a cada passo); o freio cala um instante e volta com o ganho novo, mais alto ou mais baixo | |
| 37 | Com o painel interno e **sem** abrir o `TrailerSounds.exe`, jogar uns 2 minutos e olhar a data de modificação de `Documentos\ETS2TrailerSounds\status.json` | A data **não muda** durante o jogo (só muda ao mexer em ajustes) | |
| 38 | Abrir o `TrailerSounds.exe` com o jogo rodando | Mostra o plugin conectado e as métricas ao vivo em menos de 1 s; ao fechar o app, o `status.json` para de ser regravado | |
| 39 | **Ctrl + =** várias vezes, inclusive um toque bem rápido | O painel abre e fecha em todos os toques | |
| 40 | Frear forte e longo e soltar (saída de ar), depois uma freada leve com o pedal estável | Mesmo som e mesma sensação de antes: sem degraus ou cortes no volume ao mexer o pedal | |
| 41 | Gerenciador de Tarefas: memória do `eurotrucks2.exe` com o plugin ligado (comparar com a 1.0.0) | Cerca de 10 MB a menos que na 1.0.0 (informativo) | |

> **Alarme da seta:** a lógica (quando apitar, prévia, ajustes) foi testada sem o jogo; o nome dos canais
> (`truck.light.lblinker`/`rblinker`, `trailer.0.connected`) e o som no jogo ainda **não foram ouvidos no ETS2**.

> **Painel dentro do jogo (beta):** foi testado só com um "jogo falso" em DirectX 11 (`fake_game --overlay`), não no
> ETS2. Se o jogo travar ao abrir o painel, ou o mouse/teclado se comportarem de forma estranha, anote o que
> aconteceu, mande o `game.log.txt` (procure "Painel no jogo") e use `[ui] mode = external` até a correção.

## Sem o jogo

`TrailerSounds.exe --demo` simula freadas e responde aos comandos como o plugin.
