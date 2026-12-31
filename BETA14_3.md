# BeFaster 0.1.4-beta3 em desenvolvimento

Leia também a [segunda rodada de ferramentas e medições](BETA14_3_EVOLUTION.md) e a [revisão de robustez e autocompilação](BETA14_3_ROBUSTNESS.md). Os números e pendências abaixo são o registro histórico da primeira rodada, até `c4bf0ae`.

A [beta2](BETA14_2.md), commit `18015b6`, é a última prévia distribuída. Este relatório descreve o código em desenvolvimento. As medições locais usam Linux x86-64. As ferramentas novas precisam ser compiladas a partir do repositório. Os pacotes e o número de versão ainda pertencem à beta2.

| Etapa | Entregue | Pendente antes de encerrar |
|---|---|---|
| Parser | Blocos, escolha de instruções e declarações locais em BeFaster com `body-parser` | Expressões primárias, argumentos, braços de match, expansão de Push e construção da AST ainda dependem de Rust |
| Differential MIR Validation | MIR executável anterior às otimizações, verificador e interpretador em Rust | Ampliar o subconjunto, comparar transformações, automatizar redução e preservação das falhas |
| Cache | AST por função no LSP, revalidação transitiva, separação de variantes do compilador | Objetos nativos por função e dependências de implementação |
| Testes | Seleção optativa e auditoria contra a suíte completa | Ampliar a cobertura além dos testes sem efeitos externos desconhecidos |
| Latência | Cenário executável com 600 funções e conferência de cada saída | Meta local cumprida em três sessões. Falta replicação independente e medição com mais funções alcançáveis |

## 1. Equivalência do parser de corpos

O caminho padrão continua disponível para controle. Compile a candidata com `cargo build --locked --release --bin bfster --features body-parser`. A função `body_step` no [núcleo](compiler/core.bfster) controla abertura, fechamento, separadores, numeração dos ifs por escopo, escolha das instruções, intervalos, atribuições e continuação de ramos. Cada bloco tem seu próprio estado. A função `binding` reconhece nomes, tipos, `=` e `try` em prefixos de declaração, incluindo `Vec<i32>=`. O [adaptador](src/parser/body.rs) mantém as posições em bytes e devolve o controle ao núcleo após ler cada fragmento.

| Entrada | Comparar | Exemplo de divergência que deve falhar |
|---|---|---|
| Válida | Forma da AST, texto e posição dos tokens, agrupamento e ordem das instruções | Associar `8-3-2` como `8-(3-2)` |
| Push e blocos | Origem das saídas herdadas e substituídas, ramos, escopos e equivalência das duas formas de bloco | Uma saída copiada passa a apontar para a posição do Push |
| Inválida | Fase, aceitação ou rejeição, mensagem, posição e comprimento em bytes | Rejeitar no token seguinte ou contar caracteres em vez de bytes depois de um emoji |
| Limites | Truncamentos, profundidade, extensão de expressões e fim de arquivo | Pânico, espera indefinida ou aceitação de expressão incompleta |

Os [oito testes de contrato](tests/parser_contract.rs) cobrem a AST, truncamentos, escopos de Push e erros de sintaxe. A [comparação entre revisões](tests/parser_diff.py) extrai a beta2 do Git e monta a candidata em outra pasta. A comparação ocorre depois da especialização dos genéricos. Compara tokens, AST com posições, fase de rejeição, mensagens e intervalos em bytes, além da aceitação semântica. Um erro léxico não chega ao parser.

| Grupo | Entradas | Aceitas | Rejeição semântica | Erro léxico | Erro sintático |
|---|---:|---:|---:|---:|---:|
| Histórico | 625 | 476 | 14 | 134 | 1 |
| Testes, núcleo e biblioteca | 44 | 34 | 10 | 0 | 0 |
| Declarações locais | 756 | 32 | 162 | 0 | 562 |
| Mutações e truncamentos | 363 | 8 | 39 | 11 | 305 |
| Blocos, separadores e limites | 455 | 97 | 50 | 8 | 300 |
| Total | 2.243 | 647 | 275 | 153 | 1.168 |

Zero divergências em cada uma das duas execuções locais. Foram 922 ASTs comparadas em cada execução. Algumas entradas se repetem entre grupos. A opção `reference-core` troca a origem do núcleo gerado e usa o mesmo corpus. Os dois comandos precisam do commit histórico disponível e das dependências Cargo já baixadas.

```sh
cargo fetch --locked
cargo test --locked --test parser_contract --features body-parser
python3 tests/parser_diff.py
python3 tests/parser_diff.py --reference-core
```

## 2. Differential MIR Validation

O comando `bfster mir` mantém o [grafo usado pelo ownership](src/mir.rs). O novo `bfster mir-exec` mostra outra projeção da HIR tipada, com registradores, instruções, alvos e linhas de origem. A [tradução](src/mir/executable.rs) acontece antes de `fold`. O [verificador](src/mir/executable/verify.rs) confere tipos, argumentos, destinos, retornos e definições disponíveis na interseção dos caminhos de entrada de cada bloco.

```sh
bf=target/release/bfster
"$bf" mir-exec examples/flow.bfster
"$bf" interpret examples/flow.bfster --stats
"$bf" run examples/flow.bfster --stats --release
python3 tests/mir_controls.py "$bf" --corpus
```

### Três componentes, dois caminhos de execução

1. O [interpretador](src/mir/executable/machine.rs) só recebe uma imagem verificada. Usa quadros próprios e operações inteiras checadas. Suporta i32, i64, bool, texto, String local, clone, move, argumentos inteiros, chamadas recursivas, desvios, curto-circuito, laços, assert, saídas e retorno. Com `--stats` registra passos, alocações, destruições e bytes vivos **lógicos** de String, incluindo o terminador. O processo Rust pode compartilhar o texto internamente. Esses contadores não medem RSS.
2. O [backend nativo](src/backend.rs) continua consumindo HIR. Gera C em debug e release e instrumenta alocações reais com `--stats`. Os dois caminhos compartilham o frontend e podem preservar o mesmo erro anterior à HIR.
3. O [comparador externo](tests/mir_controls.py) isola as execuções em diretórios distintos, passa os mesmos argumentos e configura `CC` com um caminho inexistente ao interpretar. Exige os mesmos bytes de saída, código de término, mensagens com linha e contagens de destruição. Confere respostas independentes nos controles e em 192 somas condicionais do histórico.

A CLI aceita `interpret ARQUIVO [--stats] [-- ARG...]`. Limites de um milhão de instruções, 1.024 quadros e um milhão de registradores acumulados nas chamadas. Uma falha estática retorna 1, operação fora do subconjunto retorna 2 antes de executar, limite retorna 3 e falha do programa retorna 101 com a linha. O retorno normal de main usa os oito bits inferiores. Como um programa também pode retornar esses números, confira o diagnóstico. Tipos compostos, f64, GC, tarefas, E/S de arquivos e Result geral ainda ficam fora. Os critérios seguintes incluem trabalho futuro.

| Observável | Critério |
|---|---|
| Programa concluído | Mesmos bytes em stdout, incluindo quebras de linha, mesmo código de saída e mesmos efeitos externos declarados |
| Falha fatal | Mesma categoria, origem e saída já comprometida. Diferenciar falha prevista, sinal, travamento e erro do próprio compilador |
| Result recuperável | Exercitar os dois ramos e a continuação após erro. Conferir se houve escrita parcial quando a operação permite |
| Ownership | Para cenários instrumentados, verificar transferência, destruição única e ausência de donos vivos ao fim normal. Ignorar endereços físicos |
| Limite excedido ou operação sem suporte | Registrar separadamente. Nunca contabilizar como equivalência |

### Casos mínimos de controle

| Caso | Resposta independente |
|---|---|
| `@::out(8-3-2*2)` | Uma linha com 1 |
| Desvio com condição falsa e divisão por zero apenas no ramo ignorado | Nenhum erro de divisão |
| Somar os números pares de 0 até 5 inclusive | 6 |
| Somar 1 a um parâmetro i32 que recebeu 2.147.483.647 em execução | Overflow com saída 101 |
| Mover uma String e retornar cedo | Uma destruição do buffer no caminho normal |
| Usar a variável de origem depois do movimento | Rejeição estática antes de interpretar ou executar |

### Resultados locais

- Dos 19 controles, 18 chegaram à execução, incluindo armadilhas previstas, e um foi rejeitado por uso após move. As comparações incluem o resto de i64 mínimo por −1, saída antes de falha, `cont` no limite de i32 e destruições em laços aninhados.
- Das 625 entradas históricas, 476 passaram pela análise. **454** executaram nos três modos sem divergências. Houve **149** rejeições estáticas coincidentes, **22** exemplos sem suporte e **zero** limites excedidos. A lista explícita no script impede que uma perda de cobertura seja contada como sucesso.
- [Seis testes internos](src/mir/executable/tests.rs) exercitam instruções incompatíveis, salto inválido, definição em apenas um caminho, alteração de saída, inversão de desvio, destruição removida e limites. O teste com laço infinito revelou uma aresta de saída fictícia no primeiro protótipo. A tradução agora trata condições booleanas literais como o grafo de ownership.

Ainda falta automatizar a redução das falhas, arquivar fonte, entradas, imagem, C e versões em caso de divergência e comparar MIR anterior e posterior às futuras transformações.

**Critério de saída.** Publicar o número de casos gerados, aceitos, rejeitados, executados por ambos, fora do subconjunto, inconclusivos e divergentes. Exigir zero divergências inexplicadas no subconjunto declarado e detectar as mutações de controle. Os testes continuam sem equivaler a uma prova formal.

## 3. Cache incremental por função e assinatura

O [cache sintático](src/parser/cache.rs) pertence a cada documento aberto. A chave usa o módulo e a posição inicial. O reaproveitamento exige igualdade de todos os tokens especializados da assinatura e do corpo, incluindo as posições. Se um deslocamento muda, o parser reconstrói a função. O LSP guarda a árvore antes da qualificação e renumeração. Resolução de módulos, tipos e ownership são refeitos. O custo inclui guardar tokens e clonar a árvore. Ainda não há ganho de latência demonstrado.

O cliente VS Code observa arquivos `.bfster` e `bfster.lock` no workspace. O servidor responde a `workspace/didChangeWatchedFiles`, inclusive para dependências transitivas. Módulos importados são lidos do disco. Edições ainda sem salvar em outro buffer e caminhos fora do workspace exigem nova análise do consumidor. Em `python3 tests/lsp_watch.py` uma mudança de assinatura em C invalida B e produz diagnóstico em A. Ao corrigir C, o diagnóstico desaparece. A definição em B acompanha a mudança de linha. O [teste da extensão](editors/vscode/test.js) também passou em um perfil temporário do VS Code no Linux, com o consumidor aberto enquanto C mudava no disco.

O [cache nativo](src/incremental.rs) continua reutilizando o produto inteiro. As chaves distinguem `body-parser` e `reference-core`. Em Linux, `python3 tests/parser_cache.py CAMINHO_BETA2 CAMINHO_CANDIDATA` alterna dois binários e edita a cadeia A → B → C. As oito construções incrementais coincidiram com construções limpas. O teste verifica a troca de binário em conjunto com a identidade da ferramenta.

### Próxima etapa do cache nativo

Registrar identidade do módulo e símbolo, assinatura, corpo, definições efetivamente usadas, configurações, versão do formato e ferramentas. Distinguir o uso de uma assinatura do uso de um corpo para especialização, avaliação constante ou expansão inline.

- Editar um corpo mantendo a assinatura deve invalidar a função, seus consumidores de implementação e os produtos derivados. Reutilizar uma assinatura jamais pode preservar um executável desatualizado.
- Alterar assinatura, layout, constante exportada ou remover um símbolo deve alcançar dependentes transitivos. Incluir a cadeia A → B → C com edição em C.
- Revalidar navegação e diagnósticos do LSP depois das mesmas edições. Com entrada opaca, incompleta ou corrompida, reconstruir conservadoramente.

Para cada edição, comparar a saída incremental com uma construção limpa em outra pasta. Verificar também rejeições e posições. Registrar separadamente custo de análise, emissão, compilação C e link, além do tempo total.

## 4. Seleção de testes

`bfster test` executa tudo. No Linux, `bfster test PASTA --audit-selection` executa tudo e indica o que seria pulado. `bfster test PASTA --affected` executa os afetados. Use a mesma configuração, incluindo `--release` e `--no-gc`, nas rodadas que deseja comparar.

A [seleção](src/selection.rs) considera o conteúdo do teste, caminhos e conteúdo transitivo, versão e identidade das ferramentas, ambiente de compilação e opções. Usa o grafo de módulos. Uma edição em função não chamada pode selecionar mais testes do que o necessário. A primeira rodada, histórico ausente ou corrompido, mudança no conjunto de testes ou efeito desconhecido exigem a suíte completa. Hoje todos os testes da pasta precisam pertencer ao subconjunto determinístico do MIR. Em pastas mistas, inclusive a suíte geral do repositório, o ganho pode ser zero.

O arquivo local `.bfster/selection-v1` é recriado atomicamente depois de uma rodada bem-sucedida e nova conferência das entradas. A soma de verificação detecta corrupção acidental. Use somente históricos locais confiáveis. Uma interrupção, falha ou divergência não produz histórico aprovado. Teste pulado é informado à parte.

Os [testes de seleção](tests/selection.rs) usam três diretórios isolados. Um defeito no teste direto e outro no fim da cadeia A → B → C produziram as mesmas falhas nas três modalidades. Para cada defeito, o modo afetado executou um teste e pulou o outro. Também houve verificações de histórico truncado, perfil alterado, arquivo novo e recurso sem suporte. Falta validar em projetos maiores com recursos externos declarados.

## 5. Meta de recompilação abaixo de 100 ms

O critério local é p95 inferior a 100 ms após uma edição alcançável no corpo de uma função, sem mudança de assinatura, com o resultado executado e conferido em todas as amostras. Repetir em três sessões da mesma máquina e publicar cada distribuição. Uma execução sem edição mede apenas o reaproveitamento integral. As demais cargas continuam visíveis para revelar regressões.

### Referência medida na beta2

| Cenário | p50 | p95 | p99 |
|---|---:|---:|---:|
| Diretório de build novo | 120,074 ms | 167,407 ms | 283,592 ms |
| Sem alterações | 4,493 ms | 7,820 ms | 13,512 ms |
| Edição do corpo de f0 | 119,933 ms | 159,794 ms | 210,205 ms |

Apenas 21 das 101 edições ficaram abaixo de 100 ms. Sem mudanças, as 101 passaram abaixo do limite. O p95 da edição precisa cair cerca de 37,4% para cruzar a meta nesta máquina. Uma sessão local estabelece uma referência. Ela não identifica sozinha o custo de cada fase.

O [medidor](benchmarks/beta3/build.py) cria um módulo de 600 funções e um arquivo de entrada que chama apenas f0. São 17.829 bytes iniciais. A edição troca o inteiro somado por f0 e confere o novo valor impresso. Uma pasta nova exclui o cache da BeFaster, mas não esvazia o cache de páginas do sistema. O cronômetro vai da criação do processo de build ao seu término, incluindo link quando necessário. Edição do arquivo e execução de confirmação ficam fora. O teste não mede latência do editor nem um programa com 600 funções alcançáveis.

Linux x86-64, Intel Core i7-7500U, CPU lógica 2, GCC 16.2.1. Três cenários em ordem embaralhada por rodada com semente 143. Cinco rodadas de aquecimento e 101 amostras por cenário. Percentis por posto superior, nas posições 51, 96 e 100. [Amostras em nanossegundos, versão e hash do compilador](benchmarks/beta3/beta2.json).

```sh
cargo build --locked --release --bin bfster
taskset -c 2 python3 benchmarks/beta3/build.py target/release/bfster > target/build-candidate.json
```

Use uma CPU disponível se a 2 estiver indisponível e registre a diferença. Preserve os dados da beta2. Ao comparar com a candidata, repita também a referência na mesma máquina e sob a mesma carga.

### Repetição com a candidata

O binário de `50a0408` foi compilado com `--features body-parser`. O nome de versão impresso ainda é o da beta2. O hash identifica cada binário. Mantivemos a mesma máquina, CPU lógica, compilador C, semente, entradas e protocolo da referência. As quatro sessões foram processos separados, em sequência, na ordem da tabela. Cada célula de tempo está em milissegundos. As colunas de edição são o critério principal.

| Sessão e dados brutos | Novo p95 | Sem edição p95 | Edição p50 | Edição p95 | Edição p99 | Edições < 100 ms |
|---|---:|---:|---:|---:|---:|---:|
| [Candidata 1](benchmarks/beta3/candidate-1.json) | 70,838 | 3,297 | 56,002 | 67,107 | 76,595 | 101/101 |
| [Beta2 repetida](benchmarks/beta3/beta2-repeat.json) | 72,992 | 3,941 | 56,551 | 66,981 | 70,244 | 101/101 |
| [Candidata 2](benchmarks/beta3/candidate-2.json) | 67,477 | 3,398 | 55,495 | 74,159 | 79,515 | 100/101 |
| [Candidata 3](benchmarks/beta3/candidate-3.json) | 64,507 | 3,362 | 53,371 | 69,865 | 94,924 | 100/101 |

**A meta local de p95 foi cumprida nas três sessões.** Das 303 edições da candidata, 301 terminaram abaixo de 100 ms. Os dois maiores tempos foram 127,545 e 126,882 ms. Todas as saídas foram verificadas.

O mesmo executável da beta2 que registrara 159,794 ms na sessão original marcou 66,981 ms na repetição. A diferença entre sessões da própria referência impede atribuir a queda ao novo parser ou estabelecer uma aceleração. O benchmark abre um processo a cada compilação e não usa o cache do servidor de linguagem. Também não mede desempenho relativo a C++ ou Rust. É necessário repetir sob carga controlada, instrumentar as fases e variar a quantidade de funções efetivamente chamadas.
