# Ciclo de edição da beta3

Resultados locais, em milissegundos, para Linux x86-64, i7-7500U, CPU lógica 2, GCC 16.2.1. Os JSON preservam as amostras em nanossegundos. Base `c4bf0ae`, candidata `eb4a79c`, ambas release com `body-parser`. O texto de versão continua beta2. Use o SHA-256 do executável para distinguir compilações. Esta fotografia antecede as correções posteriores de robustez.

## Edição com uma função importada alcançável em 600

`build --release --incremental`, cinco aquecimentos, 101 observações por cenário e sessão. O [gerador](../build.py) verifica o valor do executável. O tempo inclui iniciar o processo. Frio significa cache do projeto vazio, sem limpar o cache de páginas do SO.

| Sessão | Frio p50 | Sem edição p50 | Corpo p50 | Corpo p95 | Corpo p99 |
|---|---:|---:|---:|---:|---:|
| [Base inicial](before.json) | 53,689 | 2,607 | 53,689 | 64,194 | 71,054 |
| [A](edit-a.json) | 47,002 | 2,663 | 47,245 | 52,982 | 58,047 |
| [Repetição da base](edit-repeat.json) | 51,347 | 2,651 | 50,911 | 83,830 | 92,992 |
| [B](edit-b.json) | 47,953 | 2,685 | 48,108 | 72,649 | 97,796 |
| [C](edit-c.json) | 47,150 | 2,657 | 47,437 | 58,925 | 62,875 |

As três sessões da candidata ficaram abaixo de 100 ms no p95. A dispersão entre sessões é relevante. O caminho sem edição não melhorou de maneira consistente. Cada sessão é uma repetição local, sem inferência de superioridade sobre outras linguagens.

## De onde veio o ganho

O [perfil](../phases.py) separa os tempos internos do tempo externo do processo, com 3 aquecimentos e 21 medições. Cada célula mostra p50 / p95. `locations` associa posições de funções importadas aos arquivos de origem.

| Revisão | Funções | locations | Processo |
|---|---:|---:|---:|
| [Instrumentação 74d12db](pre-profile.json) | 600 | 3,413 / 4,026 | 51,666 / 65,486 |
| [Passagem única b4b5ec3](post-profile.json) | 600 | 0,193 / 0,403 | 50,181 / 68,886 |
| Instrumentação | 2.400 | 52,318 / 53,411 | 112,340 / 113,999 |
| Passagem única | 2.400 | 0,985 / 2,094 | 61,524 / 116,641 |
| [Candidata](phases-final.json) | 2.400 | 0,906 / 0,971 | 59,350 / 63,411 |

A mediana da etapa isolada melhorou cerca de 53 vezes em 2.400 funções. O p95 de processo piorou na primeira comparação. A repetição seguinte teve cauda menor. Ainda predominam compilador C e linkedição, com mediana conjunta de 40,48 ms nesse último ensaio.

O [experimento do editor](../editor.py) intercala dois servidores residentes. Após cinco aquecimentos, 41 edições de mesmo tamanho em dependência com 600 funções, de `didChangeWatchedFiles` até o diagnóstico vazio publicado. [Base 6,371 / 6,520 ms e candidata 3,288 / 3,460 ms](lsp.json). Não inclui interface gráfica, debounce do editor nem detecção do SO.

## Quando separar objetos vale a pena

[32 auxiliares alcançáveis mais main](../units.py), uma edição de tamanho fixo em f7, ordem embaralhada com semente 143, primeira compilação isolada, três aquecimentos e 21 observações. O teste exige 32 acertos e uma recompilação por edição e confere a saída de ambas as estratégias.

| Ensaio | Modo | Primeira compilação, n=1 | Edição p50 / p95 | Binário em bytes |
|---|---|---:|---:|---:|
| [40846f8](units.json) | incremental | 118,27 | 99,95 / 101,50 | 13.008 |
| 40846f8 | units | 974,15 | 59,52 / 62,60 | 14.728 |
| [Candidata](units-final.json) | incremental | 117,69 | 96,49 / 101,83 | 13.008 |
| Candidata | units | 762,12 | 57,42 / 62,18 | 14.728 |

Na segunda sessão a mediana caiu 40,5%. Com os tempos observados, seriam necessárias cerca de 17 edições como essa para recuperar o custo inicial adicional. A separação pode impedir inlining entre funções e o ensaio não mede o desempenho do programa gerado. Por isso `--units` permanece opcional.

## Reprodução

Compile as duas revisões em diretórios separados. Guarde os caminhos absolutos em `BASE` e `BF`. Escolha uma CPU disponível na máquina.

```sh
cargo build --release --locked --features body-parser --bin bfster
taskset -c 2 python3 benchmarks/beta3/build.py "$BF"
taskset -c 2 python3 benchmarks/beta3/phases.py "$BF"
taskset -c 2 python3 benchmarks/beta3/editor.py "$BASE" "$BF"
taskset -c 2 python3 benchmarks/beta3/units.py "$BF"
```

## Conferência após a revisão de robustez

A revisão `f29d059` foi recompilada com a mesma feature e medida após a suíte local. O [estudo de listas](../../../BETA14_3_ROBUSTNESS.md) tem [execução inicial](literals-10k.json) e [repetição](literals-repeat.json) próprias para isolar a mudança de emissão.

| Protocolo | Referência p50 / p95 | Candidata p50 / p95 |
|---|---:|---:|
| [Edição, 600 funções](build-f29d059.json) | [Base repetida](edit-repeat.json) 50,911 / 83,830 | 51,594 / 59,246 |
| [LSP com intercalação](editor-f29d059.json) | 6,619 / 7,351 | 3,439 / 4,500 |
| [Edição, 33 funções alcançáveis](units-f29d059.json) | incremental 104,808 / 121,204 | units 61,282 / 67,336 |

No primeiro cenário a mediana ficou ligeiramente acima da repetição da base. A meta de p95 abaixo de 100 ms permaneceu satisfeita. O p99 foi 71,118 ms. Sem alterações, 2,679 / 3,194 ms. O cenário com 33 funções compara dois modos do mesmo compilador. Na primeira compilação, uma amostra por modo, foram 100,64 ms com incremental e 875,85 ms com units. Nas edições seguintes, 32 dos 33 objetos reaproveitados reduziram a mediana em 41,5%. Esta sessão exigiria aproximadamente 18 edições equivalentes para amortizar a diferença. O modo convencional passou de 100 ms no p95 nesse programa. Para isolar a estratégia de cache de outras alterações, use o mesmo binário para ambos os modos.
