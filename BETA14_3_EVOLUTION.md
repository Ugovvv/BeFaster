# Beta 3 em desenvolvimento · segunda rodada

A [primeira rodada](BETA14_3.md) estabeleceu os controles. Esta revisão amplia o compilador a partir de `c4bf0ae`. Não há troca de pacote ou de versão publicada. Compile localmente. Os caminhos abaixo partem da raiz.

```sh
cargo build --locked --release --features body-parser --bin bfster
BF=target/release/bfster
"$BF" check tests/cases/recovery.bfster --json --timings
"$BF" deps tests/cases/recovery.bfster
"$BF" check tests/cases/recovery.bfster --no-files
"$BF" interpret tests/cases/recovery.bfster --stats
"$BF" validate tests/cases/guard.bfster --range -10 10
"$BF" smt tests/cases/guard.bfster >target/guard.smt2
"$BF" build tests/cases/guard.bfster --release --units --timings
"$BF" test tests/cases/guard.bfster --audit-selection
```

Use um diretório próprio de testes válidos para `test`. Os arquivos de controle do compilador podem incluir falhas intencionais.

## Frontend e ferramentas

1. **Perfil por fase**. [Trace](src/profile.rs) gera `bfster.timings.v1` em stderr com `--timings` em check, build e interpret. Leia a última linha JSON, separada das estatísticas do programa. Tempos em ns, contadores de acertos e falhas quando aplicáveis. O relógio interno começa em `process` e exclui a inicialização do CLI. `lex` e `parse` medem a entrada, `modules` inclui análise dos importados. `cc_link` reúne compilação e linkedição no modo normal. O modo por objetos separa pré-processamento, consulta, compilação e linkedição. Sem a opção não se lê o relógio por fase.
2. **Diagnóstico para ferramentas**. `check --json` emite `bfster.check.v1`, com resumo em caso de sucesso e fase, mensagem e posição em caso de erro de análise. Intervalo de bytes UTF-8 semiaberto, linha e coluna Unicode a partir de 1, coluna UTF-16 a partir de 0. Pressupõe fonte legível. Para falha de importação a posição externa ainda pode estar dentro da mensagem vinculada à entrada.
3. **Posições do editor**. [Coleta de posições](src/lib.rs) ordena as consultas e percorre cada módulo uma vez. Antes cada posição relia o prefixo. [Oráculo por prefixos](tests/locations.rs) cobre CRLF, emoji, colunas repetidas e importação transitiva. O [ensaio com dois servidores](benchmarks/beta3/evolution/README.md) mede o ciclo até publicar o diagnóstico.
4. **Autocompilação**. `match_head` em [core.bfster](compiler/core.bfster) decide nomes dos padrões, captura entre parênteses, separação dos braços e falhas de sintaxe. [Adaptador](src/parser/body.rs) consome os eventos e constrói AST e blocos. Continua opcional via `body-parser`. [Comparação](tests/parser_diff.py) contra `18015b6` em duas configurações, inclusive `reference-core`, com 252 combinações de braços adicionais. Em cada execução de 2.495 entradas, 647 aceitas, 327 rejeições semânticas, 153 léxicas e 1.368 sintáticas. Foram comparadas 974 AST, inclusive posições, e diagnósticos dos casos inválidos. Bootstrap a partir da semente C e três estágios equivalentes nas cinco unidades do núcleo. Ainda dependemos de Rust e C.

## Differential MIR Validation

5. **Semântica de dados**. O [MIR executável](src/mir/executable.rs) representa construção, variante, campo, conversão decimal e comprimento. O [verificador](src/mir/executable/verify.rs) confere os tipos e a [máquina](src/mir/executable/machine.rs) recusa projeção inativa. [Exemplo](tests/cases/recovery.bfster) com agregados copiáveis, enum com dados, Option, Result, try, `@::parse_i32` (1 para sintaxe, 2 para estouro), `@::bytes` e `@::chars`. Não cobre agregados donos de String, vetores, f64, GC, arquivos ou tarefas.
6. **Análise simbólica**. `smt` gera uma consulta SMT-LIB QF_BV perguntando se algum argumento i32 válido causa falha. Assume um argumento, demais índices usam o padrão. Caminhos condicionais preservam curto-circuito. Soma, subtração e produto comparam com extensão de sinal em largura dupla. Há verificações de divisor zero, mínimo dividido ou reduzido por −1, negação, índice negativo e assert. Limita-se a main acíclica inteira/booleana, sem chamadas de usuário, com até 2.048 registradores, 8.192 visitas e 128 caminhos pendentes. Não modela o texto de saída. Fora do domínio retorna 2 sem consulta parcial. `sat` pede reprodução do contraexemplo, `unsat` vale apenas para o modelo, `unknown` é inconclusivo.
7. **Validação de transformação**. [validate](src/validate.rs) compara a interpretação do MIR original e do MIR após `fold::optimize`. Observa saída, status, falhas, alocações, liberações e bytes vivos lógicos. Intervalo inclusivo de 1 a 1.024 valores para o primeiro argumento, padrão −16 a 16. Código 0 indica concordância, inclusive falhas iguais, 1 indica divergência ou entrada inválida, 2 indica operação sem suporte e 3 indica resultado inconclusivo. Limite por execução de um milhão de passos e 65.536 bytes de saída. O limite inicial de 100 mil impedia validar o Fibonacci do corpus.
8. **Geração e redução**. [Gerador independente](tests/typed_cases.py) usa semente 1432026 e aritmética Python com limites e divisão truncada. Das 64 árvores tipadas i32/i64, 44 terminaram e 20 causaram falha prevista. As 64 mutações com argumento booleano incompatível foram rejeitadas. Em divergência tenta até 48 reduções mantendo a classificação do erro e preserva fonte, redução, observações, MIR e C em `target/typed-failure-*`. Um controle sintético exercita a redução. Não garante mínimo global.

[20 controles](tests/mir_controls.py) e 625 entradas históricas, com 454 executadas no MIR e nos nativos debug e release, 149 rejeitadas e 22 sem suporte no MIR. Sobre as 454 foram feitas 2.270 comparações adicionais antes/depois do folding em −2 a 2. O compartilhamento do frontend permite erros comuns a todos os motores. [Doze consultas](tests/smt_cross.py) deram 5 unsat e 7 sat tanto no Z3 como no cvc5. Cada testemunha de Z3 foi reproduzida nos três motores com código 101 e saídas comparadas. Solvers opcionais, fora das dependências do compilador.

```sh
python3 tests/typed_cases.py "$BF"
python3 tests/mir_controls.py "$BF" --corpus
python3 -m venv target/solver
target/solver/bin/pip install z3-solver cvc5
target/solver/bin/python tests/smt_cross.py "$BF"
target/solver/bin/z3 target/guard.smt2
python3 scripts/bootstrap.py "$BF" --check
```

## Reutilização e política de execução

9. **Objetos por função**. [Modo experimental Linux](src/units.rs) com `build --release --units`, mutuamente exclusivo com `--incremental` e `--emit-c`. Revalida tipos e ownership, emite protótipos diretos, pré-processa uma vez com `-E -P`, separa unidades por marcas, compila faltas com `-x cpp-output` e sempre religa. Programas que exigem registros ou runtime adicional fora do subconjunto escalar usam o build convencional. A identidade inclui versão, compilador, opções, diretório, cabeçalho e C processado com assinaturas usadas. Alterar posições pode invalidar mais funções. [Testes](tests/units.rs) exercitam cadeia transitiva, corpo, assinatura, remoção, corrupção e fallback com GCC e Clang. O cache `$XDG_CACHE_HOME/bfster-objects-v1` ou `$HOME/.cache/bfster-objects-v1` tem diretório privado, escrita atômica e digest de integridade. Só use cache próprio confiável. Não há autenticação, expiração nem garantia sobre wrappers que mudam silenciosamente.
10. **Dependências e efeitos**. `deps` descreve em JSON assinaturas, relações diretas, callbacks, intrínsecos, alcance e um caminho curto até funções com E/S de arquivo. `check --no-files` recusa sete operações de arquivo alcançáveis, mesmo condicionais. Função desconectada é permitida. Trata-se de política estática limitada, sem isolamento de processo. [Contratos](tests/evolution.rs).
11. **Seleção de testes**. [Seleção](src/selection.rs) reanalisa cada entrada e considera o teste, C alcançável após eventuais otimizações e toolchain. Uma função importada sem uso pode mudar sem repetir a execução. Erro semântico impede reaproveitamento. [Regressão](tests/selection.rs) inclui o identificador `unused` que acionava indevidamente a detecção textual de `use`. Use `test DIR --affected` para seleção e `test DIR --audit-selection` para confronto com execução completa. `test DIR` executa tudo.
12. **Latência reproduzível**. [Dados, custos iniciais e percentis](benchmarks/beta3/evolution/README.md) registram cenários separados de editor residente, build de processo novo, perfil interno e 33 objetos alcançáveis. A decisão de manter o modo de objetos opcional decorre do custo inicial e da perda potencial de otimizações entre unidades.

A [pesquisa](RESEARCH_BETA3.md) separa mecanismos estudados e hipóteses. Os 160 testes Rust desta rodada passaram em cada uma das configurações padrão, `body-parser` e `body-parser,reference-core` no Linux local. Isso contabiliza repetições da mesma suíte, sem extrapolação para outros sistemas.
