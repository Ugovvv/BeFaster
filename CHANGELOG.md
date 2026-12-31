# Histórico

## 0.1.4-beta3.1 em desenvolvimento

- [Referência matricial no MIR](BETA14_31.md), soma escalada, SIMD mascarado nas colunas restantes, controles de arredondamento e comparação com OpenBLAS.
- [Revisão da beta3](REVIEW_BETA3.md) com teste de carga, instalação padrão e conferência de pacotes por revisão Git.

## 0.1.4-beta3 — 2026-12-31

- [Consolidação](BETA14_3_CLOSE.md) com símbolos independentes da posição no cache de objetos, seleção por produto normalizado, auditoria multipacote e distribuição local com rollback para a beta2.

- [Revisão complementar](BETA14_3_REVIEW.md#revisão-complementar-de-3112) com sincronização incremental UTF-16, auditoria de pacotes e três repetições da meta de latência.

- [Quinta rodada](BETA14_3_REVIEW.md) com validação diferencial em até seis configurações, MIR para f64 e referências, sumários de verificação, testes seletivos de texto, construção de árvores em uma passagem, arrays e UTF-8 no alvo direto e reprodução do tradutor com entradas embutidas.

- [Quarta rodada](BETA14_3_NEXT.md) com parser de corpos ativado por padrão, cache de análise, grupos de compilação, alvo ELF experimental, verificação de contratos entre funções e MIR para memória, GC e canais. Inclui especialização matriz-vetor e cancelamento de tarefas por canal.

- [Revisão de robustez](BETA14_3_ROBUSTNESS.md) com identificação de ciclos em BeFaster, profundidade por thread, `elif` plano, listas largas, inicializadores compactos, troca atômica de fontes e locks, temporários fora do projeto e binários por origem.
- [Ferramentas da segunda rodada](BETA14_3_EVOLUTION.md) com `--timings`, `check --json`, `deps`, `--no-files`, `smt`, `validate`, `--units`, seleção por produto alcançável, coordenadas UTF-16 e MIR para agregados copiáveis.
- O parser experimental também decide padrões de match, separadores, prefixos, chamadas, índices e fatias em BeFaster.

- Parser opcional de blocos e prefixos de declarações locais em BeFaster, com [comparação contra a beta2](tests/parser_diff.py).
- `mir-exec` e `interpret` com verificação de fluxo e execução diferencial de operações escalares e String local.
- Cache por função no LSP, atualização de dependências observadas e opções `test --audit-selection` e `test --affected`. [Alcance e limites](BETA14_3.md).

## 0.1.4-beta2 — 2026-12-30

- [E/S e texto](BETA14_2.md) com try_read_limit, try_concat, try_substring e novos erros 17 e 18. Nova tentativa de pool após falha de criação parcial.
- [GC](MEMORY_MODEL.md) com collect_trim, weak_bytes, contagem de bytes liberados por redução de capacidade e tempo acumulado de pausa.
- [Teste das políticas](benchmarks/beta14_gc/README.md), [pesquisa de Blood e Rattle](RESEARCH.md), verificação dos pacotes e rollback para a beta1.

## 0.1.4-beta1 — 2026-12-30

- Cabeçalhos de funções, campos e variantes interpretados pelo núcleo BeFaster. Ordenação de tipos com diagnósticos distintos para ciclos, profundidade e tamanho.
- Escrita de campos escalares, empréstimos de campos irmãos e fatias disjuntas. Verificação de empréstimos ativos por dono em blocos únicos.
- Testes de truncamento, grafos e intervalos, [medições do frontend](benchmarks/beta14/README.md) e rollback entre beta1 e 0.1.3. [Guia e incompatibilidades](BETA14.md).

## 0.1.3 — 2026-12-24

- Núcleo BeFaster com validação de escapes, montagem dos tokens, análise linear de movimentos e extração de assinaturas. Bootstraps de referência e de produção exercitam a mesma API.
- Cargas String em variantes com destruição pelo discriminante, propagação de erros proprietários, leitura, cópia e escrita recuperáveis. Empréstimos nomeados de campos.
- Cancelamento em fila, espera com prazo e erros de pool. Produto f64 em blocos e contagem vetorial de palavras.
- Cache da árvore de fontes em Linux, navegação entre módulos, pacotes offline, rollback e manifesto de procedência. [Guia e compatibilidade](RELEASE13.md).

## 0.1.3-beta — 2026-12-24

- Build do núcleo a partir de fontes BeFaster, recompilação do seed e comparação dos arquivos gerados. Testes internos de core e bfup executáveis sem Rust.
- Propagação com try em Result e Option, com limpeza lexical verificada. Variantes com armazenamento compartilhado em uma união discriminada.
- Extensão VSIX de pré-lançamento e testes do conteúdo extraído dos pacotes.

## 0.1.3-beta — 2026-12-23

- [Guia da versão](BETA13.md) com bootstrap do núcleo independente de Rust, tipos genéricos, variantes, match e erros recuperáveis na conversão decimal.
- Ownership de registros aninhados, módulos transitivos, pacotes locais com lockfile e tarefas assíncronas de CPU em canais limitados.
- Multiplicação vetorial, objetos nativos reutilizáveis e cache incremental antecipado no Linux. [Ensaios com 16 referências](benchmarks/beta13/README.md).

## 0.1.2-beta.2 — 2026-12-23

- Núcleo de análise lexical, expressões, regras binárias e fluxo de ownership escrito em BeFaster. Bootstrap parcial com snapshots verificados.
- Registros com movimento de campos String, enums sem carga, módulos locais e externos, arquivos UTF-8 e argumentos de texto.
- BFS, graus de entrada, soma vetorial verificada e reduções paralelas especializadas.
- Sequência de ações do bfup em BeFaster e comando fetch. [Resultados experimentais](benchmarks/architecture/README.md).

## 0.1.1 — 2026-12-23

- Push por posição, novas condições com `<<> elif`, saídas extras, compatibilidade com a sintaxe inicial e `bfster expand`.
- Saída de múltiplos valores, `@::write`, inteiros em outras bases, separadores, expoentes decimais e intervalos inclusivos.
- Biblioteca escrita em BeFaster com 21 funções e quatro módulos incorporados. `bfster std` mostra as fontes.
- Emissão de funções alcançáveis, escrita numérica em buffer, referências fracas com geração, `--no-gc` e percentis de pausas.
- Ícones locais, comandos e snippets da extensão. Versão oficial local sem publicação externa.
- Comparação de 400 combinações de séries numéricas e 13 cargas gerais, com [relatório](benchmarks/REPORT.html).

## 0.1.1-beta — 2026-12-22

- GC opcional, ciclos, referências fracas, transferência de buffers nos dois sentidos e métricas de memória.
- Empréstimos locais até o último uso, vetores de quatro tipos e verificação de efeitos na redução paralela.
- Cache local optativo, perfil de memória no VS Code, novos exemplos e comparação de 13 cargas.
- A iteração anterior recebeu o rótulo local 0.2.0, reclassificado como início deste beta. Naquela etapa, o lançamento estável ficou pendente.

### Primeira iteração do beta

- MIR para fluxo de controle, retornos e disponibilidade de proprietários. Um ramo terminal pode mover um proprietário de fora do bloco. Condições booleanas literais afetam a análise de retorno.
- Arrays numéricos e booleanos, indexação verificada, fatias sem cópia e referências escalares. Empréstimos exclusivos em chamadas com verificação de conflitos.
- Argumentos inteiros pela CLI, `@::arg`, `@::count`, comandos `mir` e `bench`. O backend preserva a leitura de escalares antes de efeitos posteriores na mesma expressão.
- Eliminação de verificações de índice com prova local. Rastreamento de alocação e destruição para testes.
- VSIX com F2, comandos de fluxo e medição, snippets e suporte aos símbolos novos. Nove benchmarks e comparação separada das otimizações.

## 0.1.0 experimental — 2026-12-22

- Primeiro compilador nativo para Linux x86-64. Blocos indentados e com chaves, funções, variáveis, constantes, condições, laços e saída.
- Checagem estática, inteiros verificados, `assert`, redução de constantes e perfis de build.
- Ownership local de `String`, empréstimos imutáveis e expansão Push restrita.
- CLI, LSP, VSIX, exemplos, CI configurada e benchmark inicial reproduzível.

Não há compromisso de estabilidade de sintaxe ou ABI nesta fase. Mudanças incompatíveis serão descritas aqui.

## 0.1.2-beta local

- Gerenciador de versões `bfup` e pacotes Linux e Windows x86-64.
- GC pré-compilado em release e gerador de tabelas do frontend em BeFaster.
- Biblioteca com `text`, `sequence`, `matrix`, `signal` e `geometry` e operações UTF-8. Consulte [instalação](INSTALL.md) e [referência](std/README.md).
