# Revisão posterior à consolidação da beta3

O ponto de corte é [9c05b6d](https://github.com/Ugovvv/BeFaster/commit/9c05b6dd33a03e2748125284132e29cc0b986d38). Os dois arquivos de distribuição local foram gerados dessa implementação. A conferência dos pacotes, a instalação limpa, a troca de versão, o teste HTTPS local, o Linux e o Windows GNU via Wine passaram. O manifesto usa assinatura local de teste. A [CI](https://github.com/Ugovvv/BeFaster/actions/runs/53045549081) registra a validação separada do código nos ambientes nativos.

## Desempenho sob concorrência

A [repetição](benchmarks/beta3/revision/pressure.json) usou o executável Linux empacotado e o mesmo projeto de 33 funções. Um processo adicional somou inteiros continuamente na CPU 1 durante o teste, com o compilador nas CPUs 0 e 1. Houve 21 medições após quatro rodadas iniciais. Os números são medianas / p95 em ms.

| Caminho | Sem carga induzida | Com concorrência |
|---|---:|---:|
| Objetos | 58,89 / 72,62 | 72,22 / 91,56 |
| Lotes de oito | 71,19 / 73,14 | 83,63 / 101,15 |
| x64 | 10,50 / 12,74 | 12,99 / 19,23 |
| Programa inteiro | 99,63 / 106,94 | 118,48 / 160,64 |

A meta de 100 ms foi atingida por objetos individuais e pelo x64 neste ensaio. Os custos de compilação e linkedição por GCC continuam relevantes. O resultado não define um limite máximo em outra máquina ou sob saturação. A série sem carga induzida foi medida no candidato durante a consolidação. Repita com `python3 benchmarks/beta3/revision/load.py target/dist/releases/0.1.4-beta3/bfster-linux-x86_64`.

## Problemas e decisão de sequência

- **Gerenciador.** A versão padrão de `bfup install` dependia do número do pacote Cargo. Avançar o código para uma versão ainda ausente de `releases.json` deixaria essa instalação sem destino. O gerenciador compilado em desenvolvimento usa a beta3 como referência até que sua versão seja catalogada. Versões solicitadas explicitamente continuam exigindo entrada própria.
- **Verificação de matrizes.** `bfster validate benchmarks/beta13/matrix.bfster --range 4 6 --native` retorna 2 na beta3. O verificador de tipos aceita o programa, mas a máquina de referência não conhece as operações matriciais. A cobertura do corpus histórico não representava esta área.
- **Caudas.** O kernel f64 da beta3 usa blocos AVX2 de oito colunas. Matrizes com duas a sete colunas caem no caminho genérico. A sobra de uma matriz larga percorre novamente toda a redução. Antes de adotar uma especialização, comparar a ordem dos resultados com uma implementação simples e medir também o custo para tamanhos não favorecidos.
- **Fronteiras.** O alvo direto ainda é experimental. A próxima revisão prioriza matrizes na máquina de referência e no runtime C. A sequência permanece beta3.1, beta3.2, beta4 e 0.1.4.
