# Evidências da 0.1.3-beta

[Todos os tempos, fatores e intervalos](TABLES.md) · [Dados de execução](results.json) · [Dados de compilação](compile.json)

Ambiente local Linux x86-64, Intel Core i7-7500U. As dez linguagens antes pendentes participaram com as outras seis referências. Os ensaios de execução são uma única família de produto matricial inteiro. Não há evidência de 320 vitórias independentes ou de superioridade geral de 210–320%. Isso exigiria uma vazão relativa de 3,1–4,2× com tarefas equivalentes, verificadas em várias famílias e máquinas.

## Multiplicação de matrizes

| Mediana em ms | 224 × 224 | 385 × 385 |
|---|---:|---:|
| BeFaster 0.1.2-beta.2 | 12,529 | 56,142 |
| BeFaster 0.1.3-beta | 1,692 | 5,183 |
| C chamando o mesmo kernel | 1,628 | 5,056 |
| Zig | 1,794 | 8,279 |
| Fortran | 2,661 | 8,955 |
| C | 2,587 | 10,792 |
| C++ | 3,633 | 11,323 |
| Rust | 4,437 | 9,980 |

A beta reduziu o tempo em fatores de 7,40× e 10,83× frente à anterior. O ganho mediano sobre C++ foi de 2,15× e 2,18×. Contra Rust foram 2,62× e 1,93×. Contra Zig, a implementação convencional mais rápida, foram 1,06× e 1,60×. No tamanho menor, o intervalo contra Zig inclui empate. A chamada direta em C ao mesmo kernel teve mediana ligeiramente menor nos dois tamanhos, com intervalos que incluem empate. O resultado sustenta a melhoria da biblioteca e deixa aberta a meta de 2× contra a referência mais rápida.

O ensaio cria as duas entradas em tempo de execução com os restos da divisão do índice linear por 7 e por 5. Inclui alocação, inicialização, produto, soma, saída e término do processo. São duas rodadas iniciais descartadas e 15 medidas por implementação e tamanho, com ordem aleatória por rodada e semente fixa. Uma soma de referência Python usa as somas das colunas de A multiplicadas pelas somas das linhas de B. Cada processo deve imprimir 67435424 ou 342399750 conforme o tamanho. O [teste por célula](../../tests/matrix13.py) é independente dessas somas.

As implementações convencionais percorrem i, k, j ou a ordem contígua equivalente. BeFaster usa a biblioteca com quatro linhas por bloco e, quando provado seguro, empacotamento de pares i16 e acumulação i32 com AVX2. [O controle C](control.c) reutiliza esse algoritmo. Os dados pequenos favorecem o empacotamento. A margem pode desaparecer com valores mais amplos. OCaml e TypeScript usam suas representações de inteiros ou números usuais. Há diferenças de checagem e de alocação. As medidas de Julia, Java, Kotlin, C# e TypeScript incluem inicialização das respectivas VMs. O ensaio não compara servidores aquecidos, BLAS, GPU ou o melhor algoritmo possível em cada linguagem.

Os controles BF-previous e BF-unpacked são a beta anterior e uma compilação intermediária sem empacotamento. O segundo é opcional e o binário intermediário não é distribuído. [Primeira rodada](before-packing.json), [primeira versão com pares](packed-first.json) e [rodada com o núcleo de referência](packed-reference.json) foram preservadas. A tabela principal usa a última rodada, com o núcleo autocompilado. O binário matricial obtido após o último ajuste de cache foi comparado byte a byte com o medido.

## Compilação incremental

| Mediana em ms | Sem edição | Edição de função sem uso | Edição que muda a saída |
|---|---:|---:|---:|
| BeFaster 0.1.2-beta.2 | 6,007 | 7,516 | 65,151 |
| BeFaster 0.1.3-beta | 1,175 | 5,407 | 62,142 |
| Rust e Cargo | 20,734 | 104,817 | 125,019 |
| C++ e Ninja | 2,341 | 118,030 | 127,810 |

Esta rodada foi feita após a implementação dos dois níveis de cache e antes da adição de try e da regeneração automática no build. O teste gera 600 auxiliares e chama uma delas num programa de uma unidade. Primeiro constrói os executáveis. Cada cenário descarta duas rodadas. São 31 amostras sem alteração e 21 por cenário de edição. A ordem muda a cada rodada. A afinidade de todos os processos foi fixada na CPU lógica 2. O relógio inclui o driver e a ferramenta de build. A edição do arquivo fica fora do tempo. Cada executável é verificado após a cronometragem. Cargo usa release com incremental habilitado, sem dependências e offline. Ninja chama G++ com -O3. BeFaster usa release com --incremental e o destino padrão.

No primeiro cenário, a redução frente à beta anterior foi de 5,11×. No segundo, a análise ainda roda, mas o C permanece idêntico e o segundo nível de cache poupa o backend. Cargo e Ninja têm granularidades e políticas de invalidação diferentes. Na edição com efeito, a razão mediana foi 2,01× contra Cargo e 2,06× contra Ninja. Os intervalos incluem valores abaixo de 2. A diferença frente à beta anterior nesse cenário é inconclusiva. O programa favorece remoção de código morto e não representa builds grandes com todas as funções ativas. [Rodada preliminar](compile-reference.json) e [rodada anterior ao segundo nível](compile-first-seed.json) usaram duas cargas, sem fixar a CPU, e mostraram oscilação entre melhoria e regressão. Não foram agregadas à tabela final.

## Reprodução no repositório Linux

É preciso ter os compiladores listados em [results.json](results.json), com os nomes de executáveis de [build.sh](build.sh), além de Python 3, Ninja e Cargo. O script suporta as ferramentas instaladas no PATH e as extraídas localmente nesta máquina. A árvore de ferramentas em target/tools13 não faz parte da distribuição. A compilação comparativa requer o bfster da 0.1.2-beta.2 em target/beta122/bfster. Para a matriz isolada ele é opcional. Use uma pasta target/matrix13 limpa para não misturar binários intermediários.

```sh
cargo build --release --locked
# Apenas nesta área de trabalho, se usar as ferramentas locais
( source target/tools13/env && bash benchmarks/beta13/build.sh && python3 benchmarks/beta13/measure.py )
# Em outro Linux com as ferramentas já no PATH, use no lugar do subshell
# bash benchmarks/beta13/build.sh && python3 benchmarks/beta13/measure.py
taskset -c 2 python3 benchmarks/beta13/compile.py
python3 benchmarks/beta13/report.py
```

Se a CPU 2 não estiver disponível, selecione uma CPU permitida. O script registra a afinidade. As medições atualizam results.json, compile.json e TABLES.md. Para repetir sem sobrescrever os dados da entrega, use uma cópia do repositório.
