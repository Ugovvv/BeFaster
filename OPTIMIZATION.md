# Otimizações na versão 0.1.1

O passe [fold](src/fold.rs) atua na HIR depois da tipagem. `const` sempre exige avaliação estática. Em release o compilador também reduz subexpressões literais inteiras, booleanas, sinais unários e igualdade de textos. Não calcula aritmética binária de ponto flutuante no frontend. `const` não chama funções em tempo de compilação.

Somas, subtrações, multiplicações, divisões, restos e negações usam operações verificadas e validação de faixa. Uma operação inválida permanece na HIR para falhar apenas se o fluxo chegar até ela. Em `false && f()` a chamada pode ser descartada porque a linguagem garante curto-circuito. O verificador já examinou os dois lados. Os testes diferenciais comparam saída, falhas e ordem dos efeitos em debug e release.

## Medição isolada

```sh
bfster build tests/constants.bfster --emit-c | wc -c
bfster build tests/constants.bfster --emit-c --release | wc -c
bfster run tests/constants.bfster
bfster run tests/constants.bfster --release
```

Com o mesmo runtime, a entrada enviada ao backend diminuiu de 6.314 para 6.044 bytes. Os dois programas imprimiram 42 e passaram pela asserção. Esta medida demonstra redução do C gerado. Não quantifica ganho de tempo de execução. `--emit-c` termina antes de invocar o compilador externo.

O backend recebe `-O0 -g` em debug ou `-O3 -DNDEBUG` em release, sempre com `-std=c11 -ffp-contract=off`. A verificação de `assert` da BeFaster independe de NDEBUG. Inlining, análise de laços e seleção de instruções ficam a cargo do backend. Para revisão de regressões consulte [os resultados](BENCHMARKS.md).

## Eliminação de verificações de índice na versão 0.1.1

Para `for i in 0..@::count(xs)`, o índice i é imutável, o limite superior é exclusivo e xs tem comprimento fixo. A prova também vale para uma vista estável. Um proprietário Vec sempre mantém a verificação, pois seu tamanho pode mudar dentro do laço. O backend pode omitir a verificação dinâmica de `xs[i]`. Aceita também início literal não negativo. A prova usa os IDs resolvidos do array e do contador. Outro array, outro contador, `i + 1`, início negativo ou limite arbitrário preservam a verificação. Uma fatia é validada ao ser criada.

[Experimento reproduzível](benchmarks/frontend.py) com 21 medições e dois aquecimentos por variante. Ambos os arquivos C usaram o mesmo GCC e as mesmas flags de release. A coluna de verificações conta locais de chamada no C, independentemente do número de iterações. O experimento compara o conjunto de passes do frontend, incluindo redução de constantes.

| Carga | Verificações antes → depois | Mediana anterior (ms) | Mediana otimizada (ms) |
|---|---:|---:|---:|
| prefix_div | 2 → 1 | 56,457 | 44,805 |
| prefix_square | 2 → 1 | 60,216 | 56,466 |
| sieve | 3 → 2 | 4,838 | 4,794 |
| merge | 12 → 8 | 14,791 | 14,795 |

O ganho foi visível nos dois testes com prefixos. Crivo e ordenação ficaram dentro da dispersão da rodada. [Amostras e flags](benchmarks/frontend/20261223T001316Z.json).

## Mudanças da 0.1.1

A eliminação de funções sem caminho a partir de `main` ocorre depois da verificação de todo o arquivo. Os predicados paralelos entram no grafo. `-pipe` está ativo nos dois perfis. O backend especializa `@::out(i)` com i32 ou i64 em laços release. O índice de referências fracas passou a usar slots com geração. A [decisão 005](DECISIONS/005-release.md) descreve o funcionamento. As medições antigas de passes isolados acima são históricas e os tamanhos de C dependem do runtime da versão.
