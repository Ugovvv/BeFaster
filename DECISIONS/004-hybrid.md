# 004 — Domínios de memória no 0.1.1-beta

## Decisão e pesquisa

Manter destruição determinística para `String`, arrays e vetores. Adicionar um domínio gerenciado opcional de nós com identificador, carga inteira, texto opcional e ligações ordenadas. Avaliar essa primeira representação antes de aceitar estruturas arbitrárias.

A [documentação de Rust sobre ciclos](https://doc.rust-lang.org/book/ch15-06-reference-cycles.html) ilustra como um ciclo de referências fortes mantém contagens positivas. Exigir que o programador marque uma aresta fraca por ciclo complica grafos mutáveis. Escolhemos rastrear ligações fortes, contando apenas raízes locais. O [guia do GC de Go](https://go.dev/doc/gc-guide) discute o custo de percorrer objetos vivos e a relação entre frequência e memória. Aqui a coleta é síncrona, sem compactação, com limites por objetos e bytes. O modelo de [gc-arena](https://docs.rs/gc-arena/latest/gc_arena/) motivou restringir os pontos de saída do domínio.

A [RFC 2094 sobre lifetimes](https://rust-lang.github.io/rfcs/2094-nll.html) motiva a análise de usos sobre o grafo de controle. A decisão local é conservadora para fatias e restringe a criação de empréstimos nomeados a proprietários diretos. A [documentação de Vec](https://doc.rust-lang.org/std/vec/struct.Vec.html) descreve a invalidação de ponteiros por realocação. Em BeFaster, operações que podem mudar o descritor ficam em instruções completas e `reserve` pede uma capacidade total mínima.

## Invariantes e alternativas

- Um construtor sempre deposita o resultado em `val`. Parâmetros `Gc` são protegidos pela raiz no chamador. Atribuição entre raízes cria outro vínculo lexical. Nenhum ponteiro interno do texto ou do vetor de ligações é exportado.
- A coleta só ocorre na thread principal. Os trabalhadores da redução paralela são checados transitivamente antes da emissão. Habilitar mutação concorrente exigiria outro protocolo de sincronização.
- Não há barreira de escrita porque o programa não modifica o grafo durante a coleta. Identificadores fracos monotônicos evitam reviver uma referência com um endereço reciclado. Busca linear é um limite desta implementação.
- A marcação usa uma lista de trabalho dentro dos nós. Uma arena de região retém tudo até o fim da região. Seria útil para lotes descartados em conjunto, mas não resolve o descarte seletivo demonstrado em [fanout](../tests/fanout.bfster).
- Guardar duas arestas dentro do nó aumenta o tamanho de folhas em dois ponteiros. [Experimento com ciclos](../BENCHMARKS.md) mostra o benefício quando os nós têm sucessores. Ainda faltam distribuições de grau variadas e percentis de pausas isoladas.

## Validação e saída do beta

Comparar contagens com conjuntos de alcançabilidade independentes, exercitar grafos profundos, retornos e ciclos, rastrear alocações, testar GCC e Clang, executar sanitizadores. Esses testes não constituem prova formal. Antes de estabilizar, revisar custo de raízes, comportamento sob pouca memória, falhas nos sistemas de threads e cobertura em outras máquinas.
