# Beta 3 · revisão de robustez e autocompilação

A [segunda rodada](BETA14_3_EVOLUTION.md) estabeleceu a base `eb4a79c`. Reproduzimos os relatos com esse executável release com `body-parser` em Linux x86-64, conta comum e diretório descartável. As correções foram implementadas no repositório sem depender de patch externo.

## Reproduzir

```sh
cargo build --locked --release --features body-parser --bin bfster
python3 tests/robustness.py target/release/bfster
cargo test --locked --features body-parser --test chains --test limits --test recursion --test edits
python3 tests/parser_diff.py
python3 tests/parser_diff.py --reference-core
```

O [ensaio de CLI](tests/robustness.py) usa permissões Unix e `RLIMIT_FSIZE`. Execute com usuário comum em Linux. Ele impede core dumps dos processos de teste, só altera arquivos temporários e confere resultados reais dos executáveis.

| Relato | Antes | Com a correção |
|---|---|---|
| Recursão | Sinal 11 com 10 milhões em debug, release e unidades | Diagnóstico com linha, código 101 nos três modos |
| Cadeia de alternativas | 400 `elif` excediam o limite de aninhamento | Saída 42. Estrutura plana mesmo na geração C |
| Diretório sem escrita | `run` falhava em diretório 0555 | Compila no temporário do sistema e imprime o valor esperado |
| Saídas homônimas | Dois projetos geravam `.bfster/debug/main` | Os dois binários continuam executáveis, com saídas distintas |
| Listas e argumentos | Expressão longa demais para 100 mil itens e para chamada com 128 argumentos | Execução imprime 7 e 127, respectivamente. Também há análise de 512 argumentos |
| Formatação de comentários | Tabela multilinha perdeu espaços | Preserva linhas atingidas pelo bloco, inclusive espaços finais e CRLF |
| Falha de gravação | Arquivo de 5.013 bytes truncado em 4.096 | Com a mesma falha, erro de gravação e original idêntico byte a byte |
| Permissões | `pkg add` alterava o lock de 0644 para 0600 | Lock existente e fonte formatada mantiveram 0644 |

## Contratos e decisões

**Pilha.** A função `cycles` no [núcleo BeFaster](compiler/core.bfster) executa o algoritmo iterativo de Tarjan. Recebe os sucessores contíguos de cada vértice e seus deslocamentos. Mantém índices de descoberta, menor índice alcançável na componente, estado ativo e duas pilhas em espaço linear. Marca componentes com mais de uma função e laços próprios. [Oráculo independente](src/native.rs) compara todos os 65.536 grafos dirigidos de quatro vértices com o fecho transitivo. A montagem das tabelas de IDs no host ainda usa mapas ordenados.

Cada thread permite 512 ativações simultâneas de funções marcadas. O contador é compartilhado entre componentes recursivos, inclusive com objetos separados. A 513ª entrada dispara `limite de recursão`. O limite também vale no MIR. A verificação usa o grafo estático antes do folding. [Testes de fronteira](tests/recursion.rs) repetem recursão mútua com retorno explícito e implícito. Funções acíclicas não pagam incremento ou decremento. Isso altera programas que antes ultrapassavam o limite em máquinas com pilha grande. Use laço para profundidade proporcional à entrada. Quadros nativos muito grandes, cadeias acíclicas e pilhas pequenas ainda podem esgotar o espaço físico antes do limite. O limite de recursos da máquina MIR continua independente.

**Parser e controle de fluxo.** Cada alternativa tem seu próprio bloco, e o próximo teste só é avaliado em caso de falha do anterior. A sequência plana percorre AST, HIR, grafo de ownership, folding e MIR executável. O backend gera saltos ao fim da cadeia, sem laços artificiais que capturariam `brk` ou `cont`. [Testes](tests/chains.rs) exercitam também divisão por zero em ramo ignorado, retorno obrigatório e um movimento condicional. Para comparar com a beta2, só a [sonda do corpus](tests/support/parser_probe.rs) reconstrói a forma aninhada anterior a partir da sequência. O teste continua comparando todas as condições, blocos, tokens e posições.

**Expressões.** No caminho `body-parser`, o núcleo decide o início da expressão, prefixos unários, chamada intrínseca, sufixo de chamada ou acesso, índice ou fatia e separadores em listas. O adaptador Rust conserva os offsets, junta nomes qualificados e campos, constrói as árvores e controla o orçamento. Cada irmão começa com o custo do pai. A maior profundidade é devolvida para o restante da expressão, sem somar a largura nem zerar o custo dos ancestrais. [Testes negativos](tests/limits.rs) protegem contra somas gigantes e delimitadores malformados. O parser padrão mantém a decisão em Rust para comparação. A construção da AST, expansão de Push, partes de tipos, MIR, emissor e CLI continuam no host. O bootstrap do núcleo ainda usa uma semente C.

**Saídas.** `run`, `test` comum e `bench` usam temporário do sistema. O diretório de trabalho do programa permanece igual. O local temporário precisa permitir execução. O build persistente mantém `.bfster/<perfil>/main` para `src/main.bfster` e a forma curta para entradas na raiz exceto main. As demais usam `.bfster/sources/<digest do diretório canônico>/<perfil>/<nome>`. O caminho impresso por `build` é a referência para scripts. Para destino estável use `-o`. Um nome igual em diretórios diferentes passa a ter também caches separados. O modo de seleção continua precisando de espaço para seu histórico.

**Edições.** [Substituição](src/replace.rs) usa temporário no mesmo diretório, gravação completa, permissões do arquivo existente, sincronização do arquivo e conferência da versão lida antes de persistir. Segue o link simbólico até o destino. No Unix recusa múltiplos links físicos para evitar separar os nomes. Novos locks usam criação sem sobrescrita. A comparação reduz perdas por edições concorrentes, mas há uma janela até o rename. Não se promete preservar ACLs, proprietário, atributos estendidos, nem durabilidade do diretório em queda de energia. O [formatador](src/lib.rs) usa os intervalos sem tokens do scanner para distinguir delimitadores de comentários em strings e comentários de linha. [Regressões](tests/edits.rs).

## Gargalo revelado pelas listas grandes

Liberar a largura expôs o custo de gerar uma atribuição por literal. Para 64 ou mais literais iguais, o [emissor](src/backend.rs) usa um laço. Para valores diferentes, usa tabela estática e cópia contígua para o array mutável. Expressões com chamadas ou efeitos preservam sua ordem e continuam no caminho individual. Uma tabela pode aumentar o segmento de dados do binário. O ponto de corte é uma escolha inicial, pendente de calibração.

[Dados brutos](benchmarks/beta3/evolution/literals-10k.json) de `run` em debug com CLI release e GCC 16.2.1. O cronômetro inclui compilação, criação de processo e execução de uma soma verificada. CPU lógica 2 do i7-7500U, ordem embaralhada, uma rodada de aquecimento e cinco medidas por caminho. Máximo de RSS informado por GNU time por execução, resumido pela mediana. O pico não é a soma das memórias de todos os processos. A rodada inicial coincidiu parcialmente com outra compilação. Trate os resultados como exploratórios.

| 10 mil i32 | C gerado antes → depois | Mediana antes → depois | RSS KiB antes → depois |
|---|---:|---:|---:|
| Todos iguais | 467.430 → 8.625 bytes | 1.343,04 → 87,28 ms | 87.516 → 29.864 |
| Sequência de 0 a 9.999 | 496.320 → 187.822 bytes | 1.319,64 → 88,27 ms | 89.260 → 36.948 |

O ensaio inicial com 100 mil valores e soma excedeu 60 s no caminho antigo. O comparativo foi reduzido para 10 mil em ambas as revisões. O teste funcional de 100 mil acessa o último elemento e continua separado. Não há medição de aceleração isolada da soma.

```sh
taskset -c 2 python3 benchmarks/beta3/literals.py "$ANTES" "$DEPOIS"
```

Use binários release com `body-parser`. A base do ensaio foi `adefd7c`, o emissor novo está em `a0d5f4d`, antes da migração adicional de expressões. Os hashes completos dos executáveis estão no JSON.

### Repetição e controles

Repetimos o [mesmo ensaio](benchmarks/beta3/evolution/literals-repeat.json) sem a suíte de compilação concorrente. A mediana dos repetidos caiu de 1.170,70 para 61,17 ms (19,14×), e a dos variados de 1.284,52 para 87,04 ms (14,76×). O pico mediano passou de 86.824 para 28.764 KiB e de 88.520 para 36.788 KiB, respectivamente. A magnitude é específica de um gerador de C que antes produzia milhares de instruções independentes. A [conferência de edição comum](benchmarks/beta3/evolution/README.md) mostra outra escala de custo.

## Validação da revisão f29d059

- 171 testes Rust por configuração em Linux x86-64 com Cargo padrão, `body-parser` e `body-parser,reference-core`. Repetição adicional de 16 testes selecionados com CC=clang. Rustfmt e Clippy com avisos como erros passaram no padrão e com todas as features.
- A primeira tentativa de migrar primárias deixou de reconhecer booleanos. A comparação com a beta2 e o bootstrap detectaram a regressão. Após corrigir a classificação, cada configuração candidata concordou nas 3.595 entradas contra `18015b6`, incluindo 1.100 novas combinações de prefixos, átomos e sufixos. Foram 660 aceitas, 564 rejeições semânticas, 153 léxicas e 2.218 sintáticas. As 1.224 árvores comparáveis passaram após normalização estrutural de elif na sonda. As extensões de largura têm testes próprios porque alteram deliberadamente a aceitação.
- O bootstrap limpo com Clang sem fragmentos gerados no repositório passou. A verificação das cinco unidades em BeFaster passou e o seed produziu o mesmo C nos estágios 1, 2 e 3. A compilação do CLI completo continua exigindo Rust e C.
- Os 20 controles do MIR, o corpus histórico de 625, 2.270 comparações de folding, 64 pares tipados e inválidos, 12 consultas com dois solvers e o observador LSP mantiveram os resultados da [segunda rodada](BETA14_3_EVOLUTION.md). A contagem de testes Cargo não inclui esses scripts.
- O [teste de recursão mútua](tests/depth.sh) verificou os argumentos 511, 512 e 10.000.000. A primeira entrada imprime 42. As outras duas encerram com código 101 e diagnóstico na linha 1. Passaram GCC local, Clang com ASan e UBSan, ARM64 Linux via Zig e QEMU e Windows GNU via MinGW e Wine. Nos testes cruzados compilamos o C emitido em Linux. Emulação não substitui execução nativa e este controle não cobre toda a linguagem. O teste também entrou na CI dos três sistemas.

Para repetir a verificação local a partir da raiz, com o CLI compilado, use os comandos abaixo. A validação cruzada exige ferramentas adicionais e um prefixo Wine próprio de teste.

```sh
bash tests/depth.sh
target/release/bfster build tests/cases/depth.bfster --emit-c --release >target/depth.c
clang -std=c11 -O1 -fsanitize=address,undefined -fno-omit-frame-pointer target/depth.c -o target/depth-asan
ASAN_OPTIONS=detect_leaks=1 UBSAN_OPTIONS=halt_on_error=1 bash tests/depth.sh target/depth-asan
zig cc -target aarch64-linux-musl -std=gnu11 -O3 target/depth.c -o target/depth-arm
bash tests/depth.sh qemu-aarch64-static target/depth-arm
x86_64-w64-mingw32-gcc -static -std=c11 -O3 target/depth.c -o target/depth.exe
WINEDEBUG=-all WINEPREFIX="$PWD/target/wine" bash tests/depth.sh wine target/depth.exe
```
