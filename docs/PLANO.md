# Plano: título D

**Situação (22/12/2026, 15:05): etapas 2 a 5 concluídas; na 6 falta terminar uma corrida até a última volta; na 7 falta a conferência do usuário.** Detalhes em `DEVLOG.md`.
Só metadados do disco. Receita dos comandos: `../../ps1-boilerplate-v2/docs/build-recipe-windows.md`.

## Etapas
- [x] 1. Ler o disco, localizar o código, procurar ports, escrever o plano
- [x] 2. psxrecomp `a4243da5` + 6 patches, `title.py add` (mais o patch 7, na etapa 5)
- [x] 3. Build `quick` e controles
- [x] 4. Primeira execução: vídeo de abertura, menu e **música** (medida; falta o usuário ouvir)
- [x] 5. Código nativo dos módulos
- [ ] 6. Jogar: corrida, arena, pausa, resultados, salvar e reabrir, 15 min sem travar
- [ ] 7. Conferência do usuário, receita e lições para o v2

## Identidade
| Item | Valor |
|---|---|
| Disco | USA, `SCUS-94350`, 19 faixas: 1 de dados e 18 de áudio |
| Boot | `SCUS_943.50`, carga `0x80010000`, tamanho `0x6A000`, entrada `0x800696E8` |
| Dados | `DIRINFO.`, 16 MB, com índice de 110 arquivos |
| Vídeos | `INTRO.STR` e `XTRO.STR`, com áudio XA |
| Música | CD-DA, faixas 2 a 19 |

## Onde está o código
O executável de boot **é o motor**, diferente dos títulos A, B e C. O resto está dentro do `DIRINFO.`:

| Módulo | Setor inicial × 2048 | Tamanho | Carrega em | Chamadas internas em início de função (base certa / deslocada em `0x1000`) |
|---|---|---|---|---|
| boot | executável | `0x6A000` | `0x80010000` | 489 de 550 / 6 |
| FRONTEND (menus) | `0x146000` | `0x14DD8` | `0x801C4000` | 57 de 57 / 0 |
| GENERAL | `0x15B000` | `0x13000` | `0x801E0000` | 48 de 48 / 0 |
| RESULTS | `0xEEB800` | `0x7EA0` | `0x801C4000` | 12 de 12 / 0 |
| NTSCINTR e NTSCXTRO (vídeos) | `0xE63800`, `0xE85800` | `0x21800` | `0x80100000` | 144 de 169 / 2 |

- FRONTEND e RESULTS se revezam no mesmo endereço.
- Existem versões PAL dos dois executáveis de vídeo. Ficam fora: o disco é NTSC.
- `imagens.json` descreve os cinco módulos; `overlays.json` é o perfil gerado a partir dele.

## Ports que já existem
| Projeto | O que é | Uso para nós |
|---|---|---|
| [destruction-derby-2-recomp](https://github.com/alexbeavs-ps1-ports/destruction-derby-2-recomp) | **recompilação estática com psxrecomp**, v0.3.9 de 21/12/2026, pacote para Windows. Exige a BIOS SCPH-1001. PolyForm Noncommercial | prova de que o caminho funciona: o autor declara que chega ao jogo. Ele não garante o jogo completo nem a fidelidade do som |
| [dd2-psx-decomp](https://github.com/wardboumans/dd2-psx-decomp) | port nativo por descompilação, pacote para Windows de 31/10/2026. Sem licença declarada | referência de comportamento: notas e mapa de funções. **Não copiar código** |

Nenhum dos dois foi executado por nós.

## Riscos
| Tema | O que se sabe | Como tratar |
|---|---|---|
| **Música em CD-DA** | o psxrecomp tem leitura e reprodução (`runtime/src/cdrom.c`, `test_iso_reader_cdda.cpp`); nunca usamos | medir com `audio_stats` (`cd_in`) na etapa 4 e pedir ao usuário para ouvir |
| **BIOS** | o recomp existente só usa a SCPH-1001; nós usamos OpenBIOS | testar no boot. Se falhar, investigar no núcleo; a BIOS original teria de vir do usuário |
| **Vídeos** | são executáveis separados, com MDEC e XA; o título C não tinha vídeo próprio | conferir abertura e final; `fmv_state` |
| Patch `gpu-draw-pacing` | validado só no título C | se faltar ou piscar imagem, comparar com `PSX_GPU_DRAW_PACING` desligado |
| Velocidade | a corrida roda a 29,97 quadros por segundo no original (nota do port descompilado) | 30 na lógica é o normal, não lentidão |
| Memory card | usa os dois cartões | salvar, fechar, reabrir, carregar |
| Jogadores | 1, segundo o recomp existente | não prometer 2 jogadores |
| Espaço no D: | 5,94 GB livres; o `add` copia o disco (cerca de 620 MB) | conferir antes de cada etapa; parar abaixo de 2 GB |

## Builds
Só `quick` e o código nativo. PGO e LTO apenas se o fps ficar abaixo de 60 nesta máquina.

## Pronto quando
| Fase | Critério |
|---|---|
| a | abertura e menu, com imagem e som |
| b | música da faixa certa tocando no menu e na corrida |
| c | corrida e arena do início ao resultado |
| d | 15 min sem travar, cerca de 99% nativo, 59,94 fps |
| e | salvar, fechar, reabrir e carregar |

## Prazo
Sem promessa. Referência medida no título C, na mesma máquina: build `quick` do zero em cerca de 6 min, 15 módulos em 255 s, jogo nativo 20 min depois do pedido do plano, já contando as instalações, que agora não são necessárias. Um bug novo muda isso.
