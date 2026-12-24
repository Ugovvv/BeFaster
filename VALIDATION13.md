# Validação local da 0.1.3

24/12/2026, Linux x86-64. A base abaixo conserva os números anteriores. Uma execução repetida com outro compilador C avalia portabilidade e não multiplica a quantidade de casos.

| Medida | Beta | 0.1.3 | Fator |
|---|---:|---:|---:|
| Testes nomeados no Cargo | 105 | 119 | 1,13× |
| Fontes na comparação diferencial | 177 | 625 | 3,53× |
| Saídas nativas confrontadas | 121 | 313 | 2,59× |
| Programas BeFaster na pasta tests | 23 | 26 | 1,13× |

O conjunto Cargo reúne 105 testes da CLI, 5 unitários, 2 de bootstrap e 7 de propriedades. GCC e Clang passaram nos programas gerados. O núcleo de referência e o perfil otimizado também passaram. Um teste interno agora força a geração de assemble para o núcleo de referência. O gerador passou a falhar logo na ausência de qualquer símbolo esperado.

- A [comparação estendida](tests/differential.py) confrontou 476 aceitações e 149 rejeições da beta e da versão final. Os 192 novos programas executados com laços e desvios também têm um oráculo aritmético independente. Os demais casos novos confrontam a aceitação de escapes Unicode. A meta 2,5× foi superada nestas duas medidas de comparação, sem extrapolar para a quantidade de funcionalidades.
- [Propriedades](tests/properties.rs) cobrem 1.792 históricos de movimento, 64 combinações de ramos, 128 formas de match, 768 literais em bases diferentes, 192 limites decimais, cinco verificações de empréstimo e transferência, 65.536 escapes de quatro dígitos, 36 combinações de pares e 127 escapes de um byte. Um caso parametrizado continua sendo um único teste no total Cargo.
- Foram executados 29 exemplos, cinco unidades do compilador e 26 programas de teste. ASan e UBSan cobriram exemplos e testes. [Falhas simuladas](tests/runtime_faults.c) cobrem OOM, erro de criação de thread, fila sem publicação e prazo, com escrita em /dev/full no Linux. TSan passou em tasks e cancel. O rastreamento encontrou quatro alocações e quatro liberações em results13, em ambos os perfis. O GC foi comparado com 100 grafos e 300 coletas por perfil.
- [Matrizes](tests/kernels.bfster) com 101 casos de dimensões em i32 e f64 e [dez produtos adicionais](tests/matrix13.py) com saídas completas e três caminhos de erro. O teste de palavras compara 258 comprimentos ao separador de referência. [Plataformas](scripts/platform13.sh) executa kernels, results13 e cancel com GCC sem AVX e Zig com QEMU AArch64. A desmontagem do alvo ARM inclui operações vetoriais f64. Não foi compilada uma distribuição ARM64.
- [Benchmarks e dados brutos](benchmarks/stable13/README.md) separam aplicações, medição com OpenBLAS, tarefas e compilação. [Instalação](INSTALL.md) descreve a verificação local dos pacotes.

## Linha de base da 0.1.3-beta

Rodadas de 23 e 24 de dezembro de 2026. Linux x86-64. A validação Windows usa executáveis GNU para x86-64 e Wine. Os trabalhos de CI para macOS e Windows estão configurados e aguardam execução nativa. Os comandos de desenvolvimento partem da raiz do repositório.

| Área | Evidência |
|---|---|
| Rust e CLI | Cargo com GCC e Clang no backend de programas gerados. Cada rodada passou em 99 testes de integração em tests/native.rs, dois testes de bootstrap e quatro testes unitários. |
| Programas | 23 programas em tests, 29 exemplos e cinco unidades do compilador em release. |
| Memória | AddressSanitizer e UndefinedBehaviorSanitizer em exemplos e testes gerados em C. Rastreamento de alocações nos perfis debug e release. Em recover, 40 alocações, 40 liberações e zero bytes vivos ao final dos caminhos de sucesso e falha. |
| GC | A referência de alcançabilidade em Python validou 100 grafos e 300 coletas por perfil. |
| Compatibilidade | A comparação com a 0.1.2-beta.2 percorreu 177 fontes, com 156 aceitos e 21 rejeitados em ambas. Os 121 programas selecionados para execução tiveram saídas idênticas. |
| Matrizes | Comparação célula a célula em dez produtos, duas falhas por overflow e uma por dimensões. O executável matricial recompilado após a adição de try é idêntico ao binário cronometrado. |
| Bootstrap | Três gerações do seed com C idêntico. Regeneração das unidades da gramática, política de memória, núcleo e gerenciador. Execução independente dos testes de core e bfup no dialeto interno. |
| Distribuição | Instalação em diretório isolado, validação SHA-256, servidor HTTPS local de teste, alternância de versão e detecção de adulteração no Linux. Teste do ZIP extraído, caminhos com espaços e acentos, pacotes locais, matriz e bootstrap sem Rust. |

## Reprodução

```sh
cargo fmt --check
cargo clippy --all-targets --locked -- -D warnings
CC=gcc cargo test --locked
CC=clang cargo test --locked
cargo test --locked --features reference-core
cargo test --release --locked
cargo build --release --locked
HOST_CC=clang bash scripts/bootstrap-clean.sh
bash scripts/selfhost.sh
CC=clang bash scripts/selfhost.sh --from-c
python3 scripts/bootstrap.py target/release/bfster --check
target/release/bfster test --release
target/release/bfster test examples --release
target/release/bfster test compiler --release
python3 tests/matrix13.py
python3 tests/gc_model.py
python3 tests/ownership_trace.py
bash tests/sanitize.sh
bash scripts/races.sh
bash scripts/platform13.sh
python3 tests/differential.py target/beta13/bfster target/release/bfster --extended
```

A comparação diferencial requer o executável da beta anterior. O teste limpo utiliza as dependências Cargo já baixadas, recompila em diretório temporário vazio e omite todos os .inc e generated.rs. O compilador completo continua dependendo de Rust. O modo --from-c do selfhost verifica o subconjunto sem essa dependência.

## Pacotes

```sh
(cd editors/vscode && npm ci && npm run package)
python3 scripts/distribute.py target/previous/bfster
python3 scripts/test_bfup.py
bash scripts/linux-smoke.sh
bash scripts/windows-smoke.sh
python3 scripts/verify_bundles.py
python3 scripts/provenance.py
```

O alvo Windows exige Rust com x86_64-pc-windows-gnu, MinGW-w64, unzip e Wine para este ensaio. Os testes do ZIP usam o gerenciador e o frontend Windows, compilam o C emitido com MinGW no host Linux e executam os programas PE em Wine. Este protocolo não testa a instalação de um compilador C em uma estação Windows limpa. O VSIX foi empacotado localmente. O ensaio não instala a extensão no perfil do usuário.

## Limites da evidência

As [medições da beta](benchmarks/beta13/README.md) têm uma família de execução e três situações de compilação. Os intervalos representam a variabilidade das rodadas na máquina local. Os sanitizadores não demonstram ausência de corridas. Ainda faltam ensaios de concorrência em longa duração, falhas de alocação fora do texto, regressões de ABI, compatibilidade do editor, máquinas ARM64 e outros sistemas nativos. Consulte a [matriz de maturidade](MATURITY.md).
