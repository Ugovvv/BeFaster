# BeFaster 0.1.4-beta1

Esta prévia começa a série 0.1.4 pelo frontend e pela segurança de memória. A 0.1.3 continua sendo a versão final anterior. [Roteiro das próximas betas](ROADMAP.md) e [medidas do frontend](benchmarks/beta14/README.md).

## Experimente

```bfster
struct Point { x: i32, y: i32 }

fn shift(x: &mut i32, y: &mut i32):
    *x += 1
    *y += 2

fn main():
    mut p = Point(1, 2)
    shift(&mut p.x, &mut p.y)
    p.x += p.y
    @::out(p.x)
    mut data = [1, 2, 3, 4]
    val left = &mut data[0..2]
    val right = &data[2..4]
    @::scaled_add(left, right, 3)
    @::out(data[0], data[1])
```

Salve em demo.bfster e rode `bfster run demo.bfster --release`. O ponto passa por (2, 4) e termina em (6, 4). As duas primeiras posições do array passam a 10 e 14. Veja também [o exemplo de estruturas aninhadas e Vec](tests/regions.bfster).

### Contrato dos empréstimos

- Um registro local declarado com `mut` admite escrita e empréstimo exclusivo de folhas i32, i64, bool e f64. Atribuições compostas obedecem às regras aritméticas do tipo. `val` só permite leituras e empréstimos compartilhados. Uma String continua aceitando apenas empréstimo compartilhado.
- Cada acesso é relativo a um dono. Os caminhos `p.a.x` e `p.a.y` são distintos. O acesso ao pai `p.a` inclui ambos. A atribuição de registros inteiros e a extração parcial de proprietários continuam proibidas.
- Para fatias do mesmo dono, o compilador aceita dois empréstimos sobrepostos apenas se ambos forem compartilhados. Uma prova de separação usa extremos inteiros conhecidos durante a análise, como literais e nomes const reduzidos. Intervalos são semiabertos. Uma fatia vazia conhecida não cobre elementos, mas continua vinculada ao dono. Uma escrita em índice constante fora de uma fatia ativa é permitida.
- Sem prova de separação, um empréstimo exclusivo conflita com outro acesso ao mesmo dono. Os testes de limites de execução continuam obrigatórios. Se houver dúvida, o compilador pode recusar código válido. A forma `&mut p.x[0..1]` é inválida pois o campo é escalar.
- Mover o dono ou alterar o armazenamento de Vec exige o fim dos empréstimos ativos, inclusive de fatias vazias. O compilador conserva os argumentos emprestados durante a avaliação dos argumentos seguintes e até a chamada. Após o último uso pode-se mover o dono. O verificador considera desvios, retornos e a próxima iteração de um laço.
- Não há retorno de referências, reempréstimo local persistente de vistas, movimentação parcial de campos, ou envio dessas referências a workers.

Este caso deve falhar em `bfster check` porque os dois intervalos contêm o elemento 2.

```bfster
fn main():
    mut v = [1, 2, 3, 4]
    val a = &mut v[0..3]
    val b = &v[2..4]
    a[0] += b[0]
```

## O que passou a executar em BeFaster

1. [declaration](compiler/core.bfster) reconhece parâmetros e resultados de funções e membros de struct e enum. O host classifica os tokens já especializados e converte a tabela de índices em nós da AST com posições no arquivo original.
2. type_order recebe dependências por valor e resolve a ordem de construção por fila. Cada aresta representa um campo ou carga, incluindo repetições. Há erros distintos de ciclo, profundidade acima de 64 níveis e tamanho acima de 65.536 campos expandidos. É um limite estrutural, não um limite em bytes de pilha.
3. overlap decide se duas projeções podem cobrir a mesma memória. As verificações dos argumentos e do MIR compartilham a regra. loan_block percorre em sentido inverso os acessos relevantes de blocos únicos com pelo menos dois empréstimos. Cada dono mantém a lista dos aliases vivos. Múltiplos aliases simultâneos ainda podem exigir muitas comparações. O caminho geral de fluxo de controle permanece em uso nos outros casos e no comando mir.

O seed autocompilável é restrito a fontes confiáveis do dialeto interno. O compilador completo ainda usa Rust para materializar a AST, analisar corpos, resolver nomes e módulos, especializar genéricos, verificar tipos, construir MIR, emitir C e executar a CLI. O runtime ainda usa C. Para considerar concluído o self-hosting integral, é necessário reconstruir a CLI completa por duas gerações sem Rust e verificar diagnósticos e resultados.

## Validação reproduzível

Na raiz do repositório com Cargo e compilador C instalados, execute

```sh
cargo build --locked --release
cargo test --locked
cargo test --locked --features reference-core
bash scripts/selfhost.sh --from-c
python3 scripts/bootstrap.py target/release/bfster --check
target/release/bfster run tests/regions.bfster --release --stats --no-gc
python3 tests/differential.py target/beta14/bfster-013 target/release/bfster --extended
```

A última linha usa uma cópia separada do compilador 0.1.3. A [suíte de regiões](tests/regions.rs) inclui 5.292 combinações em três contextos. O oráculo compara os conjuntos de elementos dos intervalos. Os [512 grafos de tipos](tests/type_graph.rs) são verificados por fechamento transitivo independente. Os [testes de cabeçalho](tests/headers.rs) verificam truncamentos, posições e tipos. A [suíte histórica](VALIDATION13.md) descreve as validações herdadas. O novo teste também faz parte dos scripts de plataforma, rastreamento de memória e dos testes dos ZIPs.
