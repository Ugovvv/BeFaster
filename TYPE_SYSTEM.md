# Tipos e escopos

| Tipo | Contrato testado |
|---|---|
| Registros | Aninhamento sem ciclos por valor. A propriedade de String se propaga ao registro externo. |
| Enums com dados | Uma carga copiável ou String proprietária por variante. String entra por move e sai de try por transferência. A leitura usa match exaustivo. |
| Option e Result | [Tipos parametrizados](BETA13.md) com presença, sucesso e falha explícitos. |
| Bytes | Vista imutável de str com tamanho em bytes e índices verificados. |
| Canal | Proprietário local criado por @::channel. A fila é de i32. |
| `i32`, `i64` | Inteiros com sinal. Operações verificam overflow nos dois perfis. Divisão trunca em direção a zero. Resto tem o sinal do dividendo quando diferente de zero. |
| `f64` | Decimal com dígitos dos dois lados do ponto ou com expoente decimal explícito. Divisão por zero termina em erro. Outras operações seguem o backend do alvo. Saída com até 17 dígitos significativos. |
| `bool` | `true` e `false`. Obrigatório em condições e operações lógicas. |
| `str` | Texto UTF-8 estático. Igualdade compara conteúdo em bytes. |
| `String`, `&String` | Proprietário local e empréstimo imutável experimental. Ver [modelo de memória](MEMORY_MODEL.md). |
| `T[]` | Array de tamanho fixado na criação com elementos i32, i64, bool ou f64. O primeiro elemento ou a anotação fixa T. |
| `&T`, `&mut T` | Leitura compartilhada ou acesso exclusivo ao escalar T. Desreferencie com `*`. |
| `&T[]`, `&mut T[]` | Vista de um array inteiro ou de um intervalo. O índice se refere ao início da vista. |
| `Vec<T>` | Proprietário redimensionável de escalares. Aceita empréstimo como `&T[]` ou `&mut T[]`. |
| `Gc` | Raiz local ou parâmetro com identidade de nó. O vínculo é imutável, o conteúdo é compartilhado e mutável. Não pode ser retornado. |
| `Weak` | Identificador copiável que admite retorno. Pode expirar após uma coleta. |
| `void` | Apenas retorno. Chamadas sem valor não inicializam variáveis. |

Inteiros sem contexto usam `i32`. A anotação, o parâmetro, o retorno ou o operando esquerdo podem contextualizar um literal como `i64`. Em `a + b`, o operando direito deve ter o tipo do esquerdo. Não há conversões implícitas entre variáveis. Literais fora da faixa são erros no frontend. Overflow de cálculo, divisão ou resto por zero e mínimo inteiro dividido por −1 terminam com código 101. A mesma regra vale para o resto do mínimo por −1.

`val` é imutável. Em escalares, `mut` permite reatribuição no mesmo tipo. Em registros locais, `mut` permite editar folhas escalares e emprestá-las com exclusividade. A substituição do registro inteiro continua proibida. `const` exige literal ou expressão reduzível pelo [avaliador](OPTIMIZATION.md). Toda declaração requer inicialização. Há escopos léxicos por bloco, sombreamento interno e rejeição de redeclaração no mesmo escopo. Funções têm espaço de nomes próprio, parâmetros tipados imutáveis e admitem recursão.

Sem anotação, o retorno é `void` exceto em `main`, onde é `i32` com zero implícito ao final. Retornos não vazios explícitos precisam cobrir todos os caminhos. A MIR distingue saídas alcançáveis, condições booleanas literais e laços sem saída. Não tenta provar condições aritméticas gerais.

Uma declaração `val` de array permite leituras. `mut` permite alterar os elementos, mantendo tamanho e identidade. Arrays podem ser movidos entre declarações. Funções recebem arrays por referência. Arrays, fatias, referências e String com propriedade não podem ser retornados nesta versão. Apenas String tem `clone`. O empréstimo de String continua exclusivamente de leitura.
