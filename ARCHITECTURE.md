# Arquitetura da BeFaster · desenvolvimento da 0.1.4-beta3

A [beta3.1](BETA14_31.md) adiciona operações de álgebra linear ao MIR, com orçamento e sem chamadas ao runtime. O backend C mantém um caminho portátil e um kernel AVX2 para painéis estreitos e colunas finais. O alvo direto ainda recusa essas operações.

O [guia da beta1](BETA14.md) delimita a parte autocompilável. A tabela abaixo lista a responsabilidade de cada componente em conjunto com o núcleo nativo.

## Verificação e execução na quinta rodada

O [núcleo](compiler/core.bfster) usa `ast_build` para reduzir operadores e ligar seus filhos em uma passagem. `module_visit` decide entre visita, reaproveitamento e erros de ciclo ou nome. Rust conserva a leitura, os caminhos canônicos, a materialização das árvores e os diagnósticos. O [ensaio do tradutor](scripts/seed_direct.py) preserva as funções de `seed.bfster` e substitui o ponto de entrada por uma chamada sobre um literal.

O [cache de análise](src/semantic.rs) mantém contextos separados para artefatos completos e para o sumário de `check --cache`. Os sumários registram efeitos e posição de uso do GC. A análise recompõe o grafo global e só devolve um relatório. `--no-files` continua usando o artefato completo. A chave inclui posições. Um deslocamento pode perder acertos para preservar os diagnósticos.

A [validação diferencial](src/validate.rs) parte de um programa tipado. A primeira imagem executável precede o folding. A segunda é verificada após a transformação. Cada imagem pode produzir assembly independente do C. Os dois caminhos C partem da representação tipada correspondente. O [comparador](src/validate_native.rs) conserva saída parcial, término e diagnósticos por entrada. Veja [limites e reprodução](BETA14_3_REVIEW.md).

## Contratos do runtime

A [política de retenção](compiler/policy.bfster) é compilada pelo seed. O coletor C só aplica essa política na coleta explícita com redução de capacidade. Os modos de código emitido e objeto compartilhado usam a mesma fonte. Os intrínsecos recuperáveis comunicam um código e um ponteiro de saída. O backend inicia a variante zerada e publica a carga de sucesso somente após a operação. A [beta2](BETA14_2.md) define os limites da recuperação.

## Fronteira do frontend

O [adaptador de cabeçalhos](src/parser/headers.rs) envia ao núcleo uma sequência de classes de tokens encerrada com zero. A função `declaration` devolve a posição seguinte, o índice do resultado opcional e triplas de nome, início e fim de tipo. Os índices conservam a posição no arquivo original. O host materializa a AST. A análise de corpos usa o núcleo BeFaster por padrão desde a quarta rodada. O controle Rust permanece acessível com `--no-default-features`.

Com `body-parser`, o [adaptador de blocos](src/parser/body.rs) passa até três classes de token e um vetor de três inteiros a `body_step`. O estado contém a fase, a posição ordinal do último if e o número de tokens consumidos. Cada chamada pede um fragmento ao host, encerra o bloco ou devolve um código de erro. Os estados de continuação distinguem o fim da instrução, uma escrita após expressão, o segundo extremo de um intervalo e o ramo após if. A rotina [binding](src/parser/binding.rs) traduz o plano de declaração produzido no núcleo. A função `match_head` reconhece padrões, capturas e separadores. As fases 6 e 7 de `body_step` tratam continuação de argumentos e listas. As fases 8 a 10 reconhecem prefixos, primárias, sufixos e fatias. A fase 11 reconhece segmentos de nomes. O núcleo determina ligações binárias, posições de Push e o vínculo visível de cada local. Rust mantém a tabela de nomes, a montagem dos nós, as cópias finais de Push e a resolução de módulos.

O [núcleo](compiler/core.bfster) determina também as componentes recursivas do grafo de efeitos. A decisão ocorre antes do folding e acompanha o programa tipado até o [MIR executável](src/mir/executable.rs), o emissor convencional e o emissor por unidades. O HIR com `Chain` mantém a largura de `elif` independente da profundidade. Veja as [invariantes e testes](BETA14_3_ROBUSTNESS.md).

A [segunda rodada](BETA14_3_EVOLUTION.md) documenta os contratos de diagnósticos, validação de transformações, consultas SMT-LIB e cache de objetos. O modo `--units` compila lotes de funções e pode usar vários trabalhadores. Com `--cache`, [snapshots por função](src/semantic.rs) permitem reutilizar tipagem e ownership em Linux. O grafo global de efeitos é recalculado. O interpretador e o [emissor x86-64](src/mir/executable/x64.rs) partem do MIR executável. Consulte os [limites e comandos](BETA14_3_NEXT.md) dos dois caminhos.

O [cache da sessão LSP](src/parser/cache.rs) compara intervalos completos de tokens após a especialização. Uma função com texto idêntico mas deslocada no arquivo requer novos spans. A cópia da árvore fica separada das mudanças de nomes e IDs do resolvedor. O servidor revalida todos os tipos e empréstimos do consumidor quando recebe uma alteração de dependência observada.

O [adaptador de tipos](src/check/order.rs) associa nomes a índices. A fila de `type_order` consome cada dependência por valor uma vez. Cada nó tem quatro inteiros que representam largura expandida, filhos pendentes, primeira aresta para um pai e profundidade. Cada ocorrência de um campo contribui para a largura. Os limites são 64 níveis e 65.536 campos expandidos.

O MIR de ownership representa uma região inteira ou desconhecida por zero, fatias por -1 seguido dos limites semiabertos e campos pela quantidade de índices seguida pelo caminho. O verificador de argumentos e o de fluxo usam `overlap`. O caminho de bloco único usa listas de empréstimos ativos por dono. O caminho geral e o comando mir preservam a análise de ponto fixo. O [oráculo de intervalos](tests/regions.rs) confere a mesma regra para argumentos, variáveis locais e controle de fluxo.

A [projeção executável](src/mir/executable.rs) é separada desse grafo. Identificadores de função apontam para tabelas de registradores tipados e sequências de instruções com alvos explícitos. A verificação propaga definições até um ponto fixo. O interpretador usa uma pilha de quadros iterativa. O compilador C continua recebendo a HIR. A [validação diferencial](BETA14_3.md) compara os dois caminhos antes que um passe novo seja adotado. A seleção de testes limita o reaproveitamento aos programas aceitos por essa projeção e com grafo de fontes completo e instruções classificadas como determinísticas.

## Componentes

O binário Rust `bfster` e o servidor LSP usam a biblioteca do mesmo pacote Cargo. A extensão JavaScript é cliente externo. O frontend não depende de VS Code ou de um compilador C instalado para executar `check`.

| Módulo | Responsabilidade |
|---|---|
| [lexer](src/lexer.rs) | Texto UTF-8, comentários, tokens e normalização de blocos. |
| [parser](src/parser.rs) | AST, precedência, limites de recursão e importações incorporadas e Push estrutural. |
| [check](src/check.rs) | Assinaturas, escopos, inferência, empréstimos nas chamadas e usos de símbolos. |
| [hir](src/hir.rs) | Estruturas tipadas com identificadores resolvidos. |
| [mir](src/mir.rs) | Grafo de controle, alcançabilidade, movimentos, limpeza por escopo, empréstimos locais, efeitos transitivos e retorno. |
| [expand](src/expand.rs) | Impressão normalizada após expansão sintática. |
| [Biblioteca](std/README.md) | Fontes BeFaster incorporadas ao executável. |
| [Saída](src/output.h) | Conversão decimal e buffer de linhas numéricas em release. |
| [bench](src/bench.rs) | Validação de saída e medições da CLI. |
| [fold](src/fold.rs) | Avaliação de constantes e redução de expressões em release. |
| [backend](src/backend.rs) e [runtime](src/runtime.h) | Emissão C, operações verificadas e destruição de textos. |
| [Operações](src/check/builtins.rs) | Tipagem de Gc, Weak e operações que podem realocar um vetor. |
| [GC](src/gc.h), [vetores](src/vector.h), [threads](src/parallel.h) | Partes opcionais do runtime, incluídas conforme o programa. |
| [Cache](src/incremental.rs) | Reutilização explícita de builds locais sem alterações. |
| [main](src/main.rs) | CLI, subprocessos, artefatos e runner. |
| [lsp](src/lsp.rs) e [extensão](editors/vscode) | JSON-RPC por stdio, integração com o editor e execução de comandos. |

O primeiro alvo testado é Linux x86-64. A camada C depende de builtins de GCC/Clang e da convenção de limpeza de variáveis desses compiladores. Acrescentar um alvo exige validar ABI, larguras, runtime, diagnósticos e execução antes de anunciá-lo.

Consulte [decisões](DECISIONS/001-foundation.md) e [pipeline](COMPILER_DESIGN.md).

## Compilação gradual em BeFaster na 0.1.2-beta

[grammar.bfster](compiler/grammar.bfster) produz a precedência binária usada pelo parser e a emissão de operações aritméticas verificadas. A cópia [generated.rs](compiler/generated.rs) permite construir sem uma versão anterior instalada. Para alterar essas regras, edite o gerador e regenere o arquivo a partir da raiz.

```sh
target/beta12/bfster run compiler/grammar.bfster --release > target/grammar.rs
cp target/grammar.rs compiler/generated.rs
cargo test --test bootstrap
```

O teste exige saída idêntica do novo compilador, normalizando fins de linha. A biblioteca e esse gerador já usam BeFaster. Ainda dependemos de Rust para o frontend, MIR, emissor e CLI, e de C para o runtime. O critério para chamar a linguagem de self-hosted será compilar o compilador escrito em BeFaster usando uma versão anterior e reproduzir o compilador e a suíte na etapa seguinte. Usar um backend externo continua compatível com esse objetivo.

## Custo do GC em release

[build.rs](build.rs) compila o GC uma vez para o alvo e separa a seção pública de [gc.h](src/gc.h). Operações pequenas de raiz, acesso ao nó e reutilização de referência fraca continuam visíveis ao otimizador. O CLI substitui o corpo pela interface apenas em release com GC e liga o objeto incorporado com descarte de seções ociosas. A chave incremental inclui o objeto quando há desligamento do GC. Debug, estatísticas e `--emit-c` mantêm o código completo para instrumentação. O objeto é específico da ABI. Os alvos desta entrega são Linux x86-64 e Windows GNU x86-64.

## Núcleo nativo da 0.1.3

O [bootstrap](scripts/selfhost.sh) usa o compilador escrito em [seed.bfster](compiler/seed.bfster). Sem o frontend Rust, regenera core.seed.inc, bfup.seed.inc, policy.inc e generated.rs. O [gerador local](compiler/host.rs) constrói o seed em cada build que altera os fontes do compilador interno e usa as quatro saídas de OUT_DIR. Os arquivos gerados na árvore de fontes servem de referência para testes. O adaptador C conserva a validação dos índices. A compilação do núcleo usa -ftrapv. A opção Cargo reference-core mantém uma segunda implementação gerada pelo pipeline completo. Leia os [limites do dialeto e as etapas](BETA13.md).

A etapa de [especialização](src/generic.rs) trabalha sobre tokens. A [resolução de módulos](src/modules.rs) precede a verificação de tipos. Os [padrões](src/check/patterns.rs) são validados e convertidos em ramos tipados antes da análise do MIR. O [pool](src/tasks.h) usa pthreads. O [kernel de matrizes](src/matrix.h) tem objeto pré-compilado em release sem estatísticas.

A CLI chama código gerado a partir de BeFaster durante a análise de cada programa. [O adaptador Rust](src/native.rs) descreve a ABI interna de fatias contíguas e strings terminadas por zero. A memória dos vetores pertence ao chamador. Funções nativas só escrevem nos parâmetros mutáveis e não retêm ponteiros. Uma alteração nessa ABI exige conferir protótipos e descritores dos dois lados.

| Origem | Executa em produção | Dependência restante |
|---|---|---|
| [core.bfster](compiler/core.bfster) | Varredura de tokens, comentários, literais, recuo e fechamento de blocos | BeFaster valida escapes e monta o fluxo. Rust materializa as strings dos tokens e converte literais na AST |
| Mesmo núcleo | Ordem pós-fixa dos operadores por pilha e regras binárias de tipos | Rust constrói a árvore, interpreta declarações, tipos e chamadas e resolve nomes |
| Mesmo núcleo | Interseção de valores disponíveis à frente e propagação de empréstimos vivos para trás até convergência | Rust constrói o grafo MIR, registra efeitos e atribui diagnósticos |
| [grammar.bfster](compiler/grammar.bfster) | Geração das regras de precedência e chamadas C de aritmética verificada | Emissão geral e otimização em Rust |
| [policy.bfster](compiler/policy.bfster) | Crescimento de vetores e limites adaptativos de coleta | Alocação, varredura do heap, destruição, arquivos e threads em C |
| [bfup.bfster](compiler/bfup.bfster) | Validação da CLI, escolha de versão, sequência de ações e estado das instalações | Rust executa ações e valida integridade, curl atende HTTPS |

A entrada do solucionador usa quatro inteiros por bloco (intervalo de operações e até dois sucessores). Cada instrução tem código, identificador, argumento e posição. A análise de movimentos percorre apenas proprietários sujeitos a movimento na verificação normal. `mir` reconstrói também os conjuntos completos. A análise de empréstimos percorre um alias por vez. O caminho sem empréstimos em bloco único usa identificadores densos e uma travessia para dois ou mais proprietários sujeitos a movimento. Grafos com junções mantêm a análise por dono.

### Reprodução

O estágio inicial usa `compiler/seed.c` versionado. HOST_CC seleciona o compilador C do host. Os programas gerados para o alvo nunca são executados no build cruzado. O Cargo compila as unidades nativas para o alvo, inclusive quando ainda não há bfster instalado. Para conferir os arquivos gerados sem sobrescrevê-los, rode na raiz

```sh
cargo build --release --locked
python3 scripts/bootstrap.py target/release/bfster --check
cargo test --locked --test bootstrap
target/release/bfster test compiler --release
bash scripts/selfhost.sh --from-c
python3 tests/differential.py target/beta13/bfster target/release/bfster --extended
```

A última comparação requer a beta anterior. Para atualizar somente os dois arquivos .inc de referência, remova `--check` do comando Python, revise o código gerado, recompile e repita a verificação. O adaptador do gerador reconhece as assinaturas do formato C atual e usa a posição do nome para recuperar a função. Uma mudança nesse formato pode exigir atualizar o script. O teste verifica igualdade dos trechos gerados. A construção integral continua exigindo Rust, C e Cargo.

## Interface nativa da 0.1.3

O descritor Array usa ponteiro, comprimento i32 e capacidade i32. Os comprimentos contam elementos, em Bytes contam octetos. Em Bytes o adaptador empresta a fonte UTF-8 com capacidade zero. A montagem de tokens produz pares de offsets semiabertos, com fim -1 para abertura de bloco, -2 para separador e -3 para fechamento. O adaptador materializa os nomes no host. O gerador de referência verifica os símbolos exportados antes de gravar os snapshots. As verificações de layout em [runtime_faults.c](tests/runtime_faults.c) cobrem tamanho e offsets no lado C.

O cache de fontes compara o conteúdo das dependências transitivas e as arestas canônicas, verifica hashes de pacotes e compara o produto atual byte por byte. A segunda camada usa o C gerado. A identidade local de ferramentas usa metadados em Linux. A cache não é uma fronteira de segurança. Não existe armazenamento de AST ou objetos independentes por função.
