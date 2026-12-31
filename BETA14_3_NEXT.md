# BeFaster 0.1.4-beta3 · quarta rodada

Estado de desenvolvimento em 31/12/2026. A distribuição continua na beta2. Para testar esta revisão, use a árvore do repositório e `cargo build --locked --release --bin bfster`. Os comandos abaixo supõem `bf=target/release/bfster` no shell da raiz do projeto.

## 36 avanços verificáveis

A contagem descreve capacidades e mudanças de implementação que podem ser conferidas separadamente. Não equivale a uma medida de esforço, velocidade ou maturidade. Os resultados medidos aparecem depois da lista.

### Frontend e autocompilação

1. O [parser de corpos](src/parser/body.rs) em BeFaster passou a ser o caminho padrão. `cargo build --no-default-features` preserva o caminho anterior de controle.
2. [ast_links](compiler/core.bfster) determina os filhos dos operadores no fluxo pós-fixo. O adaptador materializa os nós com posições originais.
3. A fase 11 do núcleo reconhece caminhos de módulos e projeções de campo. Os testes incluem segmentos incompletos e posições de erro.
4. `push_slot` resolve substituição indexada e acréscimo de saídas herdadas. Duas substituições para a mesma posição são rejeitadas. A expansão adia a cópia até conhecer o conteúdo final.
5. [Escopos](src/check/scopes.rs) internam os nomes uma vez por análise. `scope_step` mantém uma pilha de vínculos por nome para resolver locais, detectar duplicatas e restaurar o nome anterior ao sair do bloco.

### Análise incremental

6. `--cache` persiste HIR tipada, parâmetros e símbolos por função em Linux.
7. O mesmo registro guarda o MIR verificado de ownership. Uma mudança de corpo pode preservar os outros registros. Mudanças em assinaturas, layouts e posições podem invalidar o conjunto.
8. A análise global recompõe efeitos, ciclos e alcançabilidade em cada edição. Os [testes](tests/semantic.rs) introduzem acesso a arquivos e recursão em dependências mesmo com acertos nos chamadores.
9. A [persistência](src/semantic.rs) usa arquivo temporário e troca atômica, limite de 64 MiB e checksum de contexto e conteúdo. Leituras corrompidas levam à reanálise.
10. A codificação binária substituiu o protótipo JSON depois de medir sua regressão. `--timings` informa acertos, faltas e custos de consulta e gravação.

### Compilação por objetos

11. `--batch N` agrupa funções consecutivas em uma unidade. O intervalo é de 1 a 128 e o valor padrão é 1.
12. `--jobs K` distribui os objetos ausentes entre até 16 trabalhadores, com 1 por padrão.
13. A reutilização por grupo é verificada depois de edições. O ensaio distingue cinco grupos frios, um grupo recompilado e acerto total. Consulte [os testes](tests/units.rs).

### Backend sem geração de C

14. O [emissor x86-64](src/mir/executable/x64.rs) consome o MIR verificado e `--emit-asm` permite inspecionar o assembly.
15. `build --x64` produz um ELF estático Linux com GNU as e ld. Os testes inspecionam a ausência de carregador e de pilha executável e verificam a preservação de uma saída anterior em caso de recusa.
16. Chamadas, retornos, desvios, laços e curto-circuito usam convenção privada de pilha. Recursão tem contador e o alvo limita quadros a 65.536 registradores e a pilha de quadros a 4 MiB.
17. Inteiros assinados de 32 e 64 bits preservam operações verificadas, divisão por zero e o caso mínimo dividido por −1.
18. O [suporte de execução](src/mir/executable/linux64.s) lê argumentos na pilha inicial, valida sinais, faixa e espaços e aplica o valor padrão quando o argumento falta.
19. A saída direta trata escrita parcial e interrupção, imprime inteiros mínimos e booleanos. Literais UTF-8 compartilham armazenamento e permitem comparar texto e contar bytes e caracteres.

### MIR e ownership

20. Arrays literais e repetidos de `i32`, `i64` e `bool` aceitam tamanho zero, movimentos e descarte por escopo.
21. [Vistas](src/mir/executable/buffers.rs) compartilham o armazenamento com o dono e conservam deslocamento e comprimento.
22. A atribuição a um índice testa os limites antes de avaliar o lado direito. Operações compostas preservam o valor anterior.
23. O modelo de Vec implementa reserva, crescimento, capacidade, redimensionamento, inserção, remoção, inversão, truncamento, limpeza, push e pop.
24. Registros aninhados agregam a propriedade de várias strings. O interpretador acompanha quantidade de alocações e bytes transferidos.
25. Result com String atravessa chamadas, `try` e retornos antecipados. O [exemplo de propagação](tests/cases/relay.bfster) cobre sucesso e erro.
26. O verificador confere assinaturas e inicialização das novas instruções. `interpret --steps N` ajusta o limite de 1 a 1 bilhão de instruções. A máquina mantém ainda um orçamento cumulativo de 8 milhões de elementos de buffer.

### GC e concorrência

27. O [modelo independente](src/mir/executable/services.rs) percorre grafos de raízes e arestas, preserva compartilhamento e recupera ciclos. `--stats` expõe coletas e nós recuperados.
28. Handles fracos usam identidades que nunca se repetem no modelo. A comparação cobre expiração, promoção, redução de tabelas e reutilização no runtime.
29. A adoção e retirada de strings transferem a alocação entre ownership e GC. Uma retirada fica visível em todos os aliases.
30. A máquina de referência executa um escalonamento serial de pool, canais FIFO, envio, spawn, pending e await. Canal cheio recusa o trabalho antes de chamar a função.
31. O [pool nativo](src/tasks.h) remove cada tarefa enfileirada em tempo constante com uma lista duplamente encadeada. Cancelar percorre as pendências daquele canal. O custo adicional é um ponteiro por slot.
32. Uma [barreira controlada](tests/runtime_faults.c) força 128 rodadas de cancelamento no início, meio e fim da fila, com um trabalho em andamento, outro canal ativo e reutilização circular dos slots.

### Contratos e matrizes

33. O [gerador SMT](src/mir/executable/smt.rs) atravessa chamadas acíclicas e preserva a condição de cada caminho ao retornar.
34. `--function`, `--range` e `--returns` permitem conferir limites de entrada e saída de uma função `i32 → i32`. Dois solvers independentes e a reprodução dos contraexemplos cobrem as novas consultas.
35. Para uma coluna de saída, a [multiplicação i32](src/matrix.h) percorre vetores contíguos quando o limite absoluto assegura que todas as somas cabem. O caminho verificado continua disponível para o restante.
36. Para uma coluna f64, quatro linhas acumulam em paralelo na ordem original de redução. Testes cobrem zero, caudas, comprimentos 63, 64 e 129 e comparação dos bits contra uma referência escalar em três formatos de matriz.

## Como experimentar

```sh
bf=target/release/bfster
"$bf" check tests/records.bfster --cache --timings
"$bf" check tests/records.bfster --cache --timings
"$bf" build examples/fibonacci.bfster --release --units --batch 8 --jobs 2 --timings
"$bf" build examples/fibonacci.bfster --emit-asm
CC=ausente "$bf" run examples/fibonacci.bfster --x64
"$bf" interpret tests/trim14.bfster --stats
"$bf" interpret examples/merge_sort.bfster --steps 5000000 -- 511
"$bf" validate tests/views.bfster --range -2 2
```

`--cache` aceita check, build, run, interpret, validate, mir e deps em Linux. O lexer e o parser continuam trabalhando. A identidade considera a instalação do compilador, a interface de todas as funções, as declarações e a árvore com posições de cada corpo. Mover código pode perder acertos. O cache grava dados de análise, inclusive literais. Use uma pasta privada confiável em `$XDG_CACHE_HOME/bfster-analysis-v1` ou `$HOME/.cache/bfster-analysis-v1`. Para dispensar esse estado basta omitir o sinalizador. O MIR executável é reconstruído. `--units` permanece opcional e pode cair na compilação convencional. `--x64` recusa programas fora do subconjunto com código 2 e diagnóstico, sem invocar um compilador C.

### Uma propriedade verificável

Salve em `limites.bfster`.

```bfster
fn magnitude(x: i32): i32:
    if x < 0:
        ret -x
    ret x

fn points(x: i32): i32:
    ret magnitude(x) + 1

fn main():
    @::out(points(@::arg(0, 0)))
```

```sh
"$bf" smt limites.bfster --function points --range -4 5 --returns 1 6 > limites.smt2
z3 limites.smt2
cvc5 limites.smt2
```

A consulta procura uma falha ou um retorno fora do intervalo. Espera-se `unsat`. Trocar −4 por −7 permite o contraexemplo `points(-7) = 8`. Uma função selecionada deve ser alcançável a partir de main. A análise de função não aceita `@::arg` dentro do trecho observado. Sem `--function`, a entrada simbólica é o primeiro argumento do programa. A consulta recusa laços com retorno de fluxo, recursão, operações fora do fragmento e excesso de orçamento. Limites de 32 quadros, 2.048 registradores por função, 8.192 visitas e 128 caminhos pendentes. I/O fica fora do modelo. `unknown` é inconclusivo.

## Fronteiras da rodada

A autocompilação continua parcial. Rust materializa a AST, resolve módulos, conduz a tipagem e o fluxo de ownership, constrói o MIR e contém os emissores. A ferramenta completa requer Cargo e toolchain C. O ELF direto dispensa C e libc para **programas compatíveis** de inteiros, booleanos e texto imutável. Ainda faltam agregados, f64, alocação e concorrência nesse alvo. O limite de pilha pressupõe que o sistema ofereça espaço para os quadros, argumentos e rotinas auxiliares.

O GC do MIR modela o layout padrão de 64 bits com duas arestas internas, nós de 80 bytes e slots fracos de 16 bytes. O limite do modelo é de 250 mil nós vivos e 8 milhões de visitas acumuladas a nós e arestas. Contadores de alocações lógicas não medem RSS nem pausas reais. O simulador de canais conclui uma tarefa aceita imediatamente. A ordem de falhas simultâneas pode diferir. Cancelamento, timeout e corridas exigem o runtime real. A seleção de testes trata os serviços conservadoramente. As betas 3.1 e 3.2 receberam trabalho preparatório e permanecem abertas.

## Evidência e reprodução

Linux x86-64 7.3.8, Intel Core i7-7500U, GCC 16.2.1, GNU binutils 2.46.1. Máquina compartilhada. O [ensaio de edição](benchmarks/beta3/round4.py) alterna os modos em ordem pseudoaleatória de semente 143 nas CPUs 0 e 1. São 32 funções chamadas por main, com edição de um literal de três dígitos em f7. Cada um dos 100 binários é executado com argumento 3 e a saída é comparada com a soma calculada em Python. A verificação ocorre fora do tempo de build. A primeira compilação é uma observação única por modo com diretório novo, sem limpar o cache de páginas do sistema. Após mais três aquecimentos, p50 e p95 usam postos 11 e 20 das 21 edições cronometradas por processo. [Série completa](benchmarks/beta3/round4/build.json).

| Build release | Primeiro (ms) | Edição p50 (ms) | Edição p95 (ms) | ELF em bytes |
|---|---:|---:|---:|---:|
| `--incremental` | 115,71 | 110,37 | 148,26 | 13.008 |
| `--units` | 873,30 | 73,60 | 87,20 | 14.728 |
| `--units --batch 8 --jobs 2` | 204,22 | 82,37 | 91,81 | 14.152 |
| `--x64` | 10,73 | 12,03 | 21,02 | 17.248 |

O alvo direto levou cerca de um nono do tempo mediano do build incremental nesse programa e produziu o maior ELF. O ensaio mede compilação. Não compara o tempo de execução do programa com Rust ou C++. Agrupar objetos reduziu o custo da primeira construção em 76,6% frente aos objetos individuais, com uma penalidade de 8,77 ms na mediana das edições. Há duas variáveis nessa comparação, o tamanho do grupo e a quantidade de trabalhadores.

O segundo projeto usa 128 funções com doze condições cada, mais main. A edição em f7 permite 128 acertos em 129 funções. O `check` comum teve p50/p95 de 15,67/24,65 ms. Com `--cache` foi 17,48/21,25 ms. Ler, validar e regravar o arquivo ainda custa mais que a economia na mediana. Por isso o modo continua optativo. Os [dados JSON iniciais](benchmarks/beta3/round4/cache-json.json) e o [primeiro teste binário](benchmarks/beta3/round4/cache-bin.json) são medições exploratórias com binários e momentos diferentes.

### Produtos matriz-vetor

O [ensaio de coluna](benchmarks/beta3/column.py) compila o [mesmo cliente C](benchmarks/beta3/column.c) contra os cabeçalhos de b2cf41c e da árvore atual. São 15 pares por formato, ordem embaralhada, uma CPU, GCC -O3 sem contração, três aquecimentos por processo e conferência de cada elemento. O ganho é o quociente das medianas dos lotes. O cliente mede o kernel em isolamento, fora da CLI, com entradas finitas. [Séries finais](benchmarks/beta3/round4/column.json).

| Linhas × redução × colunas | Chamadas por lote | i32 | f64 |
|---|---:|---:|---:|
| 17 × 63 × 1 | 3.000 | 3,20× | 2,27× |
| 257 × 513 × 1 | 48 | 3,47× | 2,59× |
| 1.024 × 1.024 × 1 | 6 | 2,35× | 4,10× |

A [primeira tentativa](benchmarks/beta3/round4/column-v1.json) ficou em 0,94× no maior i32. O novo cálculo AVX2 do maior módulo usa máximo sem sinal para preservar a magnitude 2³¹. [Setenta testes](tests/matrix13.py) colocam o menor inteiro nas 35 posições de cada operando e exigem erro de overflow. Máquinas sem AVX2 preservam a verificação escalar. As medições não determinam o ganho de matrizes quadradas nem a posição frente a BLAS.

### Validação local

- [Parser](tests/parser_diff.py) em duas configurações do núcleo contra a beta2. Em cada comparação, 4.179 entradas com 683 aceitas, 153 rejeições léxicas, 2.729 sintáticas e 614 de análise. Os testes de integração também cobrem 30 níveis de sombreamento.
- [MIR diferencial](tests/mir_controls.py) com 37 controles e 625 entradas históricas. Foram 467 executadas, 149 rejeitadas e nove sem suporte. A rodada anterior executava 454. Quatro exemplos grandes antes excluídos receberam argumento 511 para respeitar o orçamento. As comparações antes e depois de folding cobriram 2.335 entradas de −2 a 2, incluindo oito armadilhas coincidentes.
- O teste `trim14` registrou 4.771 alocações, 4.771 liberações, 48 coletas e 4.609 nós recuperados nos três caminhos. O [gerador tipado](tests/typed_cases.py) cobriu 128 pares. Houve 82 retornos, 46 falhas de execução esperadas e 128 mutações rejeitadas. Em Linux x86-64 as entradas válidas passam pelo MIR e pelos dois backends em debug e release.
- [Contratos](tests/smt_cross.py) com 16 consultas, Z3 5.5.0 e cvc5 1.5.0. Ambos concordaram nos resultados. O teste reproduz as testemunhas de Z3 nos motores MIR e C debug e release.
- Bootstrap via CLI e via seed C com estágios 1, 2 e 3 idênticos. Testes de robustez, atualização de módulos no LSP, rastreamento de ownership e modelos de GC e texto passaram. O TSan cobriu falhas injetadas, pool e cancelamento. Sanitizadores não descartam erros em outros caminhos.

```sh
cargo test --locked
cargo test --locked --no-default-features
cargo test --locked --all-features
cargo build --release --locked --bin bfster
bf=target/release/bfster
python3 tests/parser_diff.py
python3 tests/parser_diff.py --reference-core
python3 tests/mir_controls.py "$bf" --corpus
python3 tests/typed_cases.py "$bf" --pairs 128
# Python com z3-solver e cvc5
python3 tests/smt_cross.py "$bf"
python3 tests/matrix13.py
bash scripts/selfhost.sh
bash scripts/selfhost.sh --from-c
bash scripts/races.sh
bash tests/sanitize.sh
taskset -c 0,1 python3 benchmarks/beta3/round4.py "$bf"
taskset -c 1 python3 benchmarks/beta3/column.py
```

## Critérios para a próxima rodada

1. Migrar construção de nós e resolução de módulos em passos comparáveis. Manter os diagnósticos do controle e testar os dois caminhos em cada plataforma.
2. Medir custo por função do cache em projetos maiores, separar leitura de regravação e testar edições concorrentes e mudanças de posição.
3. Cobrir os nove programas restantes com referências escalares, f64 e reduções paralelas. Comparar a seleção de testes com a execução integral.
4. Ampliar o alvo direto com arrays, limites e ownership, preservando a recusa explícita fora do domínio. Medir também velocidade do código gerado.
5. Testar dimensões retangulares e ARM64 físico, comparar com BLAS e medir latências de canal e pico de memória em aplicações completas antes de fechar as betas seguintes.
