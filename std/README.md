# Biblioteca padrão 0.1.3

Os dez módulos são escritos em BeFaster e incorporados a `bfster` durante a compilação do compilador. Não exigem rede, gerenciador de pacotes ou instalação adicional. Coloque cada `use` antes da primeira função. O módulo é analisado junto com a entrada e somente funções alcançáveis a partir de `main` entram no C gerado.

```bfster
use std::array
use std::search
use std::stats

fn main():
    mut xs = [7, 2, 2, 9]
    array::sort(&mut xs)
    @::out("Soma", stats::sum(&xs))
    @::out("Primeiro 2", search::binary(&xs, 2))
```

`bfster std` lista os módulos. `bfster std math` mostra o código com todas as assinaturas de math. [Exemplo completo](../examples/library.bfster) e [testes executáveis](../tests/stdlib.bfster).

### `use std::math`

As [sete funções](math.bfster) recebem e devolvem i32. As verificações de overflow estão ativas em release.

| Chamada | Resultado |
|---|---|
| `math::min(a, b)`, `math::max(a, b)` | Menor ou maior valor. |
| `math::abs(x)`, `math::sign(x)` | Valor absoluto ou sinal em −1, 0 e 1. O absoluto de i32 mínimo causa overflow. |
| `math::clamp(x, lo, hi)` | Limita ao intervalo fechado. Exige lo ≤ hi. |
| `math::pow(x, n)` | Exponenciação por quadrados. Exige n ≥ 0 e devolve 1 para expoente zero. |
| `math::isqrt(x)` | Piso da raiz quadrada inteira. Exige x ≥ 0. |

### `use std::array`

[Operações em vistas de inteiros](array.bfster). Também funcionam em fatias e vetores.

| Chamada | Semântica |
|---|---|
| `array::fill(&mut xs, x)` | Substitui todos os elementos por x. |
| `array::reverse(&mut xs)` | Inverte a ordem. |
| `array::prefix_sum(&mut xs)` | Soma cumulativa inclusiva com verificação de overflow. |
| `array::sorted(&xs)` | Indica se xs está em ordem não decrescente. |
| `array::sort(&mut xs)` | Heapsort crescente in-place em O(n log n), sem estabilidade, O(1) de espaço auxiliar. |

### `use std::search`

[Buscas em vistas de i32](search.bfster) devolvem um índice i32 relativo ao início da vista. `search::find(&xs, key)` procura a primeira ocorrência em tempo linear. `search::binary(&xs, key)` faz o mesmo em tempo logarítmico com dados ordenados. Ambas retornam −1 na ausência. `search::lower_bound(&xs, key)` encontra a primeira posição com valor maior ou igual, ou o comprimento. O chamador garante a ordem crescente nas duas buscas binárias.

### `use std::stats`

[Estatísticas](stats.bfster) percorrem a vista uma vez. `stats::sum(&xs)`, `stats::min(&xs)`, `stats::max(&xs)` e `stats::count(&xs, value)` operam sobre i32 e produzem i32. A soma e a contagem de uma vista vazia são zero. Mínimo e máximo exigem pelo menos um elemento. `stats::mean(&xs)` e `stats::variance(&xs)` recebem vistas não vazias de f64 e devolvem a média e a variância populacional em f64. A variância usa atualização incremental com divisor n.

As operações que violam pré-condições verificadas ou excedem a faixa de inteiros terminam com 101. O compilador desta versão aceita os dez módulos incorporados. Para funções externas ou locais use `use lib::nome` ou `use local::nome`, conforme a [especificação](../LANGUAGE_SPEC.md).

## Módulos da 0.1.2-beta

[Exercício executável das 28 funções](../tests/library12.bfster). Para ler as assinaturas completas, use `bfster std nome`. Nas chamadas abaixo, passe entradas de arrays com `&` e destinos com `&mut`. O chamador fornece os buffers de saída. Isso permite reutilizá-los entre iterações.

### `use std::sequence`

[Sequências i32](sequence.bfster). `equal(a,b)` compara tamanho e elementos. `copy(src,dst)` exige comprimentos iguais. `swap(a,i,j)` troca duas posições válidas. `rotate_left(a,d)` gira em lugar com três inversões, aceita distância negativa para girar à direita e preserva a sequência vazia. `unique(a)` remove repetições consecutivas. `compact(a,x)` remove todas as ocorrências de x. As duas últimas preservam a ordem e retornam o comprimento do prefixo válido. O buffer mantém o tamanho original.

### `use std::matrix`

[Matrizes i32](matrix.bfster) usam armazenamento linear por linha. `index(rows,cols,r,c)` verifica coordenadas e calcula o deslocamento a partir de zero. `identity(out,n)` escreve a identidade quadrada. `trace(a,n)` soma a diagonal principal. `transpose(a,out,rows,cols)` produz uma matriz cols × rows. `multiply(a,b,out,m,k,n)` multiplica m × k por k × n, com varredura contígua das colunas de cada linha de b. Dimensões devem ser não negativas e buffers devem ter os tamanhos exatos.

### `use std::signal`

[Sinais f64](signal.bfster). `dot(a,b)` é o produto escalar de vetores de mesmo tamanho. `energy(a)` soma quadrados. `scale(a,factor)`, `smooth(a,alpha)` e `differences(a)` modificam a entrada. A suavização preserva a primeira amostra e mistura cada amostra com a saída anterior usando peso alpha entre zero e um para o valor novo. A diferença preserva a primeira amostra e subtrai a amostra original anterior das demais. `convolve(a,kernel,out)` inverte o núcleo e calcula só janelas completas. Para N amostras e K coeficientes, exija 1 ≤ K ≤ N e N − K + 1 saídas. Veja [telemetria](../examples/telemetry.bfster).

### `use std::geometry`

[Geometria plana f64](geometry.bfster). `distance2(x,y,u,v)` calcula a distância ao quadrado. `lerp(a,b,t)` interpola linearmente e permite extrapolar. `cross(ax,ay,bx,by)` calcula o determinante. `orientation(ax,ay,bx,by,cx,cy)` devolve o dobro da área com sinal, positivo no sentido anti-horário. `circle_contains(cx,cy,r,x,y)` inclui a borda e exige raio não negativo. As comparações usam f64 sem tolerância especial para arredondamento.

### `use std::text`

[Texto str](text.bfster). `empty(s)` reconhece texto vazio. `ascii(s)` verifica se todo o texto é ASCII. `digits(s)` exige ao menos um dígito e aceita somente 0 a 9. `count_byte(s,code)` conta ocorrências do byte numérico. `lines(s)` conta linhas separadas por LF, sem acrescentar linha após LF final e devolvendo zero para texto vazio. `words(s)` separa por espaço ASCII ou bytes 9 a 13. Veja [operações de texto](../LANGUAGE_SPEC.md) para trabalhar diretamente com String.

### `use std::graph`

[Grafos orientados](graph.bfster) usam índices i32 a partir de zero. Em formato CSR, os vizinhos de u encontram-se em `targets[offsets[u]..offsets[u+1]]`. Os deslocamentos começam em zero, não diminuem e terminam no comprimento de targets. Para n vértices são necessários n+1 deslocamentos.

- `graph::bfs(&offsets, &targets, inicio, &mut dist)` preenche n distâncias em número de arestas, grava −1 nos inalcançáveis e devolve a quantidade de vértices visitados. Valida os destinos percorridos. Tempo O(V + E) e fila temporária O(V).
- `graph::indegrees(&targets, &mut graus)` zera os graus e conta as entradas, incluindo repetições. Use um elemento por vértice.

[Exemplo completo com ciclo e vértice isolado](../tests/graph.bfster). A multiplicação usa `@::matmul` com seleção de AVX2 e rota verificada por linha quando a segurança aritmética não pode ser provada. Consulte [o algoritmo](../BETA13.md).

## Operações da 0.1.3

Use `matrix::multiply_f64(&a, &b, &mut c, m, k, n)` para multiplicar matrizes f64 contíguas em ordem de linhas. Os comprimentos devem ser m×k, k×n e m×n. A saída é sobrescrita. Com k zero, a saída é preenchida com zeros. O [teste de referência](../tests/kernels.bfster) cobre também i32.

Consulte [recuperação de falhas e canais](../RELEASE13.md) para as operações try_read_file, try_write_file, try_append_file, try_clone, try_pool, receive e cancel. Elas são intrínsecos e usam o prefixo `@::`.

A [beta2](../BETA14_2.md) acrescenta os intrínsecos `@::try_read_limit`, `@::try_concat` e `@::try_substring` com Result<String,i32>. Para grafos, use `@::collect_trim()` e `@::weak_bytes()`.
