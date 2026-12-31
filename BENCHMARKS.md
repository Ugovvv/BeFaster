# Desempenho da BeFaster

A [primeira série da beta3.1](BETA14_31.md) compara 19 formatos com OpenBLAS em uma thread. A [revisão da beta3](REVIEW_BETA3.md) mede compilação por objetos sob carga.

A [quinta rodada](BETA14_3_REVIEW.md) distingue latência de edição, verificação, compilação completa e execução. Inclui os [dados brutos](benchmarks/beta3/fifth) de crivo e merge sort no backend C, no x64, em C++ e em Rust.

A [quarta rodada](BETA14_3_NEXT.md) compara builds após uma edição, mede separadamente análise com e sem cache e compara a multiplicação por uma coluna com a revisão anterior. As séries brutas estão em [benchmarks/beta3/round4](benchmarks/beta3/round4/).

A [segunda rodada da beta3](benchmarks/beta3/evolution/README.md) compara o ciclo de edição, LSP e tempo de recompilação por função. A [revisão posterior](BETA14_3_ROBUSTNESS.md) mede o custo de compilar e executar listas grandes em debug.

O [estudo da 0.1.4-beta2](benchmarks/beta14_gc/README.md) mede 12 cenários de coleta, tempo de processo, retenção e pausas. O [levantamento externo](RESEARCH.md) analisa resultados publicados por Blood e Rattle.

O [estudo da 0.1.4-beta1](benchmarks/beta14/README.md) mede a checagem de fontes em sete cargas contra a 0.1.3. O maior ganho observado foi 9,90× em 4.096 empréstimos sequenciais. A mediana subiu 2,47% no teste de 2.000 funções. A comparação de aplicações abaixo pertence à versão anterior.

A [avaliação da 0.1.3](benchmarks/stable13/README.md) cobre quatro aplicações, custos de compilação, RSS, latências de cauda, matriz f64 contra OpenBLAS e processamento em lotes. Os dados brutos incluem a primeira coleta e a coleta final.

A [avaliação da 0.1.3-beta](benchmarks/beta13/README.md) mede multiplicação inteira com 16 linguagens de referência, controle do mesmo kernel em C e compilação incremental com Cargo e Ninja.

Consulte a [avaliação da 0.1.2-beta.2](benchmarks/architecture/README.md) para os novos casos de texto, matrizes, grafos, primos e compilação. As seções a seguir preservam a série histórica.

## Série histórica da 0.1.1

[Relatório interativo local](benchmarks/REPORT.html) · [Gerador da suíte](benchmarks/streams.py) · [Validação e relatório](benchmarks/report.py)

## Séries numéricas em 23/12/2026

A pergunta desta suíte é quanto tempo cada implementação leva para gerar, transformar e escrever uma série de inteiros em decimal. Cruzamos 20 séries com 20 transformações. A primeira rodada usa APIs usuais de saída e a segunda usa conversores especializados. A matriz é a mesma nas duas comparações. Existem **400 casos de uma família**, 371 sequências de saída distintas e três executáveis por rodada. Os casos compartilham código e geram resultados correlacionados. Algumas transformações coincidem sobre certas entradas, como máximo de uma janela e identidade em uma série crescente.

| Comparação | Menor mediana BF | Mediana das medianas BF | C++ | Rust | C++ / BF | Rust / BF |
|---|---:|---:|---:|---:|---:|---:|
| [Padrão](benchmarks/streams-011.json) | 400/400 | 2,323 ms | 10,856 ms | 7,934 ms | 4,687× | 3,435× |
| [Otimizada](benchmarks/streams-011-tuned.json) | 399/400 | 2,343 ms | 4,360 ms | 3,581 ms | 1,787× | 1,548× |

Agrupando por conteúdo e exigindo que **todas** as combinações de cada saída vençam as duas referências, o placar conservador é 371/371 no padrão e 370/371 no otimizado. Em 216 dos 400 casos otimizados, inclusive a execução mais lenta da BeFaster ficou abaixo da mais rápida das duas referências. Os demais casos apresentam alguma sobreposição ou perda. O critério principal é a mediana, não a separação de todas as amostras.

As razões são médias geométricas por par de medianas. Nas 399 vitórias da comparação otimizada, a mediana da BeFaster ficou mais de 5% abaixo da melhor referência. No caso `grid_row/variation`, a mediana do C++ foi 2,712 ms, contra 2,801 da BeFaster e 3,923 do Rust. Uma diferença de mediana em nove amostras pode refletir variação do sistema. Os números não estabelecem superioridade geral da linguagem. As 13 cargas seguintes mostram um resultado diferente.

- Cada execução gera 200 mil amostras em i32, aplica uma transformação e escreve um inteiro por linha. O programa registra os argumentos, o tamanho e o resumo SHA-256 da saída por caso. A validação compara diretamente todos os bytes das três saídas antes da medição. O relatório confere os resumos das saídas entre rodadas. Valores intermediários respeitam i32 para a entrada medida.
- A BeFaster usa a conversão nativa de inteiros em laços release. C++ usa `std::cout` sem sincronização com stdio e sem flush por linha, ou `std::to_chars` com buffer de 64 KiB. Rust usa `writeln!` ou `itoa` 1.0.19 com `BufWriter` de 64 KiB sobre stdout bloqueado. O binário Rust é compilado com `overflow-checks=yes`. O script mostra as fontes e flags das três implementações.
- Um aquecimento por linguagem e nove medidas em ordem embaralhada com semente fixa. A medição inclui início e término do processo, cálculo, conversão e saída em `/dev/null`. Não mede a renderização de um terminal ou escrita persistente em disco. A compilação não entra nesse tempo.
- Preservamos as [medições do primeiro formatador](benchmarks/streams-011-first.json), a [rodada intermediária padrão](benchmarks/streams-011-mixed.json), cujo final coincidiu com compilação local, e a [primeira rodada otimizada](benchmarks/streams-011-tuned-first.json). As tabelas acima usam as repetições finais após a compilação oficial.

## Treze cargas gerais em 23/12/2026

[Dados brutos](benchmarks/20261223T203335Z.json). Cinco builds e 21 execuções por linguagem depois de dois aquecimentos, com validação das saídas. As colunas de linguagens e build são medianas em milissegundos. p95 é a vigésima amostra em ordem crescente. A BeFaster superou C++ em **5/13** medianas e Rust em **7/13**. A média geométrica das razões foi 0,976 para C++ / BF e 1,035 para Rust / BF. A máquina teve carga variável, sem isolamento de CPU. Quatro cargas ficaram abaixo da meta de 70 ms no p95. O beta chegou a nove em outra rodada. Atribuir toda a mudança ao compilador exigiria nova comparação pareada.

| Programa | BeFaster | C++ | Rust | p95 BF | Build BF |
|---|---:|---:|---:|---:|---:|
| [primes](benchmarks/primes.bfster) | 186,513 | 324,027 | 323,059 | 193,754 | 63,018 |
| [square](benchmarks/square.bfster) | 200,587 | 178,895 | 221,490 | 410,148 | 60,239 |
| [sequence](benchmarks/sequence.bfster) | 64,659 | 95,825 | 62,377 | 198,850 | 304,413 |
| [trial_div](benchmarks/trial_div.bfster) | 58,325 | 43,371 | 48,020 | 70,698 | 100,063 |
| [trial_square](benchmarks/trial_square.bfster) | 65,024 | 52,700 | 66,628 | 204,535 | 98,321 |
| [sieve](benchmarks/sieve.bfster) | 5,405 | 4,746 | 5,775 | 6,602 | 82,453 |
| [prefix_div](benchmarks/prefix_div.bfster) | 87,576 | 115,986 | 82,291 | 165,984 | 121,004 |
| [prefix_square](benchmarks/prefix_square.bfster) | 59,517 | 43,440 | 64,730 | 84,210 | 305,852 |
| [merge](benchmarks/merge.bfster) | 15,692 | 11,448 | 12,818 | 21,076 | 143,715 |
| [stack](benchmarks/stack.bfster) | 5,651 | 5,417 | 5,228 | 5,935 | 89,046 |
| [parallel_primes](benchmarks/parallel_primes.bfster) | 155,623 | 210,476 | 222,250 | 224,545 | 185,889 |
| [parallel_square](benchmarks/parallel_square.bfster) | 127,860 | 75,412 | 95,318 | 177,105 | 143,164 |
| [parallel_wheel](benchmarks/parallel_wheel.bfster) | 38,064 | 42,390 | 43,501 | 52,052 | 102,608 |

### Segunda medição geral

Na [repetição com menor carga inicial do sistema](benchmarks/20261223T204153Z.json), o placar das medianas permaneceu em 5/13 contra C++ e 7/13 contra Rust. As razões geométricas foram 0,928 e 1,026. **9/13** passaram no p95. As quatro cargas de tentativa com todos os divisores continuam acima de 70 ms. A diferença entre as rodadas mostra que o p95 ainda varia bastante neste ambiente. A tabela traz as medianas da segunda rodada e os dois percentis da BeFaster em ms.

| Programa | BeFaster | C++ | Rust | p95 BF 1 | p95 BF 2 |
|---|---:|---:|---:|---:|---:|
| primes | 186,928 | 323,033 | 322,914 | 193,754 | 193,973 |
| square | 186,679 | 167,277 | 204,792 | 410,148 | 193,472 |
| sequence | 38,555 | 39,497 | 35,099 | 198,850 | 39,799 |
| trial_div | 56,145 | 41,621 | 46,439 | 70,698 | 56,945 |
| trial_square | 59,566 | 49,351 | 61,143 | 204,535 | 65,832 |
| sieve | 4,772 | 4,145 | 4,936 | 6,602 | 5,143 |
| prefix_div | 44,854 | 49,527 | 42,533 | 165,984 | 46,906 |
| prefix_square | 56,319 | 42,209 | 62,214 | 84,210 | 57,585 |
| merge | 15,699 | 11,527 | 13,131 | 21,076 | 24,865 |
| stack | 5,902 | 5,450 | 5,271 | 5,935 | 6,244 |
| parallel_primes | 98,848 | 132,232 | 141,519 | 224,545 | 128,651 |
| parallel_square | 127,225 | 72,851 | 94,612 | 177,105 | 150,376 |
| parallel_wheel | 37,211 | 38,667 | 40,920 | 52,052 | 51,546 |

## Compilação e GC em comparação pareada

[Script](benchmarks/upgrade.py) e [medições](benchmarks/upgrade-011.json). Os executáveis do compilador são os da 0.1.1-beta local e da 0.1.1. Os builds foram completos, sem cache incremental, duas rodadas de aquecimento e nove medições com GCC em release. Os tempos do programa de consulta usam 21 execuções. Em todas as comparações o script confere a saída.

| Caso | Beta | 0.1.1 |
|---|---:|---:|
| Compilar 600 funções com uma alcançável além de main | 72,468 ms | 56,012 ms |
| Compilar merge sort | 106,747 ms | 103,215 ms |
| Compilar programa de referências fracas | 108,340 ms | 124,341 ms |
| Executar 32.768 buscas sobre 4.096 nós | 283,053 ms | 1,534 ms |

O C emitido no caso de 600 funções caiu de 137.102 para 6.206 bytes. A nova tabela de referências fracas aumentou o custo do build nesse exemplo, com ganho de 184,49× no tempo do programa. O perfil separado registrou p50 de 1.174 ns, p95 de 1.198 ns e p99 de 2.150 ns para 3.125 coletas de ciclos pequenos. A cadeia de 20.001 nós chegou a uma pausa máxima de 896.214 ns em 12 coletas. Essas medições incluem o custo de instrumentação e dependem do tamanho do conjunto vivo.

## Reproduzir

```sh
cargo build --locked --release
python3 benchmarks/streams.py --generate target/fontes
python3 benchmarks/streams.py --tuned --generate target/fontes-otimizadas
python3 benchmarks/streams.py --output target/padrao.json
python3 benchmarks/streams.py --tuned --output target/otimizada.json
python3 benchmarks/report.py
python3 benchmarks/run.py
python3 benchmarks/summary.py benchmarks/20261223T203335Z.json
python3 benchmarks/summary.py benchmarks/20261223T204153Z.json
python3 benchmarks/upgrade.py target/beta-final/bfster --candidate target/previous/bfster --output target/recheck-011.json
```

O gerador do relatório usa os arquivos salvos na pasta benchmarks. O último comando requer uma cópia do compilador beta anterior. Neste workspace ela está no diretório local indicado. O experimento otimizado usa a fonte de `itoa` já baixada por Cargo. Host Intel Core i7-7500U, Linux x86-64, GCC e G++ 16.2.1, rustc 1.98.1. Os scripts gravam versões e opções em cada rodada comparativa.

---

## Histórico da BeFaster 0.1.1-beta

## Rodada de 22/12/2026 às 22h25 em São Paulo

**9 de 13 cargas com p95 abaixo de 70 ms.** A BeFaster teve mediana inferior à do C++ em cinco cargas e à do Rust em oito. A média geométrica das razões de tempo de referência sobre BeFaster ficou em 0,963 para C++ e 1,070 para Rust. C++ foi mais rápido no agregado. Dez cargas são variantes de contagem de primos. Os resultados descrevem esses programas e esta máquina.

Os tempos são em milissegundos. As colunas de linguagens mostram medianas de execução com criação do processo e captura da saída. A coluna Build BF é a mediana de compilação com link, sem cache incremental. O p95 corresponde à vigésima observação em ordem crescente entre 21 amostras.

| Carga | BeFaster | C++ | Rust | p95 BF | Build BF | p95 < 70 |
|---|---:|---:|---:|---:|---:|---|
| [primes](benchmarks/primes.bfster) | 163,738 | 318,999 | 318,229 | 168,442 | 53,446 | não |
| [square](benchmarks/square.bfster) | 184,448 | 164,538 | 202,141 | 185,705 | 62,986 | não |
| [sequence](benchmarks/sequence.bfster) | 38,261 | 39,162 | 34,845 | 38,661 | 49,834 | sim |
| [trial_div](benchmarks/trial_div.bfster) | 55,140 | 40,741 | 45,525 | 56,312 | 76,497 | sim |
| [trial_square](benchmarks/trial_square.bfster) | 58,940 | 48,584 | 60,191 | 61,006 | 64,026 | sim |
| [sieve](benchmarks/sieve.bfster) | 4,616 | 3,838 | 4,876 | 4,938 | 66,876 | sim |
| [prefix_div](benchmarks/prefix_div.bfster) | 39,768 | 48,842 | 41,832 | 40,254 | 65,827 | sim |
| [prefix_square](benchmarks/prefix_square.bfster) | 43,671 | 41,345 | 60,282 | 46,224 | 62,798 | sim |
| [merge](benchmarks/merge.bfster) | 13,957 | 10,654 | 12,277 | 14,179 | 97,243 | sim |
| [stack](benchmarks/stack.bfster) | 6,003 | 5,197 | 5,125 | 6,225 | 75,553 | sim |
| [parallel_primes](benchmarks/parallel_primes.bfster) | 92,895 | 122,612 | 131,388 | 102,378 | 77,268 | não |
| [parallel_square](benchmarks/parallel_square.bfster) | 112,608 | 66,597 | 86,211 | 135,413 | 77,301 | não |
| [parallel_wheel](benchmarks/parallel_wheel.bfster) | 36,143 | 40,781 | 42,576 | 61,441 | 82,330 | sim |

### Leitura dos resultados

- As nove primeiras cargas preservam o código de entrada anterior. Os dois controles de divisão por tentativa ainda excedem 70 ms. A versão com prefixo e quadrado passou de 56,898 para 43,671 ms de mediana entre rodadas. A medição não isola o efeito de alterações individuais do compilador.
- `stack` acumula distâncias ao próximo elemento maior ou igual em um milhão de amostras usando uma pilha monotônica. A referência Python calcula o resultado 7.748.623 com pares valor e índice. C++ e Rust foram mais rápidos.
- As três últimas versões dividem o intervalo de um milhão de candidatos em blocos de 2.048, distribuídos ciclicamente entre quatro threads, com o chamador na conta. Todas verificam 78.498 primos. `parallel_primes` teve a menor mediana entre as três linguagens para divisão. Em `parallel_square`, o tempo de BeFaster foi 1,69 vez o de C++. A causa precisa de investigação.
- `parallel_wheel` filtra 2 e 3 e testa candidatos a divisor da forma 6k ± 1. A redução de 163,738 para 36,143 ms frente a `primes` equivale a 4,53× combinando algoritmo e paralelismo. A mediana nessa linha foi menor que as outras duas, mas os intervalos bootstrap de 95% das razões incluem 1, de 0,798 a 1,347 para C++ e de 0,876 a 1,414 para Rust. O p95 de C++ foi melhor nessa carga.

### Memória e recompilação

[Experimento separado](benchmarks/memory.py) com [amostras e contadores](benchmarks/memory-20261223T012555Z.json). Os tempos vêm de binários sem instrumentação. Os contadores são de uma execução separada com `BF_STATS`. Pico é a soma máxima de bytes solicitados ao alocador pelo runtime. Cópias incluem transferências por realocação e criação de strings. O relatório não mede RSS, todo o tráfego de memória nem a duração de pausas individuais.

| Variante | Mediana ms | p95 ms | Alocações | Pico em bytes | Bytes copiados | Bytes ao sair |
|---|---:|---:|---:|---:|---:|---:|
| external | 68,715 | 85,162 | 2000000 | 5120 | 0 | 0 |
| inline | 41,384 | 47,136 | 1000000 | 5120 | 0 | 0 |
| growing | 4,988 | 5,228 | 19 | 6291456 | 4194288 | 0 |
| reserved | 2,975 | 4,081 | 1 | 4000000 | 0 | 0 |
| merge | 11,810 | 12,741 | 2 | 1600000 | 0 | 0 |
| build | 105,617 | 124,942 | — | — | — | — |
| incremental | 2,680 | 3,341 | — | — | — | — |

- `external` e `inline` criam 500 mil pares de nós em ciclo. O controle com `BF_GC_EXTERNAL_EDGES` usa buffers separados. Guardar até duas ligações no nó reduziu a mediana em 39,8% e cortou pela metade as alocações. Ambos recuperaram um milhão de nós em 15.625 coletas. O pico foi igual nessa carga. Folhas sem ligações pagam pelos dois ponteiros internos.
- `growing` e `reserved` inserem um milhão de inteiros. Reservar antecipadamente reduziu as alocações de 19 para uma e eliminou 4.194.288 bytes copiados por crescimento.
- `merge` usa dois buffers de 200 mil inteiros. Os contadores de cópia excluem as atribuições de elementos feitas pelo algoritmo.
- `build` e `incremental` usam o mesmo merge sort com o binário já presente. `--incremental` reutilizou a saída em todas as repetições sem alteração, reduzindo o tempo por um fator de 39,4. O ganho só se aplica a builds repetidos compatíveis.

### Reprodução

```sh
cargo build --locked --release
python3 benchmarks/run.py
python3 benchmarks/summary.py benchmarks/20261223T012541Z.json
python3 benchmarks/memory.py
```

O comando de resumo acima lê a rodada registrada neste arquivo. Substitua o nome pelo JSON recém-gerado para outra rodada. A suíte usa um Intel Core i7-7500U, Linux x86-64, GCC e G++ 16.2.1 e rustc 1.98.1. Cinco builds por linguagem, strip, dois aquecimentos, 21 execuções por carga, ordem embaralhada e saída validada em cada execução. Para threads, a CLI acrescenta `-pthread`, também passado a G++. Rust usa threads da biblioteca padrão. O resumo usa 10 mil reamostragens independentes por comparação. Frequência, temperatura e outras tarefas não foram isoladas.

[Amostras da rodada completa](benchmarks/20261223T012541Z.json) e [rodada intermediária](benchmarks/20261223T012209Z.json). Na intermediária, `trial_div` excedeu a meta, com p95 de 82,464 ms. Variações entre rodadas impedem tratar uma única passagem como garantia.

---

## Histórico da primeira iteração do beta

Os arquivos brutos anteriores conservam a identificação local 0.2.0. O texto a seguir descreve a rodada de nove cargas anterior à reclassificação.

**Meta local de execução** — p95 estritamente inferior a 70 ms por carga no Linux x86-64 desta máquina. É a vigésima observação em ordem crescente de 21 amostras. O tempo inclui criação e término do processo e captura de stdout. Compilação é medida à parte. Sete das nove cargas atingiram a meta nesta rodada. Os dois primeiros programas originais continuam acima do limite.

## Resultados em 22/12/2026, horário de São Paulo

Valores em milissegundos. As três primeiras colunas numéricas são medianas de execução. As duas últimas medidas de BeFaster são p95 da execução e mediana do build com link.

| Carga | BeFaster | C++ | Rust | p95 BF | Build BF | p95 < 70 |
|---|---:|---:|---:|---:|---:|---|
| [primes](benchmarks/primes.bfster) | 166,858 | 323,086 | 322,751 | 181,063 | 61,965 | não |
| [square](benchmarks/square.bfster) | 187,662 | 167,851 | 206,395 | 205,120 | 77,414 | não |
| [sequence](benchmarks/sequence.bfster) | 38,635 | 39,604 | 35,289 | 39,947 | 64,903 | sim |
| [trial_div](benchmarks/trial_div.bfster) | 56,237 | 41,580 | 46,401 | 57,401 | 85,842 | sim |
| [trial_square](benchmarks/trial_square.bfster) | 60,228 | 49,682 | 61,415 | 64,965 | 79,808 | sim |
| [sieve](benchmarks/sieve.bfster) | 4,757 | 4,320 | 4,968 | 5,116 | 69,162 | sim |
| [prefix_div](benchmarks/prefix_div.bfster) | 44,801 | 50,019 | 42,626 | 50,746 | 82,325 | sim |
| [prefix_square](benchmarks/prefix_square.bfster) | 56,898 | 42,380 | 62,723 | 63,645 | 72,500 | sim |
| [merge](benchmarks/merge.bfster) | 14,649 | 11,057 | 12,841 | 15,323 | 115,011 | sim |

Em três das nove linhas a mediana BeFaster ficou abaixo da de C++ e em cinco abaixo da de Rust. Nas nove linhas, a média geométrica da razão de tempos de referência sobre BeFaster foi 0,948 para C++ e 1,051 para Rust. Valores abaixo de 1 favorecem a referência. Sete linhas contam primos, logo esta média dá peso muito alto a uma única família de problemas. As metas gerais da missão seguem abertas.

### O que mudou

- `primes`, `square` e `sequence` mantêm os programas e entradas da versão 0.1. As duas primeiras fazem divisão por tentativa com todos os divisores inteiros. A terceira executa 10 milhões de passos de uma sequência modular.
- `trial_div` e `trial_square` guardam os primos encontrados até 1.000 e só testam esses divisores. O array tem capacidade para 1.000 inteiros e tamanho útil passado separadamente. A raiz de cada candidato abaixo de 1 milhão é inferior a 1.000. A versão com quadrado cabe em i32.
- `prefix_div` e `prefix_square` passam uma fatia do prefixo preenchido, com tamanho integrado. Os equivalentes usam span em C++ e slice em Rust. Essa representação permite retirar uma verificação do laço crítico da BeFaster. [Medição isolada do frontend](OPTIMIZATION.md).
- `sieve` usa o crivo de Eratóstenes e um milhão de flags de um byte. Troca divisões por marcações em memória. A contagem esperada para todos os algoritmos de primos é 78.498. A diferença frente aos programas originais inclui a troca de algoritmo.
- `merge` ordena 200 mil inteiros usando duas alocações principais e fatias recursivas. Cada versão valida a ordem e imprime o checksum 355567, calculado de forma independente com sorted em Python.

### Como repetir

```sh
cargo build --release --locked
python3 benchmarks/run.py
python3 benchmarks/summary.py benchmarks/20261223T001218Z.json
python3 benchmarks/frontend.py
bfster bench benchmarks/prefix_div.bfster --runs 21 --goal-ms 70 --expect 78498 --json
```

O primeiro script gera outro JSON com data UTC. Passe o novo caminho a summary.py para obter as razões e intervalos bootstrap. Cada rodada usa cinco builds por linguagem, strip, dois aquecimentos e 21 medições em ordem embaralhada com semente fixa. A saída de cada execução é validada. O comando bench isolado mede um executável sem a etapa de strip da suíte comparativa. Não há controle de frequência da CPU nem isolamento de tarefas do sistema.

Máquina e flags principais são as da rodada anterior, com GCC/G++ 16.2.1 e rustc 1.98.1 em Intel Core i7-7500U. Os dados incluem medições individuais, medianas, MAD, p95, tamanhos após strip, versões e comandos. [Rodada intermediária com seis casos](benchmarks/20261223T000803Z.json) e [rodada com nove casos](benchmarks/20261223T001218Z.json). Novas comparações devem preservar os controles e distinguir mudanças de algoritmo de melhorias de compilação.

---

## Histórico da versão 0.1 — 22/12/2026

**As metas gerais permanecem abertas.** São duas famílias de microbenchmarks. Duas variantes do mesmo problema têm peso grande na média. Os números abaixo medem tempo de processo completo com inicialização e uma linha de saída. Não isolam throughput, latência interna ou custo de startup.

### Resultados de 0.1

Valores em ms por execução, mediana ± desvio absoluto mediano (MAD). Cada linha abaixo usa a mesma saída validada nas três linguagens.

| Trabalho | BeFaster | C++ | Rust |
|---|---:|---:|---:|
| Primos abaixo de 1 milhão, divisão | 178,643 ± 2,387 | 344,428 ± 5,685 | 351,015 ± 5,813 |
| Mesmos primos, quadrado | 206,032 ± 5,200 | 180,209 ± 3,122 | 220,732 ± 3,129 |
| Sequência de 10 milhões de passos | 39,745 ± 0,973 | 41,346 ± 1,351 | 37,146 ± 1,222 |

A razão é a mediana do tempo de referência dividida pela mediana BeFaster. Valores abaixo de 1 indicam regressão. Intervalos percentis de 95% com dez mil reamostragens independentes por linguagem e semente 42. São descritivos e não corrigem correlação temporal, carga externa ou frequência dinâmica.

| Trabalho | C++ / BeFaster | Rust / BeFaster |
|---|---:|---:|
| Divisão | 1,928 [1,879–1,983] | 1,965 [1,901–1,987] |
| Quadrado | 0,875 [0,850–0,936] | 1,071 [1,034–1,096] |
| Sequência | 1,040 [0,987–1,072] | 0,935 [0,871–0,968] |
| Média geométrica das três razões | 1,206 | 1,253 |

No laço original com `d <= n / d`, a inspeção de `objdump -d` encontrou uma divisão inteira para quociente e resto no ELF BeFaster e duas nas versões C++ e Rust. É uma diferença de geração de código neste caso. O controle usa `d * d <= n`. O maior divisor testado é no máximo 1.000, então o produto cabe em i32. Com essa alteração, C++ vence nesse teste. Na sequência modular o laço BeFaster e o C++ tiveram as mesmas instruções centrais. Rust teve a melhor mediana. A próxima investigação é a análise de intervalos para eliminar verificações redundantes somente com prova dos limites.

| Build limpo de um arquivo, mediana em ms | BeFaster | C++ | Rust |
|---|---:|---:|---:|
| Divisão | 78,073 | 139,448 | 120,152 |
| Quadrado | 70,600 | 129,844 | 112,696 |
| Sequência | 60,905 | 127,277 | 102,410 |

Os binários depois de `strip --strip-all` mediram 10.904, 10.904 e 10.928 bytes na BeFaster, 10.928 bytes nos três de C++ e 350.824, 351.088 e 350.880 bytes no Rust. A quantidade de biblioteca padrão embutida varia entre toolchains. O tamanho isolado do ELF não mede o conjunto de dependências da distribuição.

### Método da versão 0.1

Linux x86-64, Intel Core i7-7500U, glibc 2.43, GCC/G++ 16.2.1, rustc 1.98.1. Para cada caso, cinco compilações com link e remoção prévia da saída, sem limpar o cache do sistema. Dois aquecimentos e quinze execuções medidas por linguagem. Ordem pseudoaleatória dentro de cada rodada. Sem pinagem de CPU, LTO ou flags específicas de CPU. Os resultados brutos incluem comandos e versões.

- BeFaster 0.1.0 release com GCC, `-std=c11 -ffp-contract=off -O3 -DNDEBUG`.
- C++20 com `-O3 -DNDEBUG`. Os limites fixos mantêm as operações dentro das faixas. Na sequência o produto é inferior a 104 trilhões e cabe no inteiro de 64 bits.
- Rust com `-C opt-level=3 -C overflow-checks=yes`.

```sh
cargo build --release --locked
python3 benchmarks/summary.py benchmarks/20261222T233655Z.json
```

O script de resumo também aceita as rodadas anteriores. Fontes em [benchmarks](benchmarks/). Dados do [ensaio inicial](benchmarks/20261222T233051Z.json), [controle com quadrado](benchmarks/20261222T233211Z.json) e [rodada final](benchmarks/20261222T233655Z.json). A variação entre rodadas é relevante. Na segunda, por exemplo, a mediana da compilação de primos com divisão foi 170,77 ms na BeFaster e 141,84 ms no C++.

As [metas da missão](design/MISSAO.md) exigem mais famílias, projetos médios, incrementais, memória, alocações, energia, arquivos, coleções, concorrência e aplicações reais. O [Benchmarks Game](https://benchmarksgame-team.pages.debian.net/benchmarksgame/) é uma referência para selecionar novos problemas após o suporte a coleções. Não houve execução dessa suíte externa.

## 0.1.2-beta em comparação com 0.1.1

No programa de referências fracas, o custo histórico de 124,341 ms motivou a separação do GC. Para avaliar a mudança, medi novamente os dois compiladores na mesma sessão, com GCC, release, sem cache incremental, duas rodadas de aquecimento, ordem embaralhada e verificação de saída. Cada coluna apresenta medianas em ms. O primeiro ensaio permitiu escalonamento livre. O segundo fixou o processador lógico 2 para reduzir a variação.

| Carga | 0.1.1 livre | beta livre | 0.1.1 fixo | beta fixo |
|---|---:|---:|---:|---:|
| Build de 600 auxiliares | 104,993 | 102,505 | 69,171 | 71,012 |
| Build de merge | 163,190 | 176,226 | 116,881 | 117,459 |
| Build de weak_lookup | 150,761 | 78,331 | 140,460 | 70,550 |
| Execução de weak_lookup | 1,647 | 1,605 | 1,504 | 1,461 |

O build de referências fracas caiu 49,8% no ensaio fixo. O build de merge foi 8,0% mais lento no livre e 0,5% mais lento no fixo. Os demais tempos não demonstram ganho geral. A execução inclui lançamento do processo. As nove amostras por build e 21 por execução estão no [primeiro ensaio](benchmarks/upgrade-012-first.json) e no [ensaio fixo](benchmarks/upgrade-012.json). A contagem de bytes em `c_bytes` corresponde ao C autônomo de `--emit-c`, que inclui a implementação do GC. Nenhum desses ensaios compara a beta com Rust ou C++.

```sh
python3 benchmarks/upgrade.py target/previous/bfster --output target/livre.json
taskset -c 2 python3 benchmarks/upgrade.py target/previous/bfster --output target/fixo.json
```
