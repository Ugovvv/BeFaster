# BeFaster 0.1.4-beta3 — gramática implementada

Na [quarta rodada da beta3](BETA14_3_NEXT.md) o parser de corpos em BeFaster passa a ser o padrão do código-fonte. Os intervalos de contrato são opções de `bfster smt`. Não há palavras reservadas novas.

**Mudanças da beta3 em desenvolvimento.** `elif` e `else if` avaliam da esquerda para a direita até o primeiro caso verdadeiro. A largura da cadeia, das chamadas e das listas é independente do limite de aninhamento. O parser ainda limita a profundidade a 80 e o custo estrutural por caminho de expressão a 96. Há um [limite de recursão por thread](BETA14_3_ROBUSTNESS.md) de 512 ativações de funções participantes de ciclos.

O arquivo de entrada UTF-8 tem uma única função `main` sem parâmetros. Identificadores usam letras ASCII, dígitos e sublinhado, sem dígito inicial. Palavras da gramática como `fn`, `ret` e `move` são reservadas. Comentários usam `//` ou `/* ... */` sem aninhamento. Texto usa aspas duplas e escapes JSON. NUL é rejeitado.

A gramática abaixo recebe os tokens normalizados pelo lexer. Dois-pontos ao final de um cabeçalho abrem bloco indentado. O recuo fecha o bloco. Chaves explícitas são aceitas. Cada tabulação de recuo conta como quatro espaços. Uma quebra de linha fora de parênteses e colchetes normalmente encerra uma instrução simples. Na mesma linha, use `;` entre instruções. Antes de fechar um bloco o separador é opcional.

```ebnf
programa  = {"use", ("std" | "local" | "lib" | "pkg"), "::", id, ";"}, {tipo}, funcao, {funcao} ;
genericos = "<", id, {",", id}, ">" ;
nomeTipo  = id, ["<", nomeTipo, {",", nomeTipo}, ">"] ;
variante  = id, ["(", nomeTipo, ")"] ;
braco     = id, ["(", id, ")"], bloco, [";"] ;
tipo      = ("enum", id, [genericos], "{", variante, {sep, variante}, [sep], "}"
          | "struct", id, [genericos], "{", campo, {sep, campo}, [sep], "}"), [";"] ;
campo     = id, ":", nomeTipo ;
sep       = "," | ";" ;
funcao    = "fn", id, [genericos], "(", [params], ")", [":", nomeTipo], bloco ;
params    = param, {",", param}, [","] ;
anotacao  = nomeTipo, ["[", "]"] | "&", ["mut"], id, ["[", "]"] | "Vec", "<", id, ">" ;
param     = id, ":", (nomeTipo | "&", ["mut"], id, ["[", "]"]) ;
destino   = id | "*", id | id, "[", expr, "]" ;
array     = "[", [expr, (";", expr | {",", expr}, [","])], "]" ;
bloco     = "{", {simples, [";"] | controle | ";"}, "}" ;
simples   = "val", id, "=", "try", expr
          | ("val" | "mut" | "const"), id, [":", anotacao], "=", (expr | array)
          | destino, ("=" | "+=" | "-=" | "*=" | "/=" | "%="), expr
          | "ret", [expr] | "brk" | "cont" | chamada
          | "assert", "(", expr, ")" | saida ;
controle  = "match", id, "{", braco, {braco}, "}"
          | "if", cond | "while", expr, bloco | "loop", bloco
          | "for", id, "in", expr, (".." | "..="), expr, bloco ;
cond      = expr, bloco, [("elif" | "else", "if"), cond | "else", bloco | push] ;
push      = "<<", ">", ("else", ajustes | "elif", expr, ajustes,
              [push | "else", bloco | "elif", cond] | legado) ;
ajustes   = "{", {saida, [";"]}, "}" ;
saida     = "@", "::", ("out" | "write"), ["[", inteiro, "]"],
            ("(", [expr, {",", expr}, [","]], ")" | "<<", expr, {"<<", expr}) ;
legado    = "<", inteiro, "if", ">", "to", "<", "else", ">",
            "{", {("!=", "toprint", "(", expr, ")" | saida), [";"]}, "}" ;
expr      = unario, {operador, unario} ;
unario    = ("!" | "-" | "&", ["mut"] | "*" | "move"), unario | "(", expr, ")"
          | id, "[", expr, ["..", expr], "]"
          | chamada | id, [("." | "::"), id] | inteiro | decimal | texto | "true" | "false" ;
chamada   = (id, ["::", id] | "@", "::", id), "(", [expr, {",", expr}, [","]], ")" ;
```

Precedência crescente dos operadores binários, associativos à esquerda, por nível

1. `||`
2. `&&`
3. `== !=`
4. `< <= > >=`
5. `+ -`
6. `* / %`

Os unários têm precedência maior. Argumentos e operandos são avaliados da esquerda para a direita. Operadores lógicos usam curto-circuito. `for` avalia os dois limites uma vez, inclui o início e exclui o fim em `a..b`. Em `a..=b` inclui ambos os limites. Se a > b, nenhum dos dois executa. Fatias permanecem exclusivas no fim. `cont` inicia a próxima iteração e `brk` sai do laço interno. `@::out` sempre acrescenta uma quebra de linha. `assert(false)` encerra com código 101 inclusive em release. A implementação limita aninhamento sintático a 80 níveis internos e cada expressão a 96 entradas no analisador de expressões.

## Arrays, fatias e entrada

- `mut xs = [2, 4, 6]` e `val xs: i64[] = [0; n]` criam arrays de tamanho fixado em execução. A lista vazia exige anotação. A repetição avalia o valor uma vez, depois a quantidade, mesmo se a quantidade for zero. Valores de listas são avaliados da esquerda para a direita.
- `xs[i]` lê um escalar. `xs[i] += v` resolve e valida o índice uma vez e lê o valor anterior antes de calcular o lado direito. `@::count(xs)` devolve o comprimento em i32.
- `&xs[a..b]` e `&mut xs[a..b]` passam fatias sem cópia com início inclusivo e fim exclusivo. Valem os limites `0 <= a <= b <= @::count(xs)`. Fatias vazias são válidas. Tamanho negativo, índice ou fatia fora da faixa terminam com erro 101.
- Em `fn bump(x: &mut i32) { *x += 1 }`, `bump(&mut n)` altera o escalar no chamador. Também é possível vincular um empréstimo a `val` até o último uso. Consulte [tipos](TYPE_SYSTEM.md) e [memória](MEMORY_MODEL.md).
- `@::arg(i, padrão)` lê o argumento inteiro de índice i a partir de zero, sem contar o executável. Os dois operandos são i32 e avaliados antes da leitura. A ausência do argumento usa o padrão. Índice negativo, texto inválido ou número fora da faixa encerram com 101. Use `bfster run examples/sieve.bfster -- 100` para passar 100 ao programa.

## Saída e Push

`@::out("Idade", age)` imprime os valores separados por espaço e encerra a linha. `@::out()` imprime uma linha vazia. `@::write("n=", n)` concatena sem espaço nem quebra. `@::out << a << b` é a outra forma de `@::out(a, b)`. Os argumentos são avaliados da esquerda para a direita antes da emissão da chamada. A numeração entre colchetes é exclusiva dos ajustes do Push.

```bfster
fn classify(age: i32):
    if age >= 18:
        @::out("Idade", age)
        @::out("Adulto")
    <<> elif age >= 13:
        @::out[2]("Adolescente")
        @::out("Precisa de autorização")
    <<> else:
        @::out[1]("Idade da criança", age)
        @::out[2]("Criança")
```

Cada alternativa Push parte das saídas do primeiro bloco. `@::out[2]` substitui a segunda instrução de saída inteira. A primeira posição é 1. Uma chamada sem índice acrescenta uma saída ao final. As posições se referem só ao original, incluindo `write`, e cada uma admite uma única substituição por ramo. A expressão substituída não é avaliada. O compilador rejeita índices inválidos e blocos de origem com outras instruções.

`<<> elif` recebe uma condição completa com qualquer comparação booleana válida. É testada quando as anteriores falham. `<<> else` é o caso restante. Para testar condições independentes que possam disparar juntas, escreva dois `if`. Para ramos que não compartilham saídas, `elif` e `else` comuns permitem qualquer bloco. O Push não muda o valor de uma comparação já executada.

Por compatibilidade, `<<><1if> to <else>{!=toprint("Minor")}` continua aceito. O número conta os `if` no bloco atual e deve selecionar o imediatamente anterior. `!=toprint` substitui a última saída. Prefira a forma com `@::out[n]` para não confundir substituição com desigualdade.

`bfster expand examples/classify.bfster` mostra o resultado em BeFaster normalizado, sem comentários. O parser trabalha na árvore de sintaxe. Os nós copiados preservam a origem. Uma substituição recebe a posição nova. Só o ramo escolhido é executado.

## Números e módulos

Inteiros aceitam `0xff`, `0b1010`, `0o777` e separadores entre dígitos como `1_000_000`. Decimais aceitam expoentes como `1.25e-2`. O tipo padrão dos inteiros permanece i32. A verificação de faixa inclui números negativos.

`use std::math` antes da primeira função habilita chamadas qualificadas como `math::isqrt(81)`. O nome qualificado é escrito sem espaços. `use` permanece disponível como nome de função. Consulte as [51 funções incorporadas](std/README.md).

## Empréstimos locais e vetores

```bfster
fn main():
    mut v: Vec<i32> = [2, 4]
    val first: &mut i32[] = &mut v[0..1]
    first[0] += 1
    @::push(&mut v, 8)
    val last = @::pop(&mut v)
    assert(v[0] == 3 && last == 8)
```

Um `val` pode nomear um empréstimo de um proprietário direto. O último uso alcançável encerra o conflito. Antecipar o `push` para antes da escrita em `first` produz erro. Atribuição, cópia de referência nomeada, persistência de novo empréstimo derivado e retorno de vista são recusados. Vistas de regiões disjuntas do mesmo proprietário ainda podem conflitar.

`Vec<T>` é um tipo nativo especializado para `i32`, `i64`, `f64` e `bool`. Declare com anotação e inicializador de array. Uma declaração posterior pode mover o proprietário. Índices e tamanhos são `i32`. Operações de mutação de vetor são instruções completas. `pop` e `remove` também podem inicializar `val` ou `mut`. A avaliação dos argumentos termina antes de alterar o descritor.

| Operação | Semântica |
|---|---|
| `@::count(v)`, `@::capacity(v)` | Tamanho atual e quantidade de elementos que cabem na alocação. |
| `@::reserve(&mut v, n)` | Garante capacidade total mínima n. Preserva comprimento e valores. |
| `@::push(&mut v, x)`, `@::pop(&mut v)` | Acrescenta x ou remove e devolve o último elemento. Remoção de vazio falha. |
| `@::insert(&mut v, i, x)`, `@::remove(&mut v, i)` | Deslocam o sufixo. Inserção aceita i igual ao comprimento. Remoção devolve o valor. |
| `@::resize(&mut v, n, x)` | Ajusta o comprimento. Usa x para preencher elementos novos. |
| `@::truncate(&mut v, n)`, `@::clear(&mut v)` | Reduz para no máximo n ou esvazia. Ambos conservam a capacidade. |
| `@::reverse(&mut v)` | Inverte os elementos no próprio buffer. |

## Nós gerenciados

| Operação | Semântica |
|---|---|
| `val a = @::gc(i)` | Cria uma raiz com carga i32. `val b = a` compartilha o nó. Igualdade compara identidade. |
| `@::value(a)`, `@::set(a, i)` | Lê ou altera a carga. |
| `@::link(a, b)`, `@::edges(a)` | Acrescenta uma ligação dirigida ou devolve a quantidade em i32. Autoligações e repetições são válidas. |
| `val b = @::edge(a, i)`, `@::unlink(a, i)`, `@::clear_links(a)` | Cria outra raiz para o destino, remove uma ligação por índice preservando a ordem ou remove todas. |
| `val a = @::adopt(move s)` | Transfere uma String para um nó novo com carga zero. |
| `@::has_text(a)`, `val s = @::copy_text(a)`, `val t = @::take_text(a)` | Consulta presença, copia ou retira a String. A retirada afeta todos os aliases. Cópia e retirada de texto ausente falham. |
| `@::weak(a)`, `@::alive(w)`, `val a = @::upgrade(w)` | Produz Weak, testa existência ou cria raiz. A promoção falha se a coleta já removeu o nó. |
| `@::collect()`, `@::live()` | Coleta e devolve o número removido ou consulta o número ainda alocado, em i32. |
| `@::collect_trim()` | Coleta e libera grandes buffers vazios de arestas e a tabela fraca sem alvos quando possível. Retorna i32 de nós removidos. |
| `@::weak_bytes()` | Capacidade em bytes da tabela de referências fracas, i64. |
| `@::collections()`, `@::reclaimed()`, `@::gc_bytes()` | Contadores i64 de coletas, total removido e bytes gerenciados atuais. |

Construtores de raízes e extrações de texto exigem inicializador direto de `val`. `Gc` pode ser parâmetro. `Weak` pode ser parâmetro e retorno. Ver [exemplos de memória](MEMORY_MODEL.md).

## Contagem paralela

`@::parallel_count(inicio, fim, threads, predicado)` devolve um i32 com o número de valores aceitos em `[inicio, fim)`. O predicado é o nome de uma função de i32 para bool. O compilador rejeita E/S, leitura de argumentos, operações do GC, alocações e paralelismo aninhado em qualquer função alcançada pelo predicado. A ordem entre avaliações é indefinida. O valor de threads inclui o chamador e deve estar entre 1 e 64. Intervalos vazios devolvem zero. Comprimentos maiores que 2.147.483.647 falham. Falhas de runtime encerram o processo com 101.

## Texto UTF-8 na 0.1.2-beta

Os argumentos textuais das operações abaixo aceitam `str`, `String` ou `&String` e preservam os proprietários. São permitidas com `--no-gc`. O verificador atual exclui essas operações de predicados de `@::parallel_count`.

| Expressão | Tipo e contrato |
|---|---|
| `@::bytes(s)` | i32 com o comprimento em bytes. |
| `@::chars(s)` | i32 com o número de pontos de código em UTF-8 válido. Uma letra com acento combinante pode contar dois. |
| `@::byte(s,i)` | i32 de 0 a 255, posição em bytes a partir de zero. Índice fora do intervalo termina com 101. A validação pode percorrer o texto para obter seu tamanho. |
| `@::contains(s,t)`, `@::starts_with(s,t)`, `@::ends_with(s,t)` | bool para ocorrência, prefixo ou sufixo, com comparação literal e sensível à caixa. O padrão vazio sempre corresponde. |
| `val s = @::concat(a,b)` | Cria uma String com armazenamento próprio em uma alocação. Requer inicializador direto. |

```bfster
fn main():
    val s = @::concat("Ol", "á")
    assert(@::chars(&s) == 3 && @::bytes(s) == 4)
    @::out(s)
```

## Genéricos, padrões, pacotes e concorrência

As [regras da versão final](RELEASE13.md) detalham Bytes, empréstimos de campos, cargas String, erros recuperáveis e prazos dos canais. Elas substituem as limitações correspondentes da beta. O [guia da 0.1.3-beta](BETA13.md) complementa esta gramática com regras de instanciação, correspondência de variantes, Option, Result, propagação com `try`, erros, canais e limites de execução. A especialização ocorre antes da análise de expressões. O identificador seguido de argumentos de tipo explícitos passa a ser um nome especializado. O comando expand mostra uma listagem normalizada e não preserva modelos genéricos para recompilação.

## Tipos nominais e ownership

Declare os tipos após os imports e antes das funções. Campos e variantes têm nomes únicos no respectivo tipo. Dois enums de nomes diferentes são incompatíveis mesmo com variantes iguais. Um enum sem dados é uma etiqueta copiável. Enums com dados usam variantes com no máximo uma carga copiável e exigem `match` para acesso. A igualdade exige o mesmo tipo. Para imprimir uma variante, selecione uma mensagem com `if`.

```bfster
enum State { Ready, Busy }
struct Packet:
    label: String
    state: State
    size: i32

fn main():
    val label = String("arquivo")
    val p: Packet = Packet(move label, State::Ready, 42)
    val q = move p
    if q.state == State::Ready:
        @::out(q.label, q.size)
```

- O construtor posicional requer todos os campos na ordem declarada. Use `val` ou `mut` para registros locais. A projeção tem a forma `nome.campo`. Campos aceitam i32, i64, f64, bool, str, String, enums e outros registros sem ciclos por valor.
- Atribuir o registro local a outra declaração transfere o valor inteiro, com ou sem `move` explícito. O verificador rejeita o uso posterior em qualquer caminho que possa ter feito a transferência.
- Registros sem String podem ser passados e retornados por valor com cópia dos campos. Registros com String são locais, exigem anotação no construtor e cada String entra via `move`. A projeção de String é um empréstimo temporário. Para preservá-la, use `val copia = clone(q.label)`. A limpeza automática libera os campos em ordem inversa. O movimento e a limpeza propagam-se por campos aninhados. A extração parcial de proprietários é proibida. Em uma struct local declarada com `mut`, folhas i32, i64, bool e f64 aceitam atribuição e empréstimos exclusivos. Um campo String aceita apenas empréstimo compartilhado. Veja os [exemplos de caminhos aninhados e fatias disjuntas](BETA14.md).

## Módulos do usuário

`use local::medidas` carrega `medidas.bfster` ao lado do arquivo de entrada. `use lib::medidas` procura no diretório indicado por `BF_LIB_DIR`. O nome é um identificador simples. As funções são públicas e qualificadas, inclusive nas chamadas entre funções do próprio módulo. Módulos externos aceitam funções e resolvem imports transitivos. Use `pkg` para dependências locais fixadas por SHA-256. A resolução local exige um caminho de arquivo na CLI. O servidor de linguagem ainda não resolve `local` no documento em memória.

```bfster
// medidas.bfster
fn dobro(x: i32): i32:
    ret x * 2
```

```bfster
// main.bfster
use local::medidas
fn main():
    @::out(medidas::dobro(21))
```

Compile com `bfster build main.bfster --release --incremental`. O conteúdo gerado para as funções alcançáveis participa da chave de reutilização. A flag exige o destino padrão.

## Arquivos, argumentos e texto

`@::try_read_limit(path,n)`, `@::try_substring(s,inicio,fim)` e `@::try_concat(a,b)` retornam Result<String,i32>. Limite negativo ou excedido resulta em 17. Intervalo inválido de bytes ou corte de ponto de código resulta em 18. Ver [contratos e exemplos](BETA14_2.md).

```bfster
fn main():
    val arquivo = @::argument(0, "entrada.txt")
    val texto = @::read_file(arquivo)
    @::out(@::bytes(texto), @::chars(texto), @::words(texto))
```

Execute com `bfster run main.bfster -- README.md`. O índice de `@::argument(i,padrao)` começa em zero. O retorno é uma String própria com cópia do argumento ou do padrão. O índice negativo falha. `@::read_file(caminho)` lê um arquivo regular e posicionável de até 2.147.483.647 bytes. Exige UTF-8 válido sem NUL. Erro de leitura, alteração observada no tamanho ou codificação inválida encerram com 101.

`@::write_file(caminho,texto)` cria ou trunca o destino. `@::append_file(caminho,texto)` cria ou acrescenta ao fim. Ambas retornam bool e uma falha pode deixar escrita parcial. Exemplo seguro para um arquivo de teste novo, em diretório temporário, é `assert(@::write_file("saida.txt", texto))`. Não há tradução de finais de linha.

`@::substring(s,inicio,fim)` copia o intervalo de bytes [inicio, fim) em uma String. Exige limites válidos entre pontos de código. Todas as três operações que produzem String exigem inicializador direto de `val`. `@::words(s)` aceita também String e &String, devolve i32 e segue a separação ASCII de `std::text`.

## Reduções e vetores

Os novos operadores usam os mesmos limites de intervalo, threads e restrições de efeitos de `@::parallel_count`. Cada trabalhador mantém um acumulador i64 privado. A redução ocorre depois da espera das threads. Não há ordem global de execução.

| Operador | Função recebida | Resultado e intervalo vazio |
|---|---|---|
| `@::parallel_sum(a,b,n,f)` | i32 para i32 | Soma em i64, zero |
| `@::parallel_any(a,b,n,f)` | i32 para bool | Existe um verdadeiro, falso |
| `@::parallel_all(a,b,n,f)` | i32 para bool | Todos verdadeiros, verdadeiro |

`any` e `all` avaliam o intervalo inteiro. `@::scaled_add(&mut destino, &fonte, fator)` soma o produto de cada elemento da fonte pelo fator ao destino. As vistas de i32 devem ter o mesmo comprimento e ser independentes. O produto e a soma precisam caber em i32 mesmo se uma operação compensar o overflow da outra. A verificação acumulada ocorre ao final da chamada, com erro 101 e sem garantia de reversão.
