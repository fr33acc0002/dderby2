# Título D: recompilação estática de PS1

Projeto pessoal com o [psxrecomp](https://github.com/RetroPortingToolKit/psxrecomp) para o disco USA `SCUS-94350`. **Não contém o jogo, a BIOS nem código gerado a partir deles:** é preciso ter o disco original (19 faixas, com `.cue`).

Situação em 22/12/2026, no Windows 11: abre com a OpenBIOS e roda menu, corrida, arena, campeonato e memory card a cerca de 60 quadros exibidos por segundo. Falta testar uma corrida até a última volta, o vídeo final e o controle físico. Widescreen real (16:9 ou 21:9, sem esticar) vem ligado e é escolhido no launcher, em Settings > Display, junto com o contador de quadros. Detalhes em `docs/DEVLOG.md` e `docs/PLANO.md`.

## Construir (PowerShell, na raiz do repositório)
Requer git, Python 3.12, CMake, Ninja e clang no PATH. Esta sequência resume a que foi usada; ainda não foi refeita a partir de um clone deste repositório.

```powershell
git submodule update --init --recursive
foreach ($n in 'runtime-crash-fixes','fps-osd-frametime','pgo-consistent-debug-tools','pgo-atomic-counters','present-self-heal-whole-present','gpu-draw-pacing','aot-extent-duplicate-name','display-aspect-fps') { git -C psxrecomp apply "$PWD\docs\patches\$n.patch" }
git -C recomp-ui apply "$PWD\docs\patches\recomp-ui-display-aspect-fps.patch"
# copiar o .cue e as faixas para disc\ e ajustar o nome abaixo
python psxrecomp\tools\title.py build --project-root . --mode quick --jobs 2 "--cmake-arg=-DCMAKE_BUILD_TYPE=RelWithDebInfo" --disc "disc\<arquivo>.cue"
Copy-Item docs\controles\* build\quick\
python psxrecomp\tools\aot_overlay_pipeline.py extract --profile aot\overlays.json --game-toml game.toml --recompiler psxrecomp\recompiler\build\psxrecomp-game.exe --work-dir build\aot-work --gcc (Get-Command gcc).Source --workers 2
python scripts\compilar_overlays.py
```

O executável fica em `build\quick\title-d.exe`; ele abre o launcher. Para entrar direto: `--no-launcher --disc <caminho do .cue>`.

Projeto não oficial, sem vínculo com os donos do jogo.