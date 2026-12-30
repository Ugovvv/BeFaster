# BeFaster 0.1.4-beta2

Esta prévia trata de falhas recuperáveis, memória retida pelo GC e reinicialização de workers. A 0.1.3 continua sendo a última versão final. Consulte a [instalação](INSTALL.md), o [estudo do GC](benchmarks/beta14_gc/README.md), a [pesquisa de Blood e Rattle](RESEARCH.md) e o [roteiro](ROADMAP.md).

## Ler um arquivo com orçamento de bytes

```bfster
fn read_label(path: str): Result<String,i32>:
    val body = try @::try_read_limit(path, 4096)
    val label = try @::try_concat("Lido: ", body)
    ret Result<String,i32>::Ok(move label)

fn main():
    val answer = read_label("data.txt")
    match answer:
        Ok(s):
            @::out(s)
        Err(code):
            @::out("Erro", code)
```

Salve em label.bfster e execute `bfster run label.bfster --release --no-gc`. Sem o arquivo, a saída contém o código 10. Um arquivo de exatamente 4.096 bytes é permitido. O limite refere-se ao conteúdo, sem incluir o terminador interno, a cópia concatenada ou buffers do sistema. O mecanismo atual requer arquivo posicionável e não fornece uma leitura atômica em caso de alteração simultânea.

| Operação | Resultado e contrato |
|---|---|
| `@::try_read_limit(path, n)` | Result&lt;String,i32&gt;. Limite i32 negativo dá 17 antes da abertura. Tamanho representável maior que n dá 17 antes da alocação do texto. n igual a zero aceita arquivo vazio. |
| `@::try_substring(s, a, b)` | Result&lt;String,i32&gt;. Copia o intervalo de bytes [a,b). Exige 0 ≤ a ≤ b ≤ tamanho e fronteiras UTF-8, inclusive para fatia vazia. Intervalo inválido dá 18. |
| `@::try_concat(a, b)` | Result&lt;String,i32&gt;. Aloca o resultado uma vez e conserva as entradas. Tamanho acima de INT32_MAX dá 12. |
| `@::try_write_file` e `@::try_append_file` | Result&lt;i32,i32&gt;. Em sucesso, devolvem o número de bytes após fechar o arquivo. Só continuam uma escrita curta quando houve progresso e nenhum indicador de erro. |
| `@::try_pool(n)` | Result&lt;i32,i32&gt;. Se falhar a criação de uma thread, sinaliza parada e aguarda todas as iniciadas antes de devolver 25. Pode-se tentar outro tamanho. Um pool completo permanece fixo. |

O operador `try` propaga o erro e libera proprietários locais no caminho de retorno. O [exemplo executável](tests/recovery14.bfster) exercita cópias, recortes e concatenação. Em `"aç🙂"` os índices válidos são 0, 1, 3 e 7. Para selecionar o emoji use `@::try_substring("aç🙂", 3, 7)`.

### Quais erros são recuperáveis

| Código | Significado e ação |
|---:|---|
| 10 / 11 | Arquivo de leitura ausente / outra falha de abertura. Verifique caminho e acesso. A escrita usa 11 para falha de abertura. |
| 12 | Posicionamento ou tamanho não suportado. Use uma entrada menor ou um arquivo regular. |
| 13 | Leitura incompleta, tamanho alterado detectado ou falha ao fechar a leitura. Descarte o resultado. |
| 14 | Conteúdo UTF-8 inválido ou NUL. A API aceita texto. |
| 15 | Falta de memória ao criar o texto de uma operação recuperável. Tente um conteúdo menor. |
| 16 | Escrita sem progresso, erro de escrita ou fechamento. Pode haver truncamento ou prefixo já gravado. Confira o destino antes de repetir um append. |
| 17 / 18 | Orçamento de leitura inválido ou excedido / intervalo de texto inválido. |
| 20–26 | [Erros do canal e do pool](RELEASE13.md). O comportamento de 25 mudou conforme a tabela acima. |

O contrato de escrita termina no fechamento do fluxo. Não há fsync, substituição atômica nem rollback de bytes gravados. Os atalhos `write_file` e `append_file` continuam devolvendo bool. Os atalhos `substring`, `concat` e `read_file` continuam fatais em caso de falha. A concatenação agora recusa resultados acima de INT32_MAX antes da alocação. Falta de memória em nós, vetores ou canais, referência fraca expirada promovida, falha de join e violações de limites em operações fatais encerram o processo com código 101. Nesse caminho não há promessa de destruição ordenada de todos os locais.

## Liberar capacidade após uma fase de trabalho

`@::collect()` e o caminho automático conservam a capacidade de estruturas auxiliares para reutilização. Ao terminar uma fase que alocou muitas arestas ou referências fracas, use `val removed = @::collect_trim()`. O resultado i32 é o número de nós removidos. Ele pode valer zero mesmo quando a capacidade cai. A operação não move nós. A [política em BeFaster](compiler/policy.bfster) considera apenas buffers vazios com capacidade mínima de 256 entradas.

- As arestas de um nó alcançável só voltam ao armazenamento embutido se a lista estiver vazia.
- A tabela de referências fracas só pode ser descartada quando todas as entradas perderam seus alvos. A próxima geração parte do maior número já usado. Ao esgotar 32 bits conserva-se a tabela e aposentam-se entradas saturadas. Assim um identificador antigo não é reutilizado.
- `@::weak_bytes()` informa em i64 os bytes reservados pela tabela. `@::gc_bytes()` mantém a medida de nós, textos e arestas externas. Ambos exigem GC habilitado.
- `--stats` acrescenta `peak_weak_bytes`, `trimmed_bytes` acumulados e `pause_total_ns` de todas as coletas. O acumulado de bytes pode ultrapassar o pico quando há ciclos de alocação e liberação.

Execute `bfster run tests/trim14.bfster --release --stats`. O [teste](tests/trim14.bfster) mantém uma raiz, preserva um filho durante a coleta e depois recria a tabela várias vezes. O modo sem GC continua disponível para [operações de texto](tests/recovery14.bfster).

## Verificação no repositório

```sh
cargo build --locked --release
cargo test --locked
cargo test --locked --features reference-core
cargo test --locked --release
bash scripts/selfhost.sh --from-c
bash tests/sanitize.sh
bash scripts/races.sh
python3 tests/gc_model.py
python3 tests/text_model.py
python3 tests/ownership_trace.py
python3 scripts/verify_bundles.py
python3 scripts/test_bfup.py
```

Os dois últimos comandos exigem pacotes locais preparados conforme [INSTALL.md](INSTALL.md). O teste de falhas usa Linux, Clang, pthreads e /dev/full. O [teste de E/S](tests/io_faults.c) injeta 100 combinações de tamanho de transferência e posição de parada, falha de fechamento, conteúdo truncado, bytes extras e falta de memória. O [teste do coletor](tests/gc_retention.c) força gerações extremas nas duas configurações de arestas. O [teste do pool](tests/runtime_faults.c) interrompe a criação depois de zero a quatro workers e executa trabalho após uma nova tentativa. Os testes cobrem cenários definidos e não provam segurança universal.

### Evidência local da beta2

| Validação | Resultado |
|---|---|
| Cargo padrão, núcleo de referência e release | 134 testes em cada configuração |
| Programa de comparação com 0.1.4-beta1 | 625 entradas, 476 aceitas e 149 rejeitadas com concordância. 313 saídas de execução idênticas |
| Casos .bfster | 29 testes, 29 exemplos e 5 programas do compilador |
| [Modelo de texto](tests/text_model.py) | 24.104 intervalos de bytes e 919 leituras em cada perfil. As 2.327 alocações de cada execução foram liberadas |
| [Modelo de grafos](tests/gc_model.py) | 100 grafos e 300 coletas em cada perfil |
| Geração de C | Três gerações idênticas do seed. Seis programas em x86-64 sem AVX e em ARM64 emulado |
| Instrumentação local | ASan e UBSan nos testes e exemplos. TSan na criação parcial do pool, tarefas e cancelamento |

Esses resultados não incluem uma execução nativa em macOS ou Windows. O pacote Windows é cruzado em Linux. O manifesto local usa chave temporária de teste.

O frontend, a CLI e o runtime seguem parcialmente em Rust e C. A política de retenção é gerada pela cadeia de bootstrap. O [roteiro](ROADMAP.md) mantém a migração de corpos e a compilação incremental para a beta3.
