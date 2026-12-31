# BeFaster 0.1.4-beta3 · quinta rodada

Revisão de 31/12/2026. A versão distribuída permanece na beta2. Esta rodada fecha a lacuna de nove exemplos do MIR, adiciona comparação nativa à CLI e testa um caminho alternativo do tradutor de bootstrap. Consulte a [rodada anterior](BETA14_3_NEXT.md) e a [matriz de maturidade](MATURITY.md).

## Estado dos cinco critérios

| Critério | Evidência verificável | Limite ou próxima verificação |
|---|---|---|
| Parser de corpos em BeFaster | Padrão ativo, construção de árvores em uma passagem, controle legado, comparação de diagnósticos e contratos dos dois caminhos na CI | Rust ainda materializa nós, mantém símbolos e coordena a resolução. A migração integral continua depois da beta3 |
| Execução diferencial | 476 dos 476 programas aceitos executados no MIR e no backend C. 149 rejeitados na análise. Nenhuma exclusão no corpus do MIR | E/S geral, outros serviços e agendamento concorrente requerem modelos adicionais. O x64 tem cobertura própria |
| Cache por função e assinatura | Sumários menores em `check`, HIR completa separada, testes de grafo transitivo, permissões de efeito, deslocamentos, corrupção e oito verificações concorrentes | Reposicionar declarações pode invalidar várias funções. CLI e LSP ainda têm caches distintos |
| Seleção de testes | Edições diretas, transitivas e de texto comparadas à execução integral. Auditoria mantém a execução de todos os testes | Continuar com projetos reais e históricos maiores. Modo seletivo só em Linux, por adesão |
| p95 de edição abaixo de 100 ms | 34,99 ms no x64 para o cenário de 33 funções. O experimento recompila o programa nesse alvo | `--units` chegou a 230,61 ms na mesma série. Repetir em máquina dedicada e reduzir custos de pré-processamento, compilação e linkedição |

Os limites dizem respeito ao que os ensaios conseguem mostrar. A versão continua em desenvolvimento. Em três repetições com menor carga, o modo por objetos atingiu a meta. O critério de latência sob carga continua aberto.

## Como reproduzir uma divergência

Em Linux x86-64 com Rust, GCC e binutils, a partir da raiz, use fontes confiáveis. Os modos nativos executam código com as permissões da conta.

```sh
cargo build --release --locked --bin bfster
bf=target/release/bfster
"$bf" validate examples/sieve.bfster --range 0 32 --native --x64
"$bf" validate examples/merge_sort.bfster --range -2 2 --native --x64
CC=missing-cc "$bf" validate compiler/core.bfster --range 0 0 --x64
"$bf" build examples/sieve.bfster --release --emit-asm
```

1. O primeiro comando de validação percorre 33 valores de `arg(0)`. A segunda validação cobre inclusive entradas negativas que disparam uma asserção. Um erro esperado em todas as variantes é registrado em `traps` e o primeiro em `first_trap`.
2. O padrão executa o [MIR](src/mir/executable.rs) antes e depois de simplificar expressões constantes. `--native` acrescenta C com e sem otimização. `--x64` acrescenta os dois ELF diretos. Cada variante é construída uma vez a partir do mesmo programa já analisado.
3. O [comparador](src/validate_native.rs) compara saída padrão, saída de erro e código de término por entrada. Preserva texto já escrito antes da falha. No Windows normaliza CRLF. As duas imagens do MIR comparam também métricas do modelo de memória. O verificador de [controles](tests/mir_controls.py) confere separadamente métricas nativas.
4. `equivalent_on_range` retorna 0. `diverged` retorna 1 e inclui a primeira entrada divergente. Diagnósticos de compilação também podem retornar 1. Uma operação sem suporte retorna 2. `inconclusive` retorna 3 quando a observação não pode ser concluída. Os [testes](tests/validate_native.rs) injetam uma saída deliberadamente incorreta para conferir a testemunha.
5. O intervalo padrão vai de −16 a 16 e aceita até 1.024 valores inclusivos. `--steps` limita cada interpretação, com um milhão de passos por padrão. O validador limita cada fluxo capturado a 65.536 bytes e cada execução nativa a cinco segundos. Não há isolamento nem limite de tempo para as ferramentas de compilação. A concordância vale para as entradas observadas. As variantes compartilham frontend e partes da representação.

## O que passou para BeFaster

- [ast_build](compiler/core.bfster) liga filhos enquanto reduz a precedência e reaproveita a área de triplas. O controle anterior usa pós-fixa e outra pilha. O [teste do adaptador](src/native.rs) confronta todas as 55.987 sequências de zero a seis operadores com seis níveis de precedência.
- `module_visit` distingue entrada e saída, reaproveitamento no diamante, ciclos, conflito de vínculos e nomes reservados. [Rust](src/modules.rs) mantém a tabela de nomes, a leitura e os caminhos dos arquivos.
- Os testes de `core`, `bfup`, `grammar` e `policy` executam com `CC=missing-cc`. O gerador de gramática reproduz `compiler/generated.rs` byte a byte.
- [seed_direct.py](scripts/seed_direct.py) preserva as funções do tradutor, substitui o `main` de E/S por uma entrada literal e confronta o MIR e o ELF de release com os arquivos versionados. As seis traduções incluem normalização de layout e emissão. Os quatro resultados são `seed.c`, `core.seed.inc`, `bfup.seed.inc` e `policy.inc`. O C emitido é tratado como dado. O [bootstrap tradicional](scripts/selfhost.sh) continua verificando três estágios com compilação de C.
- A CLI, o verificador de tipos completo, parte da análise de ownership e da construção do MIR, o emissor, o runtime e o instalador continuam dependendo de Rust ou C. A autocompilação completa exige que um compilador produzido pela própria linguagem reconstrua a ferramenta sem o frontend hospedeiro, com equivalência observável e bootstrap reproduzível.

## Cobertura da máquina de referência e do alvo direto

O [MIR executável](src/mir/executable) recebeu f64 com preservação do zero negativo, arrays de f64, referências escalares e a campos aninhados, vistas imutáveis de bytes, operações de texto, fatias UTF-8 e reduções de soma, contagem, algum e todos. As reduções são sequenciais no interpretador. A concordância dos valores não verifica escalonamento, corridas ou desempenho paralelo.

Os 43 controles dirigidos incluem falhas de aritmética, saídas parciais, posse, referências e erros de limites. Dos 625 históricos, 476 chegaram à execução e 149 foram rejeitados. Cinco exemplos usaram argumento 511 para limitar o trabalho de execução. O filtro paralelo manteve o milhão de elementos. A comparação adicional antes e depois do folding usou −2 a 2, com 2.380 entradas e 11 falhas coincidentes.

No [alvo Linux x86-64](src/mir/executable/x64.rs), arrays de bool, i32 e i64 usam respectivamente 1, 4 e 8 bytes por elemento. Descritores apontam para o armazenamento compartilhado entre fatias. O dono libera a região. Há referências escalares, cópia e transferência de strings, concatenação, prefixo, sufixo e checagem dos dois extremos das fatias UTF-8. O montador e o linker são GNU as e ld. O modo experimental recusa operações que ainda não implementa.

A [alocação de registradores](src/mir/executable/x64/registers.rs) só ativa em release. Variáveis escalares definidas uma vez podem ocupar r8 a r12 dentro de uma região linear. Endereço tomado, uso atravessando uma junção de fluxo ou chamada e operação com convenção incompatível preservam o armazenamento em pilha. A reserva total do quadro ainda é conservadora.

O [controle direto](tests/direct_corpus.py) cobre 458 programas, 2.290 entradas e quatro falhas coincidentes, sem usar CC. Os 18 exemplos restantes incluem vetores, f64, registros, GC e concorrência. A lista registra o conteúdo permitido fora do alvo. O teste falha se um novo programa aceito ficar sem suporte. O [controle do MIR](tests/mir_controls.py) exige a execução de todos os aceitos.

## Cache e escolha de testes

Em Linux, `check --cache --timings` grava o sumário de efeitos e a posição de GC por função em um domínio separado. `analysis_read_bytes` contabiliza a carga útil dos registros lidos. O tamanho em disco inclui a estrutura do cache. A consulta com `--no-files` mantém a análise completa. Assinaturas, tipos e posições fazem parte da invalidação. O grafo de chamadas e os efeitos globais são reavaliados inclusive quando o chamador vem do cache.

`test tests --audit-selection` executa tudo e registra o que seria pulado. `test tests --affected` só pula produtos determinísticos com histórico válido. `test tests` executa a suíte integral. As operações puras de texto entraram na lista explícita. GC, tarefas, histórico incompleto ou inválido e dependências desconhecidas provocam execução integral. Veja [casos de seleção](tests/selection.rs) e [cache](tests/semantic.rs).
## Resultados de desempenho

Linux x86-64, Intel Core i7-7500U, máquina compartilhada sob carga. As séries são locais. Os números em ms usam mediana e p95 por posto mais próximo, incluem criação de processo e têm variação entre sessões. O [diretório de medições](benchmarks/beta3/fifth) preserva amostras individuais, afinidade e identificadores dos binários. Os dados de edição e de compilação completa foram coletados antes da promoção a registradores. A série de execução compara as duas revisões diretamente.

### Verificação após editar uma constante

[check5.py](benchmarks/beta3/check5.py) usa 12 condicionais por função auxiliar, três aquecimentos e 21 medidas por modo, em ordem pseudoaleatória, com CPU 1. Em cada edição muda o corpo de `f7`, com o mesmo comprimento. A referência é a [quarta rodada](https://github.com/Ugovvv/BeFaster/commit/bae88a07252f81215037df66cf20f2cab063d7d7).

| Série e funções | Cache anterior | Limpo atual | Sumários atuais | Arquivo anterior → atual |
|---|---:|---:|---:|---:|
| [Inicial](benchmarks/beta3/fifth/check.json) 129 | 52,52 / 63,93 | 49,04 / 68,81 | 36,71 / 54,11 | 272.877 → 5.201 B |
| Inicial 513 | 156,79 / 173,72 | 143,63 / 154,37 | 97,64 / 118,55 | 1.151.853 → 20.561 B |
| [Repetição](benchmarks/beta3/fifth/finalcheck.json) 129 | 40,61 / 46,81 | 37,19 / 54,40 | 27,08 / 39,17 | 272.877 → 5.201 B |
| Repetição 513 | 163,89 / 234,46 | 142,61 / 221,52 | 100,11 / 162,64 | 1.151.853 → 20.561 B |

As medianas do cache caíram de 30% a 39% em relação ao anterior. A redução de cerca de 98% em disco vale para o sumário de verificação. Os registros de HIR usados em outros comandos continuam maiores.

### Latência de edição até o binário

O [mesmo protocolo da quarta rodada](benchmarks/beta3/round4.py) edita uma das 32 auxiliares chamadas por `main`, usa CPUs 0 e 1, mede 21 edições após quatro rodadas iniciais e verifica cada resultado. A [série](benchmarks/beta3/fifth/build.json) registrou 248,84 / 311,54 ms em `--incremental`, 141,62 / 230,61 ms em `--units`, 169,53 / 224,39 ms em lotes de oito com dois trabalhadores e 28,22 / 34,99 ms no x64. Em `--units`, as medianas por etapa foram 29,3 ms de pré-processamento, 50,4 ms de compilação de objeto e 55,2 ms de linkedição. A soma de medianas não representa uma execução específica. As séries anteriores tiveram carga diferente.

### Compilação completa

[native5.py](benchmarks/beta3/native5.py) mede da invocação ao binário e verifica o resultado fora do cronômetro. A [série inicial](benchmarks/beta3/fifth/native.json) tem 21 observações após três aquecimentos, em ordem embaralhada. GCC e G++ 16.2.1 com otimização O3, C++20, rustc 1.98.1 com nível 3 e binutils 2.46.1. Cada ferramenta usa seu pipeline normal, sem Cargo para Rust. As bibliotecas, verificações e padrões de linkedição diferem.

| Carga | BeFaster x64 | BeFaster via GCC | C++ | Rust |
|---|---:|---:|---:|---:|
| Crivo de 1 milhão | 19,31 / 34,15 | 176,24 / 222,11 | 815,86 / 960,81 | 279,86 / 353,90 |
| Merge sort de 200 mil | 22,36 / 42,33 | 277,61 / 373,46 | 940,34 / 1164,40 | 308,26 / 410,83 |

### Execução e efeito da promoção a registradores

[registers.py](benchmarks/beta3/registers.py) compila uma vez cada implementação e intercala as execuções na CPU 1, com três aquecimentos e 31 amostras. As [medições](benchmarks/beta3/fifth/registers.json) exigem 78.498 primos e checksum 355.567. O x64 antes e depois corresponde ao código de `d73a65e` e `0a2a571`.

| Carga | x64 anterior | x64 com registradores | BeFaster via GCC | C++ | Rust |
|---|---:|---:|---:|---:|---:|
| Crivo | 36,21 / 40,65 | 28,52 / 31,47 | 11,22 / 13,11 | 10,22 / 13,10 | 8,74 / 10,64 |
| Merge sort | 154,36 / 162,55 | 120,39 / 128,96 | 31,69 / 35,43 | 25,88 / 30,61 | 29,54 / 36,03 |

As referências estáticas a slots locais caíram de 140 para 62 e de 322 para 160. A mediana de execução do x64 caiu 21,2% e 22,0%. A compilação direta favoreceu o ciclo de desenvolvimento nesses dois programas. Para execução intensiva, o backend C continua a melhor escolha entre os dois do BeFaster. Rust liderou o crivo e C++ liderou a ordenação. Esses ensaios não sustentam uma conclusão sobre superioridade geral.

## Reprodução

Use uma cópia da árvore para cada revisão e salve os binários em caminhos separados. `old` aponta para a quarta rodada. `stack` aponta para a revisão anterior à promoção a registradores. Para reproduzir as séries iniciais de compilação use `stack`. Testes de comparação com a beta2 exigem o histórico Git.

```sh
cargo fmt --check
cargo clippy --locked --all-targets --all-features -- -D warnings
cargo test --locked
cargo build --locked --release --bin bfster
bf=target/release/bfster
python3 tests/parser_diff.py
python3 tests/parser_diff.py --reference-core
python3 tests/mir_controls.py "$bf" --corpus
python3 tests/direct_corpus.py "$bf"
python3 scripts/bootstrap.py "$bf" --check
python3 scripts/seed_direct.py "$bf"
bash scripts/selfhost.sh
bash scripts/selfhost.sh --from-c
taskset -c 1 python3 benchmarks/beta3/check5.py "$old" "$stack"
taskset -c 0,1 python3 benchmarks/beta3/round4.py "$stack"
taskset -c 1 python3 benchmarks/beta3/native5.py "$stack"
taskset -c 1 python3 benchmarks/beta3/registers.py "$stack" "$bf"
```

## Revisão complementar de 31/12

A [CI da quinta rodada](https://github.com/Ugovvv/BeFaster/actions/runs/53012044313) passou em Linux, macOS e Windows. A comparação com a beta2 cobriu 4.179 entradas, das quais 683 aceitas, 614 com falhas de análise, 153 com falhas léxicas e 2.729 com falhas de sintaxe. O controle local com `--reference-core` teve as mesmas contagens. A execução de cada plataforma cobre os comandos explícitos do [workflow](.github/workflows/ci.yml). Os testes integrais com GCC, Clang e sanitizadores concentram-se em Linux.

### Três repetições da edição de corpo

Revisão `fb81628`, mesmo hardware e [protocolo](benchmarks/beta3/round4.py), afinidade 0 e 1, governador powersave, leitura inicial de aproximadamente 3,50 GHz nas duas CPUs lógicas. A carga média do último minuto no início das séries foi 3,36, 3,51 e 3,13. O sistema permaneceu compartilhado. Cada célula mostra mediana / p95 em ms. As 63 edições medidas por modo foram distribuídas igualmente entre as séries. As duas últimas colunas usam 129 funções. As demais usam 33 funções alcançáveis.

| Série | Incremental | Objetos | Lotes de oito | x64 | Check | Check com cache |
|---|---:|---:|---:|---:|---:|---:|
| [1](benchmarks/beta3/review/recheck1.json) | 101,63 / 119,10 | 60,45 / 76,11 | 72,25 / 90,22 | 11,52 / 17,06 | 14,51 / 16,39 | 11,00 / 13,83 |
| [2](benchmarks/beta3/review/recheck2.json) | 102,84 / 110,25 | 59,41 / 64,48 | 73,46 / 101,64 | 11,06 / 12,65 | 15,18 / 18,32 | 11,06 / 12,03 |
| [3](benchmarks/beta3/review/recheck3.json) | 102,18 / 109,03 | 59,91 / 64,96 | 73,55 / 79,27 | 10,57 / 11,54 | 14,75 / 15,67 | 10,94 / 11,83 |

`--units` e `--x64` cumpriram p95 abaixo de 100 ms nas três repetições. O modo `--incremental` por programa completo ficou acima nas três. A mudança de carga impede atribuir a diferença de tempo entre sessões apenas às alterações do compilador.

### Edições no servidor da linguagem

O [servidor](src/lsp.rs) anuncia sincronização incremental e aceita também substituição total. Segue a ordem dos intervalos descrita na [especificação didChange do LSP](https://github.com/microsoft/language-server-protocol/blob/gh-pages/_specifications/lsp/3.17/textDocument/didChange.md). Cada intervalo UTF-16 se refere ao resultado do anterior. O servidor ignora versões atrasadas e valida o lote antes de atualizar a árvore. Se a edição for inválida, as consultas ficam suspensas até um novo texto integral ou reabertura. O limite de mensagem e de documento é 32 MiB.

O [ensaio](benchmarks/beta3/edits.py) alternou duas sessões em um documento de 600 funções, com emoji antes da alteração e edições ora válidas, ora inválidas. Os diagnósticos, intervalos e versões coincidiram em 106 alterações. Após cinco aquecimentos, os [101 pares](benchmarks/beta3/review/edits.json) transmitiram 1.876.286 bytes com texto integral e 28.087 bytes por intervalos, incluindo cabeçalhos das requisições de alteração. A redução foi de 98,5%. A latência mediana / p95 foi de 3,29 / 4,43 ms com texto integral e 3,33 / 4,78 ms com intervalos. O ganho observado é de tráfego. O servidor ainda monta o texto e reavalia o documento.

O [teste com pacotes](tests/selection.rs) forma um diamante com três pacotes e quatro testes. Alterar a dependência sem atualizar o arquivo de lock exige a suíte integral. Após atualizar o lock, a seleção executou exatamente os dois testes afetados e identificou as mesmas falhas da suíte completa. A suíte Rust local passou em 202 testes na revisão complementar.

```sh
cargo test --locked --test selection
cargo build --locked --release --bin bfster
timeout 30s python3 tests/lsp_watch.py
timeout 45s taskset -c 1 python3 benchmarks/beta3/edits.py target/release/bfster
```

## Para encerrar a beta3

1. Repetir o cenário incremental em ambiente dedicado, registrar carga e frequência e atacar a cauda do caminho C. Preservar invalidação de headers, ferramentas e flags.
2. Ampliar a auditoria de seleção em projetos de vários pacotes e edições no LSP. Verificar também mudanças de posição e alterações simultâneas.
3. Conferir os três sistemas na CI e revisar artefatos e instruções de distribuição antes da mudança de versão. Os testes de macOS e Windows cobrem os parsers e programas nativos pelo backend C. O ELF direto é específico de Linux x86-64.
4. Para as próximas etapas, tratar os 18 programas fora do alvo direto, construir modelos de E/S e concorrência, continuar a migração da tipagem e do runtime e medir matrizes e canais em hardware físico. A independência completa de Rust e C segue como meta de longo prazo.
