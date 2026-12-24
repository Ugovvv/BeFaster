# 005 — Gramática, bibliotecas e saída na 0.1.1

## O que a revisão encontrou

O Push anterior associava desigualdade a uma substituição de texto. Só a última saída podia mudar. O novo ajuste identifica a instrução de saída por posição e conserva a operação original da linguagem. Isso permite substituir várias linhas e acrescentar outras no mesmo ramo. Cada ramo parte da mesma origem, portanto uma linha extra de um ramo intermediário não altera índices nos seguintes. A forma antiga continua válida para arquivos existentes. [Gramática e exemplos](../LANGUAGE_SPEC.md).

O índice começa em um por representar a ordem das instruções no código. Os arrays continuam indexados a partir de zero. O Push mantém o limite de blocos de saída para evitar captura de declarações e cópias implícitas de movimentos. Se os ramos só tiverem uma linha diferente, o `else` convencional costuma ser mais curto.

A palavra `use` é contextual no topo do arquivo. Uma versão intermediária reservava o nome em qualquer posição e quebrou um teste que tinha uma função chamada `use`. O parser passou a reconhecer a importação só antes das definições. Intervalos inclusivos guardam um indicador de continuação para evitar incrementar o máximo do tipo.

## Biblioteca em BeFaster

Escolhemos escrever a primeira biblioteca na própria linguagem. Os módulos são fontes legíveis incorporadas ao compilador. Isso exercita a sintaxe, a análise de empréstimos e a geração nativa com código usado por outros programas. O runtime de memória, threads e saída continua em C. O frontend fica em Rust até que BeFaster tenha strings editáveis, tipos compostos, módulos de usuário e ferramentas adequadas para compilar o próprio compilador. [Catálogo](../std/README.md).

O verificador valida todas as funções. O backend percorre o grafo de chamadas a partir de main, incluindo predicados de `parallel_count`, e deixa de emitir funções inacessíveis. `-pipe` pede ao [GCC](https://gcc.gnu.org/onlinedocs/gcc/Overall-Options.html) o uso de canais entre etapas compatíveis. Seus efeitos não foram medidos isoladamente.

## Saída numérica

A implementação do beta convertia cada inteiro por meio de uma chamada de formatação geral. A 0.1.1 especializa linhas de um único inteiro dentro de laços em release, com tabela de pares decimais, magnitude sem sinal e buffer de 64 KiB. i32 é gravado diretamente no destino. i64 usa uma área temporária de até 21 bytes. O runtime sincroniza antes das demais escritas, ao encerrar e em cada linha quando a saída é um terminal. A saída externa de outros tipos continua na biblioteca C.

Comparamos as APIs usuais, incluindo [BufWriter](https://doc.rust-lang.org/std/io/struct.BufWriter.html), e uma segunda rodada com conversores especializados, incluindo [itoa](https://docs.rs/itoa/latest/itoa/). As implementações de referência, opções e limites estão em [BENCHMARKS.md](../BENCHMARKS.md). O benefício depende da carga de formatação.

## Índice de referências fracas

A busca anterior examinava o heap. A nova tabela auxiliar permite consulta direta com validação de geração. Há um custo de memória proporcional ao maior número de slots usados e um custo de compilação maior no programa que usa o coletor. O perfil guarda os tempos das últimas 8.192 coletas sem alocações durante a medição. A estabilidade do ponteiro continua garantida pela ausência de compactação.

## Integração com o editor

Seguimos a [referência do manifesto do VS Code](https://code.visualstudio.com/api/references/extension-manifest) para o ícone da extensão e as [associações personalizadas do Material Icon Theme](https://github.com/material-extensions/vscode-material-icon-theme#custom-icon-associations) para os arquivos. A associação de usuário aponta para um arquivo fora do diretório versionado do tema. Os PNG originais em Downloads foram preservados.
