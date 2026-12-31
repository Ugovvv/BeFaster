# Memória

## Implementado e testado

Escalares são copiáveis. `str` referencia bytes estáticos UTF-8 terminados por NUL no backend. O programa não recebe ponteiros brutos. `String` é um proprietário local experimental restrito a `val`.

| Operação | Custo e efeito |
|---|---|
| `val a = String("olá")` | Uma alocação de comprimento em bytes mais um e cópia linear. |
| `val b = a` ou `val b = move a` | Transferência constante no mesmo bloco. O frontend invalida `a`, o backend zera seu ponteiro. |
| `val c = clone(b)` | Nova alocação independente e cópia linear. |
| `show(&b)` com parâmetro `&String` | Leitura compartilhada sem alocação. O parâmetro não escapa. |
| Saída normal do escopo | `cleanup` chama o destrutor, inclusive em `ret`, `brk` e `cont`. O ponteiro transferido já é nulo. |

Os movimentos também funcionam entre blocos. No caminho de saída em que o movimento ocorreu, a variável original não pode ser usada novamente. A [MIR](src/mir.rs) verifica junções e repetições. [Decisão e limites](DECISIONS/003-flow.md).

### Arrays e empréstimos

Um array não vazio tem uma alocação no heap, comprimento i32 e elementos contíguos do mesmo tipo. O backend valida a multiplicação de tamanho antes de alocar. Um array vazio dispensa alocação. O descritor emprestado guarda endereço e comprimento, sem destrutor. Um movimento transfere o descritor e zera a origem. Um subintervalo é validado antes do deslocamento do endereço. Pode haver uma vista local até seu último uso. Nenhuma fatia pode ser retornada.

Parâmetros aceitam empréstimos compartilhados e exclusivos de escalares e arrays. O compilador mantém os empréstimos de cada argumento até a conclusão da chamada e verifica argumentos posteriores, inclusive chamadas aninhadas. Um argumento exclusivo impede acessos concorrentes à mesma região. Um compartilhado impede novos empréstimos exclusivos sobrepostos. Fatias do mesmo proprietário podem coexistir quando os limites conhecidos provam separação. Os escalares já avaliados são copiados para temporários antes de chamadas que possam alterá-los. Não há empréstimos mutáveis de String.

Operações paralelas e o pool de tarefas podem criar threads. Não há FFI ou memória bruta exposta. Erros fatais encerram o processo sem desempilhar destrutores. Na beta3, são permitidas 512 ativações simultâneas de funções recursivas por thread. A próxima falha com código 101. O [limite lógico](BETA14_3_ROBUSTNESS.md) não mede bytes físicos, e quadros grandes ou cadeias acíclicas ainda podem esgotar a pilha. O [rastreador](tests/ownership_trace.py) instrumenta alocações de arrays e textos, remove cada endereço liberado do conjunto ativo e exige que ele termine vazio. Ele cobre caminhos normais em debug e release. ASan, LSan e UBSan complementam esses testes.

## Propriedade e empréstimos locais

O fluxo de disponibilidade de proprietários segue adiante por interseção. Para os empréstimos locais, a MIR percorre o fluxo inverso e une os usos futuros possíveis. A definição encerra a propagação. Enquanto uma vista compartilhada estiver ativa, a região protegida não pode ser modificada e o proprietário não pode ser movido. Uma vista exclusiva também bloqueia leituras diretas dessa região. A análise inclui laços, retornos e argumentos posteriores de chamadas. O destrutor do proprietário continua associado ao bloco.

Um `Vec<T>` mantém ponteiro, comprimento e capacidade. O crescimento usa alocação verificada, cópia do prefixo usado e destruição do buffer antigo. A capacidade cresce geometricamente a partir de quatro posições ou até o mínimo solicitado, se maior. Fatias só expõem a faixa válida. `push` tem custo amortizado constante. Remover um elemento do meio custa tempo linear. [Exemplo de reserva](examples/reserve.bfster).

## Heap de grafos

O [coletor](src/gc.h) é opcional, não móvel, síncrono e exclusivo da thread principal. A raiz forte fica viva até a saída do bloco, inclusive em `ret`, `brk` e `cont`. O chamador mantém as raízes dos parâmetros. Ligações internas são rastreadas, sem contar como raízes. Na coleta, cada raiz positiva inicia marcação iterativa. A varredura libera todos os nós sem marca, inclusive ciclos, seus textos e seus buffers externos. Custo de uma passagem proporcional ao total de nós e às ligações alcançáveis. A marcação dispensa recursão e alocação de uma pilha auxiliar.

O primeiro limite é 64 nós ou 65.536 bytes gerenciados. Antes de criar outro nó, o runtime verifica os dois limites. Após cada passagem, ajusta cada limite para o dobro do volume retido, respeitando os pisos iniciais. Não é um teto rígido de memória. Crescer apenas as ligações não dispara coleta. `@::collect()` permite antecipá-la. O programa varre o heap restante após o retorno normal de `main`.

`@::adopt(move s)` e `@::take_text(n)` transferem o mesmo buffer entre os domínios. Ambos percorrem a String para contabilizar bytes. `@::copy_text` cria um proprietário independente. O empréstimo da String original precisa ter terminado antes da adoção. Não há referência emprestada ao interior do nó. `Weak` tem 64 bits com índice e geração de 32 bits cada. A primeira referência fraca de um nó reserva uma entrada. As próximas compartilham o mesmo identificador. Consultas e promoções são O(1). A coleta invalida a entrada antes de liberar o nó e permite reuso com geração nova. A entrada é aposentada ao esgotar a geração. O vetor auxiliar cresce sob demanda. A coleta comum conserva sua capacidade. A partir da beta2, `@::collect_trim()` pode liberar tabelas sem alvos vivos e buffers de arestas vazios de pelo menos 256 entradas. Ao liberar a tabela, o coletor guarda a maior geração para que as novas entrem acima dela. Com geração máxima esgotada a tabela fica reservada. `@::weak_bytes()` mede essa capacidade separadamente. Veja os [contratos](BETA14_2.md). `gc_bytes` contabiliza nós, textos adotados e ligações externas. `--stats` também contabiliza o vetor auxiliar. Uma referência fraca pode promover um objeto ainda não varrido. [Exemplo de cache](examples/weak_cache.bfster) e [decisão 004](DECISIONS/004-hybrid.md).

## Instrumentação

`bfster run examples/gc_pressure.bfster --release --stats` escreve em stderr um objeto JSON após a saída normal. `allocations` e `drops` contam buffers do runtime. `peak_bytes` e `live_bytes` medem bytes requisitados, sem cabeçalhos de instrumentação, fragmentação do alocador, pilha ou bibliotecas. `copied_bytes` soma cópias de String e realocações de buffers, excluindo deslocamentos internos e escritas do usuário. `collections`, `reclaimed` e `peak_nodes` medem coletas, nós liberados e máximo alocado. Meça tempo sem instrumentação.

O [modelo independente](tests/gc_model.py) calcula alcançabilidade em Python e gera programas para comparar tamanho, descarte e mutação de cem grafos. [O teste de profundidade](tests/gc_stress.bfster) mantém uma cadeia de 20.001 nós. Permanecem pendentes testes de baixa memória, tempo individual das pausas e generalização para campos de estruturas de usuário.

## Atualização 0.1.1

`--no-gc` em `check`, `build`, `run`, `test` e `bench` recusa declarações de parâmetros gerenciados e operações do coletor, mesmo em funções não chamadas. Sem essa opção, um programa de proprietários e empréstimos que não alcança o domínio de grafos continua sem o coletor no binário. Use `bfster run examples/library.bfster --no-gc` para verificar.

Com `--stats`, `pause_samples` indica quantas pausas foram registradas para os percentis. `pause_p50_ns`, `pause_p95_ns` e `pause_p99_ns` usam o posto superior das últimas 8.192 passagens, ou de todas se houver menos. `pause_max_ns` abrange a execução inteira. A medição usa relógio monotônico, inclui marcação e varredura e contabiliza a coleta de saída quando houver nós. O valor é zero sem coletas. O perfil adiciona memória e custo de relógio. Veja [resultados](BENCHMARKS.md).

## Cargas e empréstimos da 0.1.3

Uma variante com String é um proprietário. O discriminante determina se a união contém um ponteiro vivo. Ao transferir a carga no sucesso ou erro de try, o emissor limpa o ponteiro original antes da saída do escopo. O retorno de um portador local transfere o registro e zera a origem. O braço de match recebe um empréstimo cuja origem é o portador. Uma referência nomeada a um campo de uma estrutura aninhada mantém a raiz emprestada até o último uso. A partir da 0.1.4-beta1, campos irmãos podem ser emprestados de forma independente. Um acesso ao registro pai abrange seus descendentes. Mover o dono, realocar ou modificar a estrutura de um Vec continua exigindo o fim dos empréstimos, inclusive de intervalos vazios. Consulte o [contrato e os exemplos da beta1](BETA14.md).

Os descritores Bytes do núcleo usam um ponteiro emprestado e o tamanho em bytes. O adaptador não estende a duração do conteúdo. O canal mantém os slots até o consumo ou drenagem, inclusive após expirar o prazo. Veja o [modelo de publicação do pool](RELEASE13.md).
