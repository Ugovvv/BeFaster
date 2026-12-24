# Marcos da BeFaster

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
