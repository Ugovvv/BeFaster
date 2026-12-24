# Validação de desempenho da 0.1.2-beta.2

Medições locais em Linux x86-64. Os números abaixo são medianas em ms de 21 novos processos por carga e implementação, com duas execuções iniciais excluídas, ordem embaralhada e saída conferida a cada execução. O p95 é a vigésima amostra ordenada. Cada JSON contém amostras, MAD, parâmetros das ferramentas e processador. Os tempos isolados de construção das suítes de execução são informativos. A comparação específica de builds usa nove repetições.

## Quatro casos historicamente lentos

| Carga | Beta anterior, original | Beta.2, original | Beta.2, roda de 30 | p95 com roda | C++ com roda | Rust com roda |
|---|---:|---:|---:|---:|---:|---:|
| primes | 189,41 | 188,29 | 51,28 | 56,61 | 55,64 | 56,18 |
| square | 188,56 | 189,66 | 60,66 | 171,60 | 50,00 | 50,61 |
| parallel_primes | 96,09 | 66,94 | 25,45 | 29,44 | 22,59 | 21,97 |
| parallel_square | 128,38 | 80,64 | 26,30 | 40,37 | 21,18 | 21,74 |

[Dados](wheel.json). O novo backend gera um trabalhador especializado por função em lugar da chamada indireta no laço. Sem alterar o programa, as duas medianas paralelas melhoraram 30,3% e 37,2%. As sequenciais ficaram próximas. A mudança de algoritmo testa 2, 3 e 5 e depois percorre oito resíduos por bloco de 30. O domínio avaliado foi de zero a 999.999. O gerador preserva o limite por divisão ou quadrado e a divisão em faixas das versões originais. O resultado exigido é 78.498. O algoritmo novo foi aplicado nas três linguagens. Nas versões otimizadas, quatro medianas e três p95 de BeFaster ficaram abaixo de 70 ms. O maior p95 foi mantido na tabela. BeFaster ganhou de ambas em uma das quatro medianas.

## Aplicações e bibliotecas

| Carga | BF antes do ajuste | BF final | p95 BF | C | C++ | Rust | Java | Fortran |
|---|---:|---:|---:|---:|---:|---:|---:|---:|
| Contagem de palavras | 22,63 | 12,39 | 12,89 | 13,71 | 14,51 | 15,90 | 65,27 | — |
| Matriz | 12,37 | 5,14 | 6,51 | 1,99 | 2,80 | 5,82 | 57,73 | 2,21 |
| Busca em largura | 5,03 | 5,05 | 6,90 | 4,60 | 4,95 | 5,83 | 79,31 | — |
| Relatório de arquivo | 31,02 | 13,42 | 21,48 | 17,89 | 19,59 | 17,13 | 87,36 | — |

[Primeira rodada](applications-before.json) e [comparação pareada](applications.json). O controle BF-before é uma cópia intermediária da própria beta.2 antes dos ajustes em UTF-8, contagem de palavras e soma vetorial. Ele não é a versão publicada anterior. Os dois programas de texto usam o mesmo arquivo ASCII de 7,2 MB com 1.200.000 palavras. O relatório calcula também bytes e pontos de código. São duas variantes de uma família. C e C++ usam a mesma fonte portável. C, C++ e Java percorrem bytes diretamente e não validam UTF-8 como BeFaster. A matriz multiplica inteiros em ordem i-k-j com tamanho 160 e soma todas as células. A versão Fortran troca índices para manter a contiguidade. A busca percorre um grafo dirigido de 100.000 vértices e 200.000 arestas. A saída combina alcance e soma de distâncias, com referência Python independente.

[Rodada separada do TypeScript](node.json) via Node com remoção de tipos. As medianas BF/TS foram 13,12/362,83 em texto, 5,09/243,05 em matriz, 4,78/241,67 no grafo e 13,40/357,21 no relatório. Os resultados de Java e Node incluem inicialização das VMs a cada rodada. Não medem vazão com JIT aquecido. As flags, verificações de segurança, representações e bibliotecas variam. Não extrapolar resultados de processos curtos para servidores, nem contar as duas variantes de texto como evidências independentes.

## Compilação

[Ensaio pareado](compile.json) no processador lógico 2. Com 600 funções auxiliares a mediana foi de 66,69 para 70,85 ms (+6,2%). Em merge foi de 119,97 para 119,69 ms. Em weak_lookup caiu de 68,33 para 66,07 ms e a execução passou de 1,415 para 1,405 ms. Ainda há regressões e variação externa. Os experimentos de execução foram feitos ao longo da beta, antes e depois de mudanças no frontend. Os JSON identificam versão e ferramentas, sem garantia de reprodução bit a bit dos binários intermediários.

## Reprodução na raiz do projeto

```sh
cargo build --release --locked
python3 benchmarks/architecture/tune.py
python3 benchmarks/architecture/run.py wheel --previous target/beta12/bfster
python3 benchmarks/architecture/run.py applications --before-tuning target/beta12/pre-tuning
python3 benchmarks/architecture/run.py node
taskset -c 2 python3 benchmarks/upgrade.py target/beta12/bfster --output benchmarks/architecture/compile.json
```

O gerador reescreve apenas as variantes nesta pasta. As medições regravam os respectivos JSON. Sem a cópia intermediária local, omita `--before-tuning`. Para a primeira e última comparação use uma cópia do executável Linux da 0.1.2-beta. Para `applications` são necessários GCC, G++, Rust, Java com javac e gfortran. Para `node` use Node com suporte a remoção de tipos.
