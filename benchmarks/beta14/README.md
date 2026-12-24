# Checagem de fontes na 0.1.4-beta1

Comparação local em Linux no Intel Core i7-7500U. O teste mede um processo de `bfster check` por amostra, incluindo inicialização, leitura e todo o frontend. Exclui emissão de C, compilação nativa, link e execução da aplicação. São duas rodadas descartadas e 21 medidas com ordem aleatória pareada por fonte e afinidade na CPU 2. O p95 é o vigésimo tempo ordenado. RSS é o maior pico observado em KiB. [Amostras em ms e KiB](results.json).

| Fonte | Mediana 0.1.3 ms | Mediana beta1 ms | Fator | p95 0.1.3 → beta1 ms | RSS 0.1.3 → beta1 |
|---|---:|---:|---:|---:|---:|
| Programa mínimo | 1,154 | 1,120 | 1,03× | 1,42 → 1,29 | 3348 → 3476 |
| 128 empréstimos | 2,204 | 1,882 | 1,17× | 3,36 → 2,74 | 3840 → 3800 |
| 1.024 empréstimos | 21,419 | 6,624 | 3,23× | 23,08 → 7,62 | 6028 → 5972 |
| 4.096 empréstimos | 273,788 | 27,666 | 9,90× | 289,88 → 34,68 | 14188 → 14224 |
| 64 cadeias de 64 tipos | 26,918 | 10,317 | 2,61× | 52,45 → 16,95 | 7068 → 6136 |
| 2.000 funções | 14,032 | 14,378 | 0,98× | 14,64 → 28,52 | 8308 → 7952 |
| Núcleo da beta1 | 5,325 | 5,393 | 0,99× | 5,64 → 5,78 | 4340 → 4384 |

Os empréstimos desta carga são sequenciais e recaem sobre o mesmo escalar. O ganho depende do número de empréstimos ativos ao mesmo tempo. Muitos empréstimos simultâneos do mesmo dono ainda podem custar tempo quadrático. A mediana de 2.000 funções subiu 2,47% e o p95 quase dobrou. O núcleo subiu 1,28%. As amostras não estabelecem a causa dessas variações. Comparar outras máquinas e repetir sob carga controlada antes de generalizar.

Para reproduzir, coloque o compilador da 0.1.3 em target/beta14/bfster-013. Ele pode ser construído em outro worktree no commit 3ec9c45. Na raiz da beta1, use os comandos abaixo. A coleta substitui results.json.

    cargo build --locked --release
    taskset -c 2 python3 benchmarks/beta14/frontend.py

Nenhum fator acima mede superioridade geral frente a outras linguagens. O [estudo de aplicações da 0.1.3](../stable13/README.md) permanece histórico.
