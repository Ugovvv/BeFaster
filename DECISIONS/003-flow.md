# 003 — Controle de fluxo e memória, 22/12/2026

**Decisão implementada.** Separar a resolução léxica da pergunta sobre quais valores continuam disponíveis. Na 0.1 um movimento para outro bloco era proibido. Isso rejeitava o caso em que uma função transfere o valor e retorna imediatamente em apenas um ramo.

## Algoritmo

A projeção da HIR em MIR registra eventos de propriedade, chamadas e terminadores. Cada aresta carrega o conjunto de IDs de proprietários disponíveis. A entrada começa com os parâmetros de texto e de arrays emprestados. Um bloco ainda não alcançado não contribui para as junções. O primeiro predecessor alcançável inicializa a entrada do destino. Os demais fazem interseção. Uma fila revisita o destino apenas quando a entrada muda. O conjunto finito de IDs só pode diminuir em cada entrada já visitada. Isso garante convergência inclusive nas arestas de retorno dos laços.

- Inicialização inclui o ID. Leitura exige presença. Movimento exige e remove a origem, depois inclui o destino.
- Fim de escopo remove os IDs locais em ordem inversa. Um proprietário já movido não tem recurso para liberar. O backend materializa isso com descritores zerados e limpeza condicional.
- `brk` salta para a saída do laço. `cont` volta à condição do while ou ao incremento do for. Ambos limpam apenas os escopos abandonados. `ret` termina o caminho após limpeza.
- Os dois lados do curto-circuito têm arestas distintas. A análise reconhece condições booleanas literais. A possibilidade de zero iterações de um for permanece conservadora.

`bfster mir examples/flow.bfster` mostra os blocos alcançáveis e a tabela de IDs. No arquivo atual os IDs são deslocamentos UTF-8, sem persistência entre edições. A MIR é uma representação de análise. Operações numéricas e a geração C continuam na HIR.

## Alternativas e limites

Uma única marca por declaração depende da ordem da visita do parser. A interseção por ponto fixo custa memória proporcional ao número de blocos e proprietários, mas representa caminhos alternativos e laços. Referências locais persistentes exigiriam análise de duração e invalidação completa. Por ora o verificador de tipos restringe as referências a chamadas. A análise conservadora proíbe duas fatias simultâneas da mesma origem quando uma é mutável, mesmo que os intervalos sejam disjuntos.

Os dois modelos se encontram nas leituras das origens emprestadas. Um empréstimo sintaticamente válido ainda precisa passar na análise de movimentos. Não há prova formal de correção do backend. Os testes negativos, diferenciais e de destruição em [tests](../tests/) são a evidência disponível.
