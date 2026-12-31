# Marcos da BeFaster

## Série 0.1.4

A prévia distribuída é a [0.1.4-beta2](BETA14_2.md). A [beta3 está em desenvolvimento](BETA14_3.md). A 0.1.3 é a última versão final. As próximas linhas são critérios de aceitação propostos, sujeitos ao que os testes revelarem.

A [quarta rodada da beta3](BETA14_3_NEXT.md) cobre parte dos critérios das betas 3.1 e 3.2. O trabalho continua na beta3. Os próximos critérios são reduzir o custo de leitura do cache, conferir os nove casos fora do MIR e ampliar o backend direto para dados compostos.

| Versão | Prioridade | Evidência exigida |
|---|---|---|
| 0.1.4-beta1 | Núcleo em BeFaster e segurança de memória | Gramática de declarações, ordem de tipos, projeções disjuntas e análise de blocos lineares. [Testes positivos e negativos](BETA14.md) e [sete cargas contra a 0.1.3](benchmarks/beta14/README.md). |
| 0.1.4-beta2 | Confiabilidade do runtime | [Recuperação, limites e falhas injetadas](BETA14_2.md), nova tentativa de pool e [medições de capacidade e pausas](benchmarks/beta14_gc/README.md). |
| [0.1.4-beta3](BETA14_3.md) | Equivalência e recompilação incremental | 1. Comparar AST e diagnósticos do parser de corpos em BeFaster. 2. Executar MIR e confrontar com o backend nativo. 3. Validar cache por função e assinatura, dependências transitivas e LSP. 4. Auditar seleção de testes contra a suíte completa. 5. Medir p95 abaixo de 100 ms após editar um corpo alcançável. |
| 0.1.4-beta3.1 | Vetorização e matrizes | Comparar caminhos escalares e vetoriais com dimensões irregulares e caudas. Verificar limites de i32 e erro de f64. Isolar custo de empacotamento e comparar com BLAS no mesmo número de threads em x86 e ARM. |
| 0.1.4-beta3.2 | Aplicações e concorrência | Medir aplicações completas de texto, grafos e serviços de longa duração. Exercitar saturação, cancelamento e encerramento. Relatar vazão, latências p95 e p99, memória e corridas. |
| 0.1.4-beta4 | Portabilidade e distribuição | Em sistemas limpos, instalar, atualizar, recusar pacote adulterado e reverter versão. Distinguir execução nativa da emulação. Definir identidade de assinatura e verificar compatibilidade com versões anteriores. |
| 0.1.4 | Revisão para a versão final | Repetir a matriz com os mesmos fontes dos artefatos, revisar regressões e incompatibilidades, testar o guia de migração e registrar limitações e pendências antes de publicar. |

Veja os experimentos propostos a partir de [Blood e Rattle](RESEARCH.md).

### Critérios que permanecem abertos

A [revisão atual](BETA14_3_ROBUSTNESS.md) permanece na beta3. O próximo passo do self-hosting é levar nomes qualificados, campos e expansão de Push ao núcleo. Depois, separar a arena de AST da interface de Rust, comparar os diagnósticos e migrar a tipagem e o lowering por operação. Para reduzir a dependência de C, a fronteira proposta é o MIR verificado com execução diferencial antes de tentar um backend nativo alternativo. A [pesquisa de alternativas](RESEARCH_BETA3.md) registra critérios de correção, custo e ABI.

A comparação com 16 linguagens fica para uma etapa própria. Começar por duas ou três, cada qual com uma pergunta delimitada. Exemplos são latência de diagnóstico após editar um módulo em 10 mil linhas contra Rust, compilação e linkedição de 32 funções contra C++ e produto matricial com caudas contra BLAS. Publicar fontes equivalentes, tolerâncias, distribuição de tempos, versões, threads, memória e casos perdidos. Não agregar as razões em um índice de superioridade geral.

### Por que começar pelo frontend

A separação de empréstimos determina quais programas são aceitos. Mover essa decisão para o núcleo exigiu oráculos independentes, inclusive para programas recusados. A migração dos corpos deve preservar esses contratos. A meta de autocompilação integral continua sendo reconstruir duas gerações do compilador completo sem Rust e comparar diagnósticos e resultados. O bootstrap do dialeto interno cobre apenas uma parte desse caminho.

O lexer já trabalha sobre os bytes da entrada. Há também seleção de caminhos vetoriais em execução, alternativa escalar e [comparação com OpenBLAS](benchmarks/stable13/README.md). As próximas etapas devem medir os custos restantes em aplicações. Para a meta de +210% a +320% de vazão, os [critérios de maturidade](MATURITY.md) exigem 3,1× a 4,2× na cesta predefinida e repetição independente. Ganhos locais em `bfster check` só medem a evolução da checagem.

## 0.1.3

Consulte o [guia da versão](RELEASE13.md), a [auditoria das oito frentes](MATURITY.md) e as [regressões de compilação e comparação de aplicações](benchmarks/stable13/README.md). A meta principal de autocompilação continua exigindo que duas gerações da CLI sejam construídas sem Rust.

## 0.1.3-beta

Consulte o [guia da beta](BETA13.md) e a [lista revisada de pendências para 1.0](MATURITY.md). As metas anteriores registram a evolução histórica e foram parcialmente antecipadas.

## 0.1.1 local

A entrega local inclui compilador nativo Linux x86-64, CLI, LSP, extensão, MIR com empréstimos nomeados, vetores, coleta opcional de grafos cíclicos, contagem paralela restrita e instrumentação. Os resultados desta máquina estão em [BENCHMARKS.md](BENCHMARKS.md). Inclui também a primeira biblioteca padrão, Push expandido e saída numérica com buffer.

## Prioridades propostas após 0.1.1

1. Revisar o coletor com perfis de pausas p50, p95 e p99, uso de memória sob pressão, grafos com muitas folhas e consultas fracas. Acompanhar a memória retida pela tabela de gerações de referências fracas.
2. Exercitar a análise de empréstimos com programas gerados, múltiplos caminhos e chamadas recursivas. Manter as verificações de overflow, limites e destruição em ambos os perfis.
3. Investigar as cargas acima de 70 ms, em especial `parallel_square`, registrando ciclos por operação, variação térmica e sensibilidade ao número de threads. Repetir em outra máquina. Separar ganhos de compilador e de algoritmo e acrescentar cargas de texto e grafos.
4. Validar empacotamento e atualização limpa do VSIX, integração contínua e exemplos em ambientes novos. Revisar a API e os problemas conhecidos com o mantenedor antes de publicar.

## Caminho indicativo até 1.0.0

| Etapa proposta | Resultado a validar |
|---|---|
| 0.1.x | Estabilização do núcleo, diagnóstico e memória. |
| 0.2.x a 0.3.x | Estruturas, enums, módulos e representação tipada de campos rastreáveis. |
| 0.4.x a 0.6.x | Genéricos, biblioteca padrão, pacotes, contratos e testes de compatibilidade. |
| 0.7.x a 0.8.x | Depuração, outros alvos, isolamento de tarefas, FFI e otimizações com provas de segurança. |
| 0.9.x | Candidatos de estabilização com especificação, política de compatibilidade e migração. |
| 1.0.0 | Núcleo e ferramentas estáveis após validação independente e auditoria das garantias documentadas. |

Essas etapas expressam prioridades de engenharia sem compromisso de data. A [missão original](design/MISSAO.md) continua orientando as metas de longo prazo.

## Plano comparativo após 0.1.3-beta

Uma meta de +210% a +320% de vazão corresponde a 3,1× a 4,2× para o mesmo trabalho. Medir contra o mais rápido entre C++ e Rust por carga. Registrar também perdas, RAM, tamanho, tempo de compilação e variação. Tratar famílias parametrizadas como uma família para a média geral.

| Área | Próximas entregas em ordem | Critério de avaliação |
|---|---|---|
| Compilação | Medir cada fase, armazenar módulos tipados, invalidar só dependentes | Build limpo, sem edição e com uma função alterada |
| Backend | Medir a geração de C, reduzir temporários, comparar LTO opcional | Tempo de link, código de máquina e tamanho por função |
| Texto | Guardar comprimento, criar iterador UTF-8, adicionar construtor com reserva | Varredura linear, bytes copiados e alocações por linha |
| Matrizes | Bloquear multiplicação, provar limites de índices, testar vetorização | Elementos/s para três tamanhos de cache, com overflow verificado |
| Memória | Auditar escapes, reutilizar buffers, oferecer arenas locais | Pico de RAM, alocações e encerramento sem vazamentos |
| GC | Medir pausas longas, ajustar limiares, estudar coleta incremental | p99 e máximo em grafos densos, ciclos e alta rotatividade |
| Paralelismo | Medir criação de threads, testar pool persistente, estudar divisão adaptativa | Escala de 1 a 4 núcleos, latência de tarefas pequenas |
| APIs | Estruturas e enums, resultados tipados, módulos do usuário | Modelo de árvore, leitura de arquivo e parser sem runtime externo |
| Autocompilação | Portar tokenização, depois parser e MIR, comparar fases | Mesmas árvores, diagnósticos e executáveis em duas gerações |
| Portabilidade | CI Windows nativo, testar Clang e GCC, preparar ARM64 | Instalar em ambiente limpo e rodar a mesma suíte |
| Distribuição | Assinar catálogo, publicar canal estável, testar reversão offline | Rejeitar versão falsa e preservar instalação em falhas |
| Comparação | Incluir ordenação, grafos, texto e processamento de sinais | Entradas e saídas iguais, amostras brutas e repetição independente |

Antes de declarar uma vantagem geral, repetir as famílias em pelo menos duas arquiteturas, com flags documentadas e limites equivalentes. Manter separados tempo de processo, tempo do algoritmo e custo de preparação.
