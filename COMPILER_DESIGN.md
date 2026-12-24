# Pipeline e invariantes

1. O lexer preserva deslocamentos em bytes da entrada. O parser produz uma AST por função. A expansão Push precede a resolução de nomes.
2. Uma primeira passagem indexa assinaturas para aceitar chamadas futuras e recursão. A segunda converte blocos em HIR. Cada declaração tem como ID a posição do nome. As funções e variáveis usam prefixos distintos na emissão C. Identificadores do usuário não são interpolados em C.
3. O verificador separa expressões com valor de chamadas vazias. A MIR calcula a disponibilidade de cada proprietário e se o fim da função é alcançável. A emissão de C continua estruturada pela HIR. Consulte [decisão 003](DECISIONS/003-flow.md).
4. Cada chamada ou operação verificada recebe um temporário antes de emitir a próxima expressão. `&&` e `||` usam blocos para preservar efeitos e falhas condicionais. Textos são emitidos em octal por byte. O limite exclusivo do `for` fica congelado antes do laço.
5. A CLI escreve C em stdin do backend sem shell. O executável é criado em diretório temporário no volume de destino. Só um build bem-sucedido substitui o arquivo final. `run` executa o temporário. Falha de compilação retorna 1 e falha controlada no runtime retorna 101.

A CLI informa linha e coluna, o LSP usa posições UTF-16. O servidor recebe documentos inteiros e emite o primeiro diagnóstico por versão. Hover, definição, referências e renomeação dependem de análise bem-sucedida. A conclusão sugere palavras e funções. O formatador confere equivalência dos tokens antes de gravar.

Limitações atuais incluem custo de reanálise do documento completo, ausência de compilação parcial por função, depuração do C gerado em vez de mapas DWARF completos e MIR parcial, restrita à análise de fluxo e memória. O backend, o linker, a libc e o ambiente ficam na base de confiança.

A análise inversa de empréstimos se combina com o fluxo de disponibilidade. A análise de efeitos segue chamadas transitivas, inclusive recursivas, a partir dos predicados de `parallel_count`. A implementação distribui blocos de 2.048 elementos entre os trabalhadores e soma resultados privados após as junções. A CLI inclui `-pthread` ao usar esse recurso. [Modelo detalhado](MEMORY_MODEL.md).

`build --incremental` exige o caminho padrão de saída. Analisa a entrada normalmente e compara o C gerado, perfil, versão do frontend, flags, saída de `CC --version`, diretório atual, variáveis de busca selecionadas e todo o binário local com a captura anterior. Um acerto evita compilar e ligar. A captura é substituída por renomeação. Não há restauração de binários perdidos ou cache por função. Consulte os [limites de invalidação](SECURITY.md).
