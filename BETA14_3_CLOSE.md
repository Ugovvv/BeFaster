# BeFaster 0.1.4-beta3 · consolidação

Prévia local de 31/12/2026 para Linux e Windows x86-64. A versão final mais recente continua sendo 0.1.3. A sequência preservada é beta3, beta3.1, beta3.2, beta4 e 0.1.4. Leia também a [revisão de cobertura](BETA14_3_REVIEW.md) e as [instruções de instalação](INSTALL.md).

## O que foi estabilizado

1. **Parser e editor.** O parser de corpos em BeFaster fica ativo por padrão. O anterior continua disponível para controle. O LSP aceita lotes UTF-16 e documentos completos.
2. **Execução.** O MIR cobre os 476 programas aceitos no corpus histórico. Os 149 restantes são rejeitados pela análise. O x64 cobre 458 dos aceitos. Os 18 casos fora dele continuam explícitos. O backend padrão usa C. A CLI e o bootstrap completo ainda dependem de Rust e C.
3. **Cache.** Em Linux, `build --release --units` normaliza identificadores de funções pela ordem de emissão e variáveis pela primeira ocorrência na unidade. Os nomes gerados deixam de depender do endereço em bytes no fonte. Literais, tipos, expressões, linhas de erro e vínculos entre chamadas permanecem significativos. Alterar a ordem de declarações ou deslocar linhas pode recompilar objetos. O compilador continua pré-processando, conferindo a integridade dos objetos e fazendo a linkedição.
4. **Seleção.** A identidade dos testes considera o produto C alcançável com nomes internos normalizados e mantém o próprio teste na chave. A revisão da chave descarta históricos antigos. Dependências são relidas. Produtos desconhecidos, falha anterior ou lock inválido provocam execução integral. O teste em oito pacotes cobre 16 programas em oito estados de projeto. Foram 76 execuções seletivas contra 128 em auditoria e 128 integrais. A seleção e a execução integral encontraram as mesmas 28 falhas deliberadas. Uma função extra sem uso causava oito reexecuções desnecessárias antes da correção.
5. **Latência.** A meta de p95 abaixo de 100 ms vale para o cenário de 33 funções alcançáveis com objetos individuais em cache. Não há garantia para qualquer projeto, hardware ou carga. Há medições acima desse limite em [sessões anteriores](BETA14_3_REVIEW.md).

## Edição de corpo e custo de recompilação

Linux x86-64, Core i7-7500U, GCC, afinidade 0 e 1, máquina compartilhada. 32 auxiliares e `main`. Tempos de processo em ms, mediana / p95 por posto mais próximo. O ensaio alterna a ordem entre referência `f5227b4` e candidato, com três aquecimentos e 21 medições por modo, e confere a saída de cada binário. A execução do programa fica fora do cronômetro. A revisão dos nomes foi medida antes da mudança na seleção de testes.

| Edição de `f7` | Anterior | Beta3 | Acertos anteriores → atuais |
|---|---:|---:|---:|
| [Um espaço adicional a cada edição e novo valor](benchmarks/beta3/close/relocate.json) | 566,90 / 595,68 | 58,08 / 67,46 | 7 → 32 |
| [Alternância de duas larguras já vistas](benchmarks/beta3/close/alternate.json) | 59,07 / 67,54 | 60,11 / 75,01 | 32 → 32 |

No primeiro caso, a razão das medianas foi 9,76×. No segundo, a reutilização já funcionava e o candidato registrou uma pequena regressão. No [protocolo de largura fixa](benchmarks/beta3/close/edit.json), com quatro rodadas iniciais e 21 edições medidas, `--units` registrou 58,89 / 72,62 ms, lotes de oito 71,19 / 73,14 ms, `--x64` 10,50 / 12,74 ms e `--incremental` por programa completo 99,63 / 106,94 ms.

## Reprodução no repositório

```sh
cargo build --locked --release --bin bfster
bf=target/release/bfster
cargo test --locked
python3 tests/selection_project.py "$bf"
python3 tests/mir_controls.py "$bf" --corpus
python3 tests/direct_corpus.py "$bf"
python3 scripts/seed_direct.py "$bf"
taskset -c 0,1 python3 benchmarks/beta3/round4.py "$bf"
# old aponta para o executável de f5227b4 em outro diretório
taskset -c 0,1 python3 benchmarks/beta3/relocate.py "$old" "$bf"
taskset -c 0,1 python3 benchmarks/beta3/relocate.py "$old" "$bf" --alternate
```

## Distribuição local

Os ZIPs incluem bfup, catálogo, compiladores, exemplos, documentação e VSIX quando gerado. O instalador aceita rollback para a beta2 se a versão estiver no pacote. Os hashes e o manifesto de teste permitem conferir os artefatos locais. A assinatura de teste não autentica a identidade do mantenedor. A execução dos binários Windows empacotados via Wine é distinta dos testes nativos do código-fonte no GitHub Actions.

```sh
(cd editors/vscode && npm ci && npm run package)
python3 scripts/distribute.py target/previous/bfster
python3 scripts/verify_bundles.py
python3 scripts/test_bfup.py
bash scripts/linux-smoke.sh
bash scripts/windows-smoke.sh
python3 scripts/provenance.py
```
