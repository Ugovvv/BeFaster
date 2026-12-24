# Protocolo 0.1.3

Cesta fixada antes da coleta. Uma família por processo completo em Linux, uma CPU por afinidade, 25% de peso por família. Contagem de palavras de 9,2 MB em UTF-8, produto i32 quadrado de lado 385, BFS de 200 mil vértices e primos abaixo de 1 milhão. Mesmo algoritmo de primos, mesmas entradas e checksums. Duas rodadas de aquecimento descartadas e 21 medidas em ordem embaralhada. O tempo inclui criação e término do processo. RSS máximo por filho em KiB pelo wait4. p95 e p99 pelo posto superior, p99 é o máximo nesta amostra.

O denominador é a mediana da 0.1.3. Usa-se a menor mediana entre G++ e rustc em cada família. Também se calcula o resultado com o controle nativo C (mesmo kernel para matriz e texto). Média geométrica dos quatro fatores. Intervalo percentil de 95% por reamostragem de rodadas pareadas, 3000 réplicas, refazendo a seleção do concorrente. A beta serve apenas como referência histórica. O C++ de texto não valida UTF-8. Nenhuma inferência sobre outras máquinas, BLAS ou carga sustentada.

Separadamente, medir a checagem com 2.000 pares de donos, um comentário de 4 MiB e o build incremental de 600 funções auxiliares num módulo local. Medir cache frio por remoção de produtos locais, quente sem alterações e mudança no corpo alcançável. Registrar espaço em disco dos caches. Manter caches do SO. Rodar na raiz com `taskset -c 2 python3 benchmarks/stable13/run.py` depois de compilar a release e colocar a beta em `target/beta13/bfster`.

## Resultados da versão final

Linux x86-64, Intel Core i7-7500U, GCC e G++ 16.2.1 com -O3 -march=native, rustc 1.98.1 com opt-level 3 e target-cpu native, bfster build --release. [Amostras, versões das ferramentas e memória](results.json). A [primeira coleta](initial.json), anterior ao ajuste do produto f64, fica preservada. A tabela usa a última execução completa. Os dois ensaios usaram o mesmo protocolo. O kernel f64 é estudado separadamente.

| Família | Beta ms | 0.1.3 ms | p95 BF | p99 BF | C++ ms | Rust ms | C ms | Melhor C++ ou Rust / BF |
|---|---:|---:|---:|---:|---:|---:|---:|---:|
| BFS | 10,376 | 10,091 | 11,616 | 11,671 | 8,525 | 13,346 | 7,651 | 0,845× |
| Matriz i32 | 5,098 | 5,087 | 5,726 | 5,795 | 11,142 | 9,601 | 4,788 | 1,887× |
| Primos | 50,687 | 50,458 | 52,877 | 94,258 | 54,118 | 48,083 | 53,304 | 0,953× |
| Palavras | 16,017 | 9,145 | 12,967 | 13,406 | 18,175 | 9,072 | 8,970 | 0,992× |

- Média geométrica frente à melhor referência C++ ou Rust de cada linha **1,108×** com IC 95% de 1,080 a 1,133. A maior contribuição vem da matriz. Apenas essa família venceu as duas referências simultaneamente pela mediana.
- Acrescentando o controle em C à seleção, **0,904×** com IC de 0,878 a 0,924. Em texto e matriz o controle chama as mesmas rotinas da biblioteca. A diferença entre esses executáveis não isola o custo de uma única abstração.
- Frente à beta, **1,160×** com IC de 1,125 a 1,187. A leitura e a contagem de palavras ganharam 1,75×. A primeira coleta deu 1,125× frente a C++ e Rust, 0,877× com o controle e 1,139× frente à beta. Não houve seleção da melhor rodada.

O tamanho da amostra limita a leitura da cauda. As quatro medianas de BF ficaram abaixo de 70 ms. A execução mais lenta de primos ultrapassou o limite. O intervalo só reflete a variação destas rodadas. Repetir em hardware independente, testar outras distribuições de dados e ampliar as famílias antes de generalizar. A meta de 3,1× a 4,2× continua aberta.

### Compilador

| Trabalho | Beta ms | 0.1.3 ms | Beta / 0.1.3 | Pico RSS KiB beta → final |
|---|---:|---:|---:|---:|
| Checagem de 2.000 pares de donos | 65,254 | 12,668 | 5,15× | 8644 → 8536 |
| Checagem de comentário de 4 MiB | 24,179 | 18,927 | 1,28× | 23256 → 7344 |
| Build frio, 600 auxiliares | 53,445 | 57,716 | 0,93× | 28264 → 28400 |
| Mesmo projeto sem edição | 5,222 | 1,158 | 4,51× | 4760 → 2724 |
| Edição de função alcançável | 56,139 | 58,239 | 0,96× | 28496 → 28516 |

Cada medição de build inclui a chamada à CLI e eventual compilação C e link. Verificação do executável ocorre depois da medição. O RSS informado pelo filho inclui a maior marca de seus descendentes aguardados, sem somar processos simultâneos. São nove rodadas frias e nove edições, com 21 para os demais casos. A cache desse projeto passou de 21.013 a 53.556 bytes. O tempo frio subiu 8,0% e o tempo após edição subiu 3,7%. A primeira rodada também apresentou ambas as regressões. A cache de fontes guarda conteúdo e binário, com custo de escrita e leitura adicional. É preciso medir o link isoladamente antes de atribuir a regressão a uma etapa.

### Estudos adicionais fora da média

Execute `python3 benchmarks/stable13/extra.py` na raiz, com Linux, GCC, OpenBLAS LP64 (libopenblaso.so.0) e CPUs lógicas 0 a 3. O estudo de [produto f64](blas.csv) alterna os três métodos e confere cada célula em todas as rodadas. Mesmas entradas inteiras representáveis em double, uma thread, alocação e preenchimento externos ao cronômetro. Inclui inicialização do destino e temporários internos. O produto portátil usa blocos, o AVX2 usa oito acumuladores e preserva a ordem das operações. O OpenBLAS 0.3.29 pode usar operações fundidas. As entradas exatas não demonstram igualdade em todo o domínio f64.

| m × k × n | BF portátil ms | BF AVX2 ms | OpenBLAS ms |
|---|---:|---:|---:|
| 63 × 257 × 511 | 3,195 | 1,255 | 0,526 |
| 385 × 385 × 385 | 22,467 | 6,470 | 2,863 |
| 512 × 512 × 512 | 39,931 | 27,435 | 6,605 |

OpenBLAS venceu nas três formas. A maior distância absoluta apareceu em 512³. Vale investigar conflitos de cache e empacotamento de painéis, mantendo um modo com ordem numérica previsível.

O [pipeline](pipeline.json) submete 128 lotes com 128 tarefas por lote e 2.048 passos por tarefa. O oráculo usa a forma fechada da recorrência modular. Com 1, 2 e 4 workers limitados respectivamente a 1, 2 e 4 CPUs lógicas, as medianas foram 274,09, 103,47 e 64,65 ms. P95 de 321,67, 150,77 e 79,51 ms. P99 de 326,61, 219,91 e 182,69 ms. O computador tem dois núcleos físicos. A afinidade também limita o produtor e a medição inclui criação de threads e transferência. Esses tempos não demonstram escalabilidade linear de CPU ou desempenho de um serviço persistente.
