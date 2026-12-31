# Diário de desenvolvimento

## 22/12/2026 — 0.1.0 experimental

A pasta começou vazia. Inicializados Git local e pacote Cargo. Os anexos foram preservados em [missão](design/MISSAO.md) e [proposta](design/PROPOSTA_ORIGINAL.md) como material histórico. Para comportamento atual, consulte [especificação](LANGUAGE_SPEC.md) e [roadmap](ROADMAP.md).

### Entrega e verificação

- Compilador e CLI em `src/`, cinco programas em `examples/`, testes em `tests/`. Criados ELF em `.bfster/release/`. A execução direta confirmou a saudação, Fibonacci de 20 igual a 6765 e 25 primos abaixo de 100.
- Testes Rust com GCC e Clang, 2 unitários e 11 de integração por execução. `cargo test --release --locked`, Clippy com avisos tratados como erros e rustfmt passaram. Casos negativos incluem sintaxe, tipos, uso após movimento e Push inválido. Os testes nativos exercitam debug e release.
- `bfster test` e `bfster test --release` passaram em dois arquivos. `bash tests/sanitize.sh` instrumentou o C otimizado pelo frontend, compilado com Clang -O1, ASan e UBSan com detecção de vazamentos. Sem alertas nos programas exercitados.
- Compilador instalado em `~/.cargo/bin/bfster` com Cargo. Confirmados `bfster doctor` e `bfster version`. Pacote `editors/vscode/befaster-0.1.0.vsix` instalado como `befaster-local.befaster@0.1.0` pelo CLI do VS Code. Nenhuma publicação externa.
- Em `editors/vscode`, `npm ci`, `npm run package` e `npm test` passaram. Host real do VS Code 1.149.0 em perfil isolado com diagnóstico durante edição, correção, definição, hover, check, build, run, test e execução do ELF imprimindo 42. O ambiente registrou avisos EMFILE nos observadores de arquivos do VS Code. Não foram alterados limites do sistema. O teste usa sincronização de documentos pelo editor.
- Workflow em `.github/workflows/ci.yml` configurado. Validação feita localmente. Não houve execução em runner remoto.
- [Medições](BENCHMARKS.md) com dados brutos preservados. As metas de desempenho e de segurança geral continuam pendentes.

### Continuidade

Iniciar pela MIR e pelo teste de movimento em um ramo com retorno antecipado descrito no [roadmap](ROADMAP.md). Reexecutar [a suíte](CONTRIBUTING.md) antes de atualizar a instalação. Manter os JSON anteriores para comparações. As decisões sobre backend, sintaxe e verificação estão em [DECISIONS](DECISIONS/).

## 22/12/2026 — início da 0.1.1-beta (rótulo local anterior 0.2.0)

- Próximo critério de 0.1 atendido para o subconjunto implementado. [MIR](src/mir.rs) com blocos, saídas, movimentos e interseção por ponto fixo. [Decisão 003](DECISIONS/003-flow.md). Testes atualizados para aceitar movimentos válidos entre blocos e retorno garantido por condição verdadeira.
- Arrays de tamanho fixado na criação, vistas, fatias, referências de leitura e exclusivas em chamadas e argumentos i32. Exemplos novos em [flow](examples/flow.bfster), [sort](examples/sort.bfster), [sieve](examples/sieve.bfster) e [merge_sort](examples/merge_sort.bfster).
- Instalados Cargo bfster 0.2.0 e VSIX local 0.2.0. `bfster doctor`, `bfster mir examples/flow.bfster`, build release e execução dos exemplos validados. Nenhum upload ou publicação. Os artefatos instalados em 0.1 foram atualizados.
- Passaram 22 testes Rust por rodada (3 da biblioteca, 1 do binário e 18 de integração), com CC=gcc, CC=clang e cargo test --release. Um deles compara 72 execuções de binários com referências independentes para 18 entradas por exemplo e por perfil. Os quatro arquivos de `bfster test` passaram nos dois perfis. Clippy, rustfmt e ASan/LSan/UBSan passaram.
- O rastreamento de ownership cobriu 2.013 alocações em cada combinação de perfil e backend e nenhuma ficou pendente. Os testes não cobrem limpeza em encerramento fatal.
- Host gráfico isolado do VS Code validou diagnósticos, correção, definição, hover, F2 e seis comandos (check, build, run, test, mir, bench). O sistema ainda registrou avisos de limite de observadores inotify. `npm ci` e `npm run package` passaram. A CI remota não foi executada.
- [Nove cargas](BENCHMARKS.md) com C++ e Rust, além de [comparação controlada do frontend](OPTIMIZATION.md). A meta local adotada foi p95 de execução abaixo de 70 ms. Sete cargas atingiram o alvo. Os programas originais de primos seguem acima de 160 ms de mediana. Os ganhos por escolha de algoritmo estão separados dos de compilação.
- Próximo marco em [ROADMAP.md](ROADMAP.md). Priorizar duração de empréstimos locais antes de permitir redimensionamento. Repetir os testes de memória e preservar as amostras nas próximas medições.

## 22/12/2026 — 0.1.1-beta, memória e execução

O lançamento 0.1.1 continua pendente. O número anterior 0.2.0 identificava uma compilação local. A versão do Cargo segue o [formato de pré-lançamento SemVer](https://semver.org/). O VSIX local usa 0.1.1 no manifesto, nome 0.1.1-beta e a propriedade PreRelease confirmada no XML. Atualizei as instalações locais do bfster e do VSIX. Nenhum pacote, tag ou release foi publicado.

### Comparação do volume de entregas

Antes de implementar esta rodada, adotei três contagens verificáveis com base no registro anterior. Os multiplicadores descrevem o acréscimo sobre o acréscimo anterior. Eles não medem qualidade global, velocidade média ou esforço.

| Indicador | Adição anterior | Adição nesta rodada | Razão | Total atual |
|---|---:|---:|---:|---:|
| Testes Rust | 9 | 47 | 5,22× | 69 |
| Programas em tests | 2 | 9 | 4,50× | 13 |
| Exemplos executáveis | 4 | 16 | 4,00× | 25 |

As comparações de desempenho passaram de nove para treze cargas. O aumento nesta categoria foi de quatro cargas, frente a seis na rodada anterior. A meta de 4× foi aplicada aos três indicadores da tabela.

### Entregas técnicas

- [Decisão 004](DECISIONS/004-hybrid.md) e [modelo](MEMORY_MODEL.md) com raízes lexicais, marcação iterativa, varredura, ligação fraca por ID e controle por bytes e objetos. Duas ligações armazenadas dentro do nó evitam alocações em grafos de baixo grau. `adopt` e `take_text` transferem o buffer original.
- MIR com propagação inversa de usos de empréstimos e efeitos transitivos de predicados paralelos. Vetores de quatro tipos, fatias nomeadas, operações de crescimento, inserção e remoção. A prova de limites do frontend exclui o proprietário redimensionável.
- `parallel_count` com isolamento de efeitos, `run --stats`, `build --incremental`, LSP, snippets, gramática e comando de perfil de memória no VS Code.
- [Resultados](BENCHMARKS.md) com dados brutos e dispersão. Nove de treze cargas cumpriram p95 abaixo de 70 ms. Quatro controles permanecem acima. O experimento de memória separou instrumentação e medição de tempo.

### Verificação local

- 69 testes Rust por rodada com GCC, Clang e Cargo em release. Rustfmt e Clippy sem avisos. Os 13 programas de teste e 25 exemplos passaram em debug e release e na execução com ASan, LSan e UBSan.
- O rastreador cobriu 22.140 alocações por combinação de backend e perfil, sem pendências. O modelo Python conferiu cem grafos e trezentas coletas explícitas por combinação de perfil e backend. Isso não cobre falhas fatais ou todos os grafos possíveis.
- `npm ci`, teste real da extensão em janela isolada, empacotamento e `bfster doctor` passaram. O host gráfico registrou avisos de limite de observadores de arquivos. O teste validou completions, diagnósticos, navegação, renomeação e sete comandos. O workflow de CI foi ampliado e a execução remota segue pendente.
- Próximo foco sugerido em [ROADMAP.md](ROADMAP.md) inclui pausas de GC, custo de identificadores fracos, teste com outras máquinas e investigação do desempenho da versão paralela por quadrados.

## 23/12/2026 — 0.1.1 oficial local

- Revisados parser, HIR, MIR, backend, runtime, CLI, LSP e VSIX. Push usa saídas indexadas, aceita ramos condicionais e múltiplas substituições. `bfster expand` imprime o programa com a estrutura explícita. A forma legada continua aceita.
- Suporte a várias expressões em `out`, `write` sem separação automática, novos literais e fim inclusivo em laços. Quatro bibliotecas incorporadas, 21 funções em BeFaster. Mantido frontend Rust conforme a [decisão 005](DECISIONS/005-release.md).
- Tabela de referências fracas com geração, `--no-gc`, métricas de pausas em `--stats`, emissão de funções alcançáveis e conversão decimal em buffer. A tabela troca memória auxiliar por consultas em tempo constante e o build do programa de teste de referências ficou mais caro.
- Compilador e VSIX atualizados localmente. Manifesto numérico 0.1.1 sem a propriedade de pré-lançamento. O ícone da extensão é uma adaptação do emblema B com setas. A associação de usuário do Material Icon Theme para arquivos `.bfster` aponta para um SVG independente com a imagem original incorporada. O manifesto gerado do tema e os bytes instalados foram conferidos.
- 88 testes Rust em cada rodada com GCC, Clang e Cargo release. 16 testes em BeFaster, 28 exemplos e modelo de cem grafos em debug e release com ambos os compiladores C. Clippy, rustfmt, ASan, LSan, UBSan e rastreamento de alocações passaram. A janela de testes do VS Code validou oito comandos e o LSP. A integração contínua remota não foi executada.
- [Comparações completas](BENCHMARKS.md) com duas rodadas gerais, 400 combinações de fluxos numéricos em duas configurações de referências, tempos de compilação e medições pareadas da tabela de referências fracas. Foram mantidas as versões anteriores dos resultados. Verificados o DOM em jsdom e o relatório interativo no Brave com Playwright. O host de testes do editor registrou avisos de limite de observadores de arquivos. A integração passou mesmo com esses avisos.
- A distribuição local é gerada por `python3 scripts/package.py` após build e empacotamento do VSIX. O script verifica a versão, extrai a distribuição em diretório temporário, executa doctor e um programa que importa a biblioteca. Nenhuma publicação em serviço externo.

## 2026-12-23 · 0.1.2-beta local

Preservada a 0.1.1. GC pré-compilado em release, tabelas de gramática geradas em BeFaster, 28 funções em cinco módulos novos, sete operações de texto e distribuição via bfup para Linux e Windows x86-64. Documentação em [INSTALL](INSTALL.md), [biblioteca](std/README.md), [arquitetura](ARCHITECTURE.md) e [medidas](BENCHMARKS.md).

Validação Linux com Clippy, 90 testes em cada backend GCC e Clang, 17 programas, ASan/UBSan, modelo do GC e rastreamento de ownership. Gerenciador testado com troca de versão, arquivo corrompido e espelho HTTPS temporário. Wine executou instalação, verificação, consulta da versão e checagem da biblioteca. Dois programas compilados com MinGW em Linux passaram no Wine, incluindo o teste da biblioteca e weak_lookup ligado com o objeto do GC Windows. Windows nativo e publicação externa continuam pendentes.

## 2026-12-23 · 0.1.2-beta.2

O [núcleo escrito na linguagem](compiler/core.bfster) passou a decidir varredura, indentação, agrupamento binário, tipagem de operadores e os dois fluxos de dados de ownership. O compilador ainda é híbrido. [Arquitetura e bootstrap](ARCHITECTURE.md). [Quadro de maturidade](MATURITY.md). [Resultados e comandos](benchmarks/architecture/README.md).

A suíte passou com 97 testes em GCC, em Clang e no perfil release, 20 programas de testes, 29 exemplos e quatro fontes do compilador. A comparação diferencial com a beta anterior deu 156 aceitações e 21 rejeições coincidentes. As 121 saídas executadas foram idênticas. UBSan/ASan rodaram nos exemplos, nos testes e nas fontes do núcleo compiladas como programas. O modelo do GC validou 100 grafos e 300 coletas por perfil. Testes de rastreamento não registraram proprietários pendentes nas cargas avaliadas. Clippy e verificação dos arquivos gerados passaram.

Os dois ZIPs foram conferidos. No Linux, instalação local, troca, fetch sem ativação, corrupção e recuperação HTTPS por espelho local passaram. Wine instalou o pacote Windows, verificou SHA-256, versão, análise dos registros e do próprio núcleo. Falta Windows nativo. A distribuição é local, sem publicação de binários em servidor.

## 23–24/12/2026 — 0.1.3-beta

- O seed recompila o próprio dialeto e regenera o núcleo de produção, a política de memória, as regras de precedência e o plano de ações do bfup. O build limpo sem arquivos .inc e generated.rs passou. A CLI completa continua híbrida.
- Especialização estática, união discriminada, match, Option, Result e propagação com try. Estruturas proprietárias aninhadas têm destruição recursiva. O rastreamento de recover conferiu 40 pares de alocação e liberação em cada perfil.
- Imports transitivos, pacotes por SHA-256, canais i32 e pool de tarefas de CPU. Em Linux o cache de builds sem imports pode evitar o frontend. O backend pode reutilizar o executável quando a análise produz o mesmo C.
- [Resultados](benchmarks/beta13/TABLES.md) em uma família de matrizes e três cenários de compilação. A meta de superioridade geral segue aberta.
- [Validação](VALIDATION13.md) local com GCC, Clang, núcleo de referência, release, sanitizadores e execução dos ZIPs extraídos. Os binários Windows foram validados sob Wine. Para conferir o conteúdo dos dois arquivos, use `python3 scripts/verify_bundles.py`.

## 24/12/2026 — 0.1.3

Pacotes finais locais e VSIX sem marcador de pré-lançamento. [Guia](RELEASE13.md), [validação](VALIDATION13.md) e [balanço das oito metas](MATURITY.md). Migração da montagem de tokens e da validação de escapes, verificador linear de movimentos, Result com String, erros de E/S, cancelamento e cache transitivo. O teste de referência detectou a remoção de assemble pelo filtro de funções alcançáveis. O teste interno e o gerador foram corrigidos. Comparação de 625 programas e [cesta com quatro aplicações](benchmarks/stable13/README.md). O build sem alterações melhorou. O frio e a edição alcançável regrediram.

## 30/12/2026 — 0.1.4-beta1

O [guia da prévia](BETA14.md) reúne a migração da gramática de declarações e da ordenação de tipos, a análise de regiões e os limites do bootstrap. A revisão também recusa fatias sobre campos escalares. O [estudo do frontend](benchmarks/beta14/README.md) preserva as amostras e as regressões. Os pacotes incluem o [roteiro até a 0.1.4](ROADMAP.md) e o exemplo de empréstimos disjuntos.

## 30/12/2026 — 0.1.4-beta2

A [pesquisa](RESEARCH.md) orientou o protocolo de medição e o tratamento das fronteiras entre componentes. O primeiro protótipo devolvia capacidade em toda coleta. O [estudo com rajadas](benchmarks/beta14_gc/README.md) motivou separar collect_trim de collect. A [prévia](BETA14_2.md) também trata falhas parciais do pool e de escrita.

## 30/12/2026 — preparação da 0.1.4-beta3

O [relatório de validação](BETA14_3.md) registra a migração do controle dos blocos e declarações locais para BeFaster. O parser experimental foi confrontado com a beta2 em 2.243 entradas. O MIR executável conserva a análise de ownership anterior. Um teste de limite revelou que o primeiro tradutor criava uma saída inalcançável em laços incondicionais. Após a correção, 454 programas do histórico concordaram com os perfis nativos.

A árvore de cada função agora pode ser reaproveitada no LSP. A verificação semântica continua completa. A auditoria de seleção reproduziu falhas diretas e transitivas. No teste das 600 funções a candidata atingiu a meta de edição nas três sessões e a própria beta2 repetida teve p95 semelhante. A separação de objetos nativos por função permanece pendente. Os pacotes distribuídos continuam na beta2.

## 31/12/2026 · 0.1.4-beta3 em desenvolvimento

- A partir de `c4bf0ae`, pesquisa de Blood, Rattle e alternativas em [RESEARCH_BETA3](RESEARCH_BETA3.md). A [segunda rodada](BETA14_3_EVOLUTION.md) implementou métricas e diagnósticos estruturados, coordenadas em uma passagem, padrões em BeFaster, recuperação e agregados no MIR, SMT, comparação finita de folding, gerador tipado, cache de objetos por função, análise de efeitos e seleção por produto.
- Reproduzidas oito falhas em `eb4a79c` em pasta descartável, incluindo sinal 11 e perda de bytes. [Correções e limites](BETA14_3_ROBUSTNESS.md) incluem detecção de componentes recursivos implementada em BeFaster, cadeias planas, listas largas, expressões primárias, publicação de edições e isolamento dos destinos de compilação.
- O gerador de C para constantes reduziu o custo dos dois ensaios de listas. A [repetição de edição](benchmarks/beta3/evolution/README.md) de `f29d059` registrou 59,246 ms no p95 em 600 funções e 67,336 ms no p95 no cenário por unidades. O primeiro build por unidades custou 875,85 ms. A revisão não encerra a beta3, não altera artefatos distribuídos nem estabelece superioridade geral entre linguagens.
- A suíte de 171 testes passou em três configurações. Bootstrap limpo, seed, oráculos, compilação cruzada e limites de cada evidência estão no relatório de robustez. O teste de profundidade foi acrescentado à CI. As próximas frentes são AST e Push em BeFaster, cobertura de ownership no MIR e cache semântico com grafo de invalidação.

## 31/12/2026 — 0.1.4-beta3 · quarta rodada

[Relatório e comandos](BETA14_3_NEXT.md) e [séries de medição](benchmarks/beta3/round4/). O parser de corpos em BeFaster é padrão. A ferramenta continua parcialmente autocompilada. O novo backend direto serve ao subconjunto escalar de Linux x86-64. O cache de análise permanece optativo após medição de custo. Não houve tag, pacote ou mudança da versão publicada.

O conjunto local chegou a 186 testes na configuração padrão. O diferencial passou com 37 controles, 467 execuções históricas, 149 rejeições e nove casos ainda sem suporte no MIR. ASan, UBSan e TSan passaram nos scripts locais. Os seis programas de scripts/platform13.sh passaram em x86-64 sem AVX e ARM64 emulado. A comparação de matriz-vetor é contra a revisão anterior da própria BeFaster.

## 31/12/2026 · 0.1.4-beta3, quinta rodada

[Relatório, lacunas e comandos](BETA14_3_REVIEW.md). A suíte padrão local passou em 199 testes. Foram executados os 476 programas aceitos do corpus histórico no MIR e 458 no x64. Os testes de autonomia reproduziram a gramática e as quatro saídas do tradutor com entrada embutida. O caminho de verificação incremental ficou menor em disco. A latência da compilação via C sob carga segue acima da meta. A distribuição continua na beta2.

## 31/12/2026 · 0.1.4-beta3, revisão complementar

A CI da quinta rodada passou nos três sistemas. A [revisão complementar](BETA14_3_REVIEW.md#revisão-complementar-de-3112) registra 202 testes locais, auditoria de três pacotes, resultados da sincronização incremental e três repetições da medição de recompilação.

## 31/12/2026 · consolidação da 0.1.4-beta3

[Resultados e reprodução](BETA14_3_CLOSE.md). 203 testes na configuração padrão local. A revisão estabilizou nomes para objetos, auditou oito pacotes e produziu arquivos locais para Linux e Windows com histórico de versões. A verificação de integridade de ambos os ZIPs, o espelho HTTPS local, o rollback para a beta2 e o pacote Linux extraído passaram.

## 31/12/2026 · revisão e início da 0.1.4-beta3.1

A [CI da beta3](https://github.com/Ugovvv/BeFaster/actions/runs/53045549081) passou nas três plataformas. Os testes do pacote Windows via Wine e do manifesto local passaram. A [revisão](REVIEW_BETA3.md) mediu concorrência e mostrou a lacuna no MIR. A [beta3.1](BETA14_31.md) começou com referência matricial, vetorização de colunas restantes e três séries de comparação em uma thread. A suíte local passou em 207 testes. Os ZIPs da beta3 continuam disponíveis.
