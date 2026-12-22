# DEVLOG

## 2026-12-22: projeto criado e disco lido
- Pasta criada pela receita do Windows do `ps1-boilerplate-v2`. A cópia e o `env.ps1` funcionaram.
- **Ajuste na receita:** com várias faixas, o arquivo de dados é `... (Track 01).bin`; trocar `.cue` por `.bin` não basta.
- `DIRINFO.`: entradas de 24 bytes (nome de 16, posição, tamanho). A posição guarda o setor nos 16 bits altos. Com isso, as 110 entradas cabem no arquivo.
- Endereços dos módulos conferidos por contagem de chamadas (`PLANO.md`).
- Perfil `overlays.json` gerado com `scripts/gerar_perfil_overlays.py`.

Não afirmado: que o jogo abre, que a música toca ou que os módulos compilam. Nada foi compilado.

## 2026-12-22: etapas 2 a 5 e parte da 6
- **Clone:** psxrecomp `a4243da5` com os 6 patches; recomp-ui `ca9e3028`.
- **`title.py add` falhou na primeira vez.** Ele roda `git submodule update`, e o índice ainda apontava o psxrecomp para o commit mais novo. Correção: `git add psxrecomp` depois do checkout, sem commit. A receita do v2 não tem esse passo.
- **Jobs:** o `add` compila o recompilador com 8 jobs se não receber `--jobs 2`. Foi parado, e o `build-quick.ps1` refez a parte com 2.
- **Nome:** `title.toml` precisa de `name = "title-d"`, porque o `jogar.ps1` procura `title-d.exe`.
- **Build `quick`:** terminou às 14:25, `title-d.exe` com 136,9 MB.
- **Patch 7, `aot-extent-duplicate-name.patch`:** os dois executáveis de vídeo têm o mesmo arquivo, endereço e tamanho, e o `extract` parava com `Duplicate configured source`. A posição no arquivo agora entra no nome só quando há colisão. Testes do pipeline: 81 rodados, com 2 erros iguais no psxrecomp original.
- **Módulos:** `Verified 5 images / 5 recipes`; 5 compilados em 66 s, sem falha nem conflito.
- **Vídeo de abertura:** 41 fps interpretado (45 falhas de som até o menu); 58,9 vblanks/s com 99,90% nativo (3 falhas).
- **Boot com OpenBIOS:** funciona, sem a BIOS original.
- **Corrida de treino:** 20 carros, 59,9 vblanks/s, `cd_in` com som. Pausa, "Retire" e "Race Over" funcionam. Na pausa, Start não continua; é X em "Continue".
- **`medir_nativo.py` mostra 0% na corrida:** ele só conta módulos, e o motor está no executável. No `dispatch_stats`: 8.928.648 despachos estáticos contra 87.662 blocos interpretados, em `0x27B4` e `0x281C` (kernel).
- **Menu principal:** baixo duas vezes leva ao "Go!"; X entra.
## 2026-12-22: etapa 6
- **Resistência:** `scripts/resistencia.py 900`, 16,0 min e 7 partidas na arena, sem travar. 59,89 a 59,97 vblanks/s, p99 de 18,7 a 18,9 ms, nenhuma falha de som. O script só dirige às cegas; não disputa corrida.
- **Nativo na sessão:** 102.359.815 despachos estáticos contra 417.821 blocos interpretados (kernel). `native_lists` = 0.
- **Memory card:** replay salvo como "AA" no bloco 1 do cartão 1; o jogo foi fechado, reaberto e o replay carregou. O arquivo ficou no cartão.
- **Campeonato:** nome, corrida, "Retire", tabela de resultados e segunda pista. O módulo RESULTS carregou nativo (`001C4000_99D04EF9`).
- **Faixas do CD pedidas pelo jogo:** menu 39:38 (faixa 13), corrida 06:59 (faixa 02), resultados 42:31 (faixa 14). Batem com o início das faixas, com menos de 1 s de diferença.
- **`quit` respondeu `emu busy or frozen`** e o jogo fechou mesmo assim, como no título C.

Não testado: corrida até a última volta, vídeo final (XTRO), teclado e volume com as mãos, controle físico, modo de 2 jogadores.