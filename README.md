# BeFaster 0.1.4-beta3

A distribuição local está na [beta3 consolidada](BETA14_3_CLOSE.md). Após a [revisão](REVIEW_BETA3.md), a árvore de desenvolvimento passou para a [0.1.4-beta3.1](BETA14_31.md). O binário compilado do fonte já inclui matrizes no MIR e otimização para painéis estreitos f64. O instalador usa o catálogo da beta3.

Compilador nativo para Linux x86-64 e Windows x86-64 experimental. O frontend em BeFaster e Rust analisa cada arquivo `.bfster`, verifica tipos e escopos e gera uma representação intermediária tipada. O backend emite C e chama GCC ou Clang para otimização, geração de código e linkedição. O executável roda sem o compilador BeFaster.

Veja o [relatório interativo de desempenho](benchmarks/REPORT.html) ou os [resultados com metodologia](BENCHMARKS.md). O relatório funciona localmente no navegador e não requer servidor.

## Distribuição local

A [instalação com bfup](INSTALL.md) permite alternar versões sem substituir o compilador do sistema. Extraia o ZIP de seu sistema em `target/dist` e rode `./bfup install` ou `.\bfup.exe install`. O [guia da biblioteca](std/README.md) cobre 52 funções em dez módulos. Experimente [telemetria](examples/telemetry.bfster). As medições desta prévia estão no [estudo do GC](benchmarks/beta14_gc/README.md) e a migração gradual para BeFaster em [ARCHITECTURE.md](ARCHITECTURE.md).

## Prévia 0.1.4-beta3

A [consolidação](BETA14_3_CLOSE.md) reúne os testes finais, os pacotes Linux e Windows e os resultados de edição por função.

O LSP aceita lotes de edições UTF-16 e documentos completos. A [revisão complementar](BETA14_3_REVIEW.md#revisão-complementar-de-3112) cobre o editor, testes com pacotes e medições repetidas da edição de uma função.

A [quinta rodada](BETA14_3_REVIEW.md) cobre todos os programas aceitos do corpus histórico no MIR. Em Linux x86-64, compare a saída antes e depois da otimização, com e sem geração de C. Execute somente fontes confiáveis.

```sh
cargo build --release --locked --bin bfster
bf=target/release/bfster
"$bf" validate examples/sieve.bfster --range 0 32 --native --x64
"$bf" run examples/merge_sort.bfster --x64 --release -- 200000
python3 scripts/seed_direct.py "$bf"
```

Sem `--native` e `--x64`, `validate` compara apenas as duas versões do MIR. O experimento com o tradutor de bootstrap usa entradas embutidas e compara quatro arquivos byte a byte.

A [quarta rodada](BETA14_3_NEXT.md) ativa o parser de corpos em BeFaster, introduz o backend Linux x86-64 sem geração de C e amplia o MIR para vetores, donos aninhados, GC e canais. Inclui contratos SMT e medições do custo de recompilar. Para experimentar o backend direto com ferramentas GNU instaladas, rode `cargo build --release --locked --bin bfster` e `target/release/bfster run examples/fibonacci.bfster --x64`. A ferramenta completa ainda requer Rust e C.

A [revisão de robustez](BETA14_3_ROBUSTNESS.md) cobre recursão, cadeias de `elif`, listas grandes, proteção de fontes e caminhos de saída. O [guia de ferramentas](BETA14_3_EVOLUTION.md) reúne `check --json`, `--no-files`, `deps`, `validate`, `smt`, `--timings` e `build --release --units`. Consulte os [tempos e custos de cache](benchmarks/beta3/evolution/README.md).

O [relatório da beta3](BETA14_3.md) descreve a migração dos blocos para BeFaster, o interpretador independente de MIR, a reutilização de funções no editor e a seleção experimental de testes. Os pacotes da beta2 continuam disponíveis com os comandos daquela versão. Para experimentar as mudanças locais, compile a árvore atual.

```sh
cargo build --locked --release --bin bfster --features body-parser
target/release/bfster interpret examples/flow.bfster --stats
target/release/bfster mir-exec examples/flow.bfster
target/release/bfster check tests/cases/recovery.bfster --json --timings
target/release/bfster validate tests/cases/guard.bfster --range -10 10
python3 tests/mir_controls.py
```

## Prévia 0.1.4-beta2

O [guia da beta2](BETA14_2.md) cobre a leitura com orçamento em bytes, a recuperação de erros em texto, a inicialização do pool e a liberação opcional da capacidade do grafo. A [medição de memória e pausas](benchmarks/beta14_gc/README.md) mostra o custo de cada política. A [pesquisa de Blood e Rattle](RESEARCH.md) separa resultados publicados e propostas para as próximas versões.

```sh
cargo build --locked --release
target/release/bfster run tests/recovery14.bfster --release --no-gc --stats
target/release/bfster run tests/trim14.bfster --release --stats
cargo test --locked --test native beta2
```

### Teste de texto da beta2

Depois de compilar o bfster em release, rode `python3 tests/text_model.py` na raiz. O [modelo independente](tests/text_model.py) usa a codificação UTF-8 do Python para prever os limites de cada ponto de código e a aceitação de arquivos binários como texto. A semente 1402 reproduz 24.104 intervalos e 919 leituras por perfil. Cada execução exige igualdade entre alocações e destruições e zero bytes vivos no final.

## Prévia 0.1.4-beta1

A [beta1](BETA14.md) permite editar campos escalares de registros locais e emprestar regiões comprovadamente separadas. O núcleo BeFaster agora interpreta cabeçalhos, ordena tipos por dependência e verifica empréstimos em blocos lineares. O compilador completo ainda usa Rust e C. A [versão final anterior](RELEASE13.md) é a 0.1.3.

```sh
cargo build --locked --release
target/release/bfster run tests/regions.bfster --release --stats --no-gc
cargo test --locked --test headers --test regions --test type_graph
```

Veja o [roteiro de versões](ROADMAP.md), os [limites de memória](MEMORY_MODEL.md) e o [estudo de tempo e memória](benchmarks/beta14/README.md). Os ZIPs são produtos locais. Para construí-los, consulte [instalação e distribuição](INSTALL.md).

### Comparação de builds limpos no Linux

Na raiz do repositório, depois de `cargo build --locked --release` para obter as dependências, rode `python3 scripts/reproducible.py`. O [teste](scripts/reproducible.py) extrai o mesmo commit de HEAD em duas pastas temporárias, compila offline com caches de build separados e compara `bfster` e `bfup` byte a byte. Exibe o commit e os hashes SHA-256. Alterações locais ainda sem commit ficam fora do teste.

A localização de `generated.rs` fica gravada no executável. Para comparar diretórios distintos, o teste normaliza o caminho de saída da geração com `--remap-path-prefix`. O teste vale para a mesma máquina, dependências e ferramentas. A compilação padrão e os ZIPs locais continuam usando os caminhos originais e podem ter hashes diferentes.

## Novidades da 0.1.3

O [guia da versão](RELEASE13.md) apresenta leitura e escrita recuperáveis, transferência de String em variantes, empréstimo de campos, cancelamento, prazos, matrizes f64, pacotes offline e rollback. A [validação](VALIDATION13.md) registra os testes e as limitações do bootstrap. Linux e Windows têm pacotes locais. A autocompilação permanece parcial.

```sh
cargo build --release --locked
target/release/bfster run tests/results13.bfster --release --stats
target/release/bfster run tests/cancel.bfster --release
target/release/bfster doc tests/results13.bfster
```

## Base da 0.1.3-beta

Confira o [registro de validação](VALIDATION13.md), os [resultados por linguagem](benchmarks/beta13/TABLES.md) e a [lista de trabalho até 1.0](MATURITY.md).

O [guia da beta](BETA13.md) cobre genéricos, enums com dados, match exaustivo, Option e Result com propagação via try, estruturas aninhadas, dependências transitivas, pacotes locais, canais e tarefas. Há um [bootstrap independente do núcleo](scripts/selfhost.sh) e [testes de matrizes e compilação incremental](benchmarks/beta13/README.md). O compilador completo ainda usa Rust e C.

```sh
cargo build --release --locked
target/release/bfster run tests/patterns.bfster --release --no-gc
target/release/bfster run tests/tasks.bfster --release --stats
bash scripts/selfhost.sh --from-c
```

## Recursos da beta anterior

O [núcleo em BeFaster](compiler/core.bfster) participa de toda compilação. Leia [a divisão entre Rust, BeFaster e C](ARCHITECTURE.md), [as medições por carga](benchmarks/architecture/README.md) e [o quadro de maturidade](MATURITY.md). Os testes de [registros com ownership](tests/records.bfster), [reduções](tests/reduce.bfster) e [grafos](tests/graph.bfster) são programas completos.

```sh
cargo build --release --locked
target/release/bfster run tests/records.bfster --release --stats
target/release/bfster run benchmarks/architecture/report.bfster -- README.md
python3 scripts/bootstrap.py target/release/bfster --check
```

## Comece aqui

Com Rust estável, Cargo e um compilador C compatível instalados, execute na raiz do repositório

```sh
cargo install --path . --locked
bfster doctor
bfster check examples/primes.bfster
bfster build examples/primes.bfster --release -o primes
./primes
```

O programa imprime `Primos abaixo de 100` e `25`. Para trabalhar sem instalar, use `cargo build --release --locked` e substitua `bfster` por `./target/release/bfster`. A variável `CC` seleciona o executável do backend, por exemplo `CC=clang`.

```bfster
fn main():
    @::out("Olá, BeFaster!")
```

Esse programa está em [examples/hello.bfster](examples/hello.bfster). Outros exemplos cobrem [recursão](examples/fibonacci.bfster), [blocos com chaves](examples/primes.bfster), [ownership](examples/ownership.bfster) e [Push](examples/push.bfster).

### O que experimentar na versão 0.1.1

O compilador 0.1.1 está disponível localmente. A [biblioteca padrão](std/README.md) é escrita em BeFaster e já vem incorporada. Confira [a classificação por idade com Push](examples/classify.bfster). No [exemplo de entrega de mensagens](examples/handoff.bfster), o texto passa de um proprietário local para um grafo compartilhado e volta à propriedade exclusiva sem copiar o buffer durante as transferências.

```bfster
fn main():
    val s = String("mensagem")
    val node = @::adopt(move s)
    @::link(node, node)
    val received = @::take_text(node)
    @::out(received)
```

```sh
bfster run examples/classify.bfster
bfster expand examples/classify.bfster
bfster std math
bfster run examples/library.bfster --no-gc
bfster run examples/handoff.bfster --stats
bfster run examples/gc_pressure.bfster --stats --release
bfster run examples/normalize.bfster
bfster bench examples/parallel_primes.bfster --expect 78498 --goal-ms 70
bfster build examples/merge_sort.bfster --release --incremental
```

A [especificação](LANGUAGE_SPEC.md) lista cada operação. A [decisão de memória](DECISIONS/004-hybrid.md) registra as alternativas, fontes e limitações. O [roteiro](ROADMAP.md) separa as próximas prioridades dos planos até 1.0.0.

### Outros exemplos

```sh
bfster run examples/sort.bfster
bfster run examples/sieve.bfster --release -- 100
bfster mir examples/flow.bfster
bfster bench examples/sieve.bfster --expect 78498 --goal-ms 70 -- 1000000
bfster bench examples/merge_sort.bfster --expect 355567 --goal-ms 70 -- 200000
```

O [crivo](examples/sieve.bfster) conta primos usando um array de booleanos. A [ordenação por intercalação](examples/merge_sort.bfster) ordena 200 mil inteiros com duas alocações, confere a ordem e calcula uma soma de verificação. Cada chamada recursiva recebe apenas fatias dos mesmos buffers. O exemplo [flow](examples/flow.bfster) mostra por que um movimento seguido de retorno pode ser aceito.

`bench` compila uma vez em release e inicia o programa em dois aquecimentos e 21 medições por padrão. Use somente com programas determinísticos, de saída pequena e seguros para repetir. O tempo inclui início e término do processo e captura da saída. A CLI compara a saída de todas as execuções com a primeira, ou com a linha passada em `--expect`. A opção `--goal-ms 70` exige p95 estritamente inferior a 70 ms. Código 2 indica meta perdida, 1 indica erro de execução, compilação ou validação. Use `--runs N` para definir a quantidade e `--json` para guardar as amostras.

### Projeto novo

```sh
bfster new MeuProjeto
cd MeuProjeto
bfster fmt
bfster run
bfster test
```

| Comando | Efeito |
|---|---|
| `bfster pkg` | Registra e verifica pacotes locais com lockfile. Consulte [o procedimento](BETA13.md). |
| `bfster std [módulo]` | Lista bibliotecas ou mostra o código e as assinaturas de um módulo. |
| `bfster expand arquivo.bfster` | Imprime o programa com o Push expandido em blocos explícitos. |
| `bfster check arquivo.bfster --no-gc` | Recusa usos gerenciados. O mesmo sinalizador funciona com build, run, bench e test. |
| `bfster check arquivo.bfster` | Analisa sem chamar o backend. Mostra o primeiro erro com linha e coluna. |
| `bfster build arquivo.bfster -o app` | Gera o executável. Sem `-o`, imprime o destino em `.bfster/`, separado por origem e perfil na beta3. |
| `bfster build arquivo.bfster --emit-c` | Imprime o código intermediário em C. |
| `bfster build arquivo.bfster --incremental` | Reutiliza o binário padrão quando o C gerado, a configuração verificada e o binário permanecem idênticos. |
| `bfster run arquivo.bfster --stats` | Escreve contadores de memória em JSON no stderr ao terminar normalmente. |
| `bfster mir arquivo.bfster` | Mostra símbolos, blocos, caminhos, disponibilidade de proprietários e destruições condicionais. |
| `bfster mir-exec arquivo.bfster` | Mostra o MIR executável do subconjunto experimental. |
| `bfster interpret arquivo.bfster --stats` | Interpreta sem gerar C e mostra passos e contagens lógicas de String. |
| `bfster test PASTA --audit-selection` | Executa a suíte completa e indica o que seria pulado. |
| `bfster test PASTA --affected` | Em Linux, seleciona testes com alteração própria ou de dependência. Usa a suíte completa em caso de dúvida. |
| `bfster bench arquivo.bfster` | Mede mediana, desvio absoluto mediano e percentil 95. |
| `bfster run arquivo.bfster -- 10 20` | Compila em diretório temporário e propaga o código de saída do programa. |
| `bfster test [pasta]` | Executa cada `.bfster` da pasta como programa independente. O padrão é `tests/`. |
| `bfster fmt arquivo.bfster` | Reindenta e remove espaços finais. Na beta3, preserva as linhas de comentários multilinha. Use `--check` para verificar sem gravar. |
| `bfster doctor`, `bfster version` | Testa compilação e execução local ou exibe a versão. |
| `bfster lsp` | Serve o protocolo LSP por entrada e saída padrão. |

`build`, `run` e `test` aceitam `--release`. A entrada padrão de `build`, `run`, `check` e `fmt` é `src/main.bfster`. A entrada pode importar módulos transitivos e pacotes locais.

### VS Code

Para empacotar e instalar a extensão localmente, use Node 22 e npm na raiz deste repositório.

```sh
cd editors/vscode
npm ci
npm run package
code --install-extension "$PWD/befaster-0.1.4-beta3.vsix" --force
```

A extensão usa o emblema B com setas. Para configurar o ícone dos arquivos no Material Icon Theme, siga as [instruções do editor](editors/vscode/README.md).

Abra uma pasta confiável e um arquivo `.bfster`. O botão ▶ executa o arquivo. Procure **BeFaster** na paleta para compilar, verificar, testar, medir desempenho e inspecionar a MIR. F2 renomeia um símbolo após validar que nenhuma referência mudou de declaração. Acompanhe o canal de saída **BeFaster**. Se o editor não localizar o comando, configure `befaster.compilerPath` com o caminho absoluto retornado por `command -v bfster` e recarregue a janela.

## Estado do projeto

A linguagem segue em desenvolvimento na série 0.x e pode ter mudanças incompatíveis. O GC opcional gerencia nós de grafo. Tarefas do pool aceitam i32 e callbacks restritos. Consulte [o que falta para 1.0](MATURITY.md). Consulte [gramática](LANGUAGE_SPEC.md), [tipos](TYPE_SYSTEM.md), [memória](MEMORY_MODEL.md), [arquitetura](ARCHITECTURE.md), [medições](BENCHMARKS.md), [roadmap](ROADMAP.md) e [guia de contribuição](CONTRIBUTING.md).

Licença [MIT](LICENSE).
