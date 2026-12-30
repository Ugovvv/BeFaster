# Retenção de memória após rajadas de alocação

A pergunta é quando vale devolver a capacidade de um grafo cujo dono continua vivo. O [programa](burst.bfster) cria e liga 262.144 filhos ao todo, em lotes. Obtém uma referência fraca por filho, confere sua validade, limpa todas as arestas e exige que a coleta retire exatamente o lote. Os tamanhos multiplicados pelo número de lotes mantêm a mesma quantidade total de filhos.

## Resultados locais

Tempo de processo completo em milissegundos. Cada célula mostra mediana / p95. A última coluna mede a capacidade auxiliar após o último lote na beta2, antes da destruição do dono. A unidade é byte. A coluna compara a coleta normal com a redução de capacidade somente no último lote.

| Nós × lotes | beta1 normal | beta2 normal | beta2 reduz sempre | beta2 reduz no fim | Retenção normal → fim |
|---|---:|---:|---:|---:|---:|
| 64 × 4.096 | 38,45 / 79,57 | 38,38 / 101,27 | 37,06 / 75,39 | 39,68 / 98,10 | 1.744 → 1.744 |
| 8.192 × 32 | 26,40 / 30,24 | 27,15 / 32,34 | 30,56 / 35,70 | 27,97 / 32,48 | 228.144 → 0 |
| 131.072 × 2 | 45,36 / 48,17 | 46,09 / 48,17 | 47,19 / 51,08 | 45,34 / 48,29 | 3.203.160 → 0 |

O caso de 64 nós mantém buffers abaixo do limiar. O p95 variou muito, inclusive sem mudança de política. Evite interpretar as pequenas diferenças de tempo como ganhos. A beta2 normal ficou aproximadamente 2,9% e 1,6% mais lenta na mediana das duas cargas maiores. O objetivo da nova operação é liberar memória retida em momentos conhecidos pelo programa.

Com 8.192 nós, reduzir sempre fez 263.073 alocações contra 262.174 ao reduzir só no fim. A política final evita 899 alocações. Com 131.072 nós, o pico de bytes instrumentados foi 13.689.000 nas quatro configurações. A queda da retenção após o uso não reduz esse pico nem garante devolução de páginas ao sistema operacional.

| Nós | p95 / p99 da pausa normal beta2, µs | p95 / p99 com redução final, µs | Coletas por processo |
|---|---:|---:|---:|
| 64 | 3,95 / 4,10 | 3,94 / 4,22 | 8.193 |
| 8.192 | 576,65 / 657,96 | 287,19 / 530,38 | 289 |
| 131.072 | 6.104,48 / 6.258,06 | 6.060,21 / 6.376,72 | 27 |

Cada percentil acima é a mediana de cinco percentis de processos instrumentados. A janela inclui as últimas 8.192 coletas, inclusive a finalização. Com 27 amostras, p99 coincide com o máximo de cada processo. Uma execução sob carga variável é insuficiente para estabelecer limites de pausa.

## Protocolo

Intel i7-7500U, Linux x86-64, CPU lógica 2, GCC 16.2.1, C11, O3, contração de ponto flutuante desativada. O [script](run.py) emite C com os dois compiladores e usa o mesmo GCC. A referência beta1 e o modo normal beta2 usam collect nas duas ramificações. O modo sempre usa collect_trim nas duas. O modo final usa a decisão do programa. Ordem embaralhada por rodada com semente 142, dois aquecimentos e 21 amostras sem instrumentação por cenário. A medição inclui criação do processo e saída. O p95 é a vigésima observação ordenada.

As cinco execuções separadas com BF_STATS medem a tabela de Weak como capacidade × tamanho da entrada. O script insere uma leitura no ponto único de consulta dos bytes gerenciados para observar inclusive a versão antiga. Soma essa tabela à capacidade de arestas, excluindo o nó raiz. Verifica contagem de nós, saídas, alocações, destruições e bytes vivos ao sair. Os [dados completos](results.json) incluem todas as medições. O programa usa GC de uma thread. Consumo do alocador, fragmentação, RSS e outros sistemas estão fora desta medição.

Para repetir em Linux, compile a beta1 do commit 2130dc7 em outra árvore e coloque o binário em target/beta2/bfster-beta1. Na raiz da beta2 rode

```sh
cargo build --release --locked
taskset -c 2 python3 benchmarks/beta14_gc/run.py target/beta2/bfster-beta1 target/release/bfster
```

Pode-se selecionar outra CPU disponível. O script substitui results.json. Os tempos do coletor não medem compilação e não são uma comparação com outras linguagens.
