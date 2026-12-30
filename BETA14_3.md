# BeFaster 0.1.4-beta3 — plano de validação

A versão de referência é a [beta2](BETA14_2.md), commit `18015b6`. Estão disponíveis os primeiros testes de contrato do parser e a medição de referência. As cinco etapas abaixo definem trabalho e critérios de aceitação para a próxima prévia. A ordem evita usar um cache ou uma seleção de testes ainda em desenvolvimento para validar a própria migração.

## 1. Equivalência do parser de corpos

A [implementação atual](src/parser.rs) já consulta o núcleo para cabeçalhos e precedência via pós-fixa. Os métodos de bloco, instruções e expressões ainda constroem os corpos em Rust. Durante a migração, conservar esse caminho como referência. Alimentar os dois parsers com a mesma sequência de tokens após a especialização e comparar antes da verificação de tipos.

| Entrada | Comparar | Exemplo de divergência que deve falhar |
|---|---|---|
| Válida | Forma da AST, texto e posição dos tokens, agrupamento e ordem das instruções | Associar `8-3-2` como `8-(3-2)` |
| Push e blocos | Origem das saídas herdadas e substituídas, ramos, escopos e equivalência das duas formas de bloco | Uma saída copiada passa a apontar para a posição do Push |
| Inválida | Fase, aceitação ou rejeição, mensagem, posição e comprimento em bytes | Rejeitar no token seguinte ou contar caracteres em vez de bytes depois de um emoji |
| Limites | Truncamentos, profundidade, extensão de expressões e fim de arquivo | Pânico, espera indefinida ou aceitação de expressão incompleta |

Os [quatro testes iniciais](tests/parser_contract.rs) fixam exemplos da AST e doze erros do parser atual. Executar com `cargo test --locked --test parser_contract`, também com `--features reference-core` e `--release`. A opção de núcleo de referência não fornece um segundo parser de corpos. Os [625 programas históricos](tests/differential.py) comparam versões pelo resultado de check e, em parte dos casos, pela execução. Ainda falta confrontar ASTs e diagnósticos dos dois parsers em todo o corpus. Mudanças intencionais de gramática exigem casos de migração explícitos.

## 2. Differential MIR Validation

O [MIR da beta2](src/mir.rs) projeta fluxo de controle e efeitos de ownership da HIR. Um desvio guarda destinos, mas não o valor da condição. Valores numéricos permanecem na HIR, que alimenta o [backend C](src/backend.rs). Portanto o comando `bfster mir` ainda não produz um programa que se possa interpretar isoladamente.

**Primeiro passo.** Acrescentar ao MIR valores tipados, constantes, operações com semântica de erro, temporários, blocos, argumentos, condições, resultados e localização de origem. Validar que os destinos existem e que cada leitura tem definição e tipo compatível em todos os caminhos. Preservar a projeção usada pela análise de empréstimos.

### Três componentes, dois caminhos de execução

1. **Interpretador de referência.** Executar o MIR anterior às otimizações com estado próprio e limite de passos. Implementar regras numéricas e de controle sem recorrer ao emissor C, ao otimizador ou à avaliação de expressões da HIR. Começar com i32, bool, chamadas, desvios, laços, saída e retorno. Depois acrescentar i64, movimentos e destruições.
2. **Execução nativa.** Gerar e executar o código C do mesmo programa em debug e release. Usar os mesmos argumentos, entrada e arquivos iniciais. Isolar cada execução em diretório próprio. Até o backend consumir MIR, este ensaio compara a tradução HIR → MIR com a tradução HIR → C.
3. **Comparador externo.** Registrar os dois caminhos e comparar os observáveis. Quando existir resposta calculada à mão ou por modelo independente, exigi-la de ambos. O comparador não fornece uma terceira implementação da semântica. Um erro compartilhado no lexer, parser ou verificador de tipos pode sobreviver à comparação.

| Observável | Critério |
|---|---|
| Programa concluído | Mesmos bytes em stdout, incluindo quebras de linha, mesmo código de saída e mesmos efeitos externos declarados |
| Falha fatal | Mesma categoria, origem e saída já comprometida. Diferenciar falha prevista, sinal, travamento e erro do próprio compilador |
| Result recuperável | Exercitar os dois ramos e a continuação após erro. Conferir se houve escrita parcial quando a operação permite |
| Ownership | Para cenários instrumentados, verificar transferência, destruição única e ausência de donos vivos ao fim normal. Ignorar endereços físicos |
| Limite excedido ou operação sem suporte | Registrar separadamente. Nunca contabilizar como equivalência |

### Casos mínimos de controle

| Caso | Resposta independente |
|---|---|
| `@::out(8-3-2*2)` | Uma linha com 1 |
| Desvio com condição falsa e divisão por zero apenas no ramo ignorado | Nenhum erro de divisão |
| Somar os números pares de 0 até 5 inclusive | 6 |
| Somar 1 a um parâmetro i32 que recebeu 2.147.483.647 em execução | Overflow com saída 101 |
| Mover uma String e retornar cedo | Uma destruição do buffer no caminho normal |
| Usar a variável de origem depois do movimento | Rejeição estática antes de interpretar ou executar |

O [programa de controle](tests/mir_controls.py) já verifica os cinco casos executáveis no backend nativo com estatísticas em debug e release, e o sexto em check. Rode `python3 tests/mir_controls.py` depois de compilar a CLI. O retorno antecipado acontece em uma função sem resultado, pois main exige i32 ao retornar explicitamente. Este roteiro ainda não compara uma execução interpretada.

Guardar a semente, fonte minimizada, entradas, MIR, C, versões, opções e diferenças de saída. Ao introduzir uma transformação, executar também o MIR transformado com o mesmo interpretador. Se apenas essa execução mudar, investigar a transformação primeiro. Se os dois MIR concordarem e o nativo divergir, investigar emissão, runtime e a própria implementação do interpretador. Testar o comparador injetando uma saída incorreta, invertendo um desvio e removendo uma destruição.

**Critério de saída.** Publicar o número de casos gerados, aceitos, rejeitados, executados por ambos, fora do subconjunto, inconclusivos e divergentes. Exigir zero divergências inexplicadas no subconjunto declarado e detectar as mutações de controle. Os testes continuam sem equivaler a uma prova formal.

## 3. Cache incremental por função e assinatura

Partir do [cache atual](src/incremental.rs). Registrar identidade do módulo e símbolo, assinatura, corpo, definições efetivamente usadas, configurações, versão do formato e ferramentas. Distinguir o uso de uma assinatura do uso de um corpo para especialização, avaliação constante ou expansão inline.

- Editar um corpo mantendo a assinatura deve invalidar a função, seus consumidores de implementação e os produtos derivados. Reutilizar uma assinatura jamais pode preservar um executável desatualizado.
- Alterar assinatura, layout, constante exportada ou remover um símbolo deve alcançar dependentes transitivos. Incluir a cadeia A → B → C com edição em C.
- Revalidar navegação e diagnósticos do LSP depois das mesmas edições. Com entrada opaca, incompleta ou corrompida, reconstruir conservadoramente.

Para cada edição, comparar a saída incremental com uma construção limpa em outra pasta. Verificar também rejeições e posições. Registrar separadamente custo de análise, emissão, compilação C e link, além do tempo total.

## 4. Seleção de testes

Usar o grafo anterior para calcular quais testes dependem das unidades modificadas. Incluir mudanças nos próprios testes, recursos, configuração e runtime. Sem histórico válido ou com efeito externo desconhecido, executar todos. Manter `bfster test` como execução completa e propor uma opção incremental explícita.

Antes de habilitar a seleção como rotina, executá-la em paralelo com a suíte completa em ambientes isolados. Publicar os testes escolhidos e os motivos. Introduzir falhas diretas e transitivas conhecidas. Qualquer falha encontrada só pela suíte completa bloqueia a adoção. Um teste pulado não conta como aprovado.

## 5. Meta de recompilação abaixo de 100 ms

**Critério proposto para a beta3:** p95 inferior a 100 ms após uma edição alcançável no corpo de uma função, sem mudança de assinatura, com o resultado executado e conferido em todas as amostras. Repetir em três sessões da mesma máquina e publicar cada distribuição. Uma execução sem edição mede apenas o reaproveitamento integral. As demais cargas continuam visíveis para revelar regressões.

### Referência medida na beta2

| Cenário | p50 | p95 | p99 |
|---|---:|---:|---:|
| Diretório de build novo | 120,074 ms | 167,407 ms | 283,592 ms |
| Sem alterações | 4,493 ms | 7,820 ms | 13,512 ms |
| Edição do corpo de f0 | 119,933 ms | 159,794 ms | 210,205 ms |

Apenas 21 das 101 edições ficaram abaixo de 100 ms. Sem mudanças, as 101 passaram abaixo do limite. O p95 da edição precisa cair cerca de 37,4% para cruzar a meta nesta máquina. Uma sessão local estabelece uma referência. Ela não identifica sozinha o custo de cada fase.

O [medidor](benchmarks/beta3/build.py) cria um módulo de 600 funções e um arquivo de entrada que chama apenas f0. São 17.829 bytes iniciais. A edição troca o inteiro somado por f0 e confere o novo valor impresso. Uma pasta nova exclui o cache da BeFaster, mas não esvazia o cache de páginas do sistema. O cronômetro vai da criação do processo de build ao seu término, incluindo link quando necessário. Edição do arquivo e execução de confirmação ficam fora. O teste não mede latência do editor nem um programa com 600 funções alcançáveis.

Linux x86-64, Intel Core i7-7500U, CPU lógica 2, GCC 16.2.1. Três cenários em ordem embaralhada por rodada com semente 143. Cinco rodadas de aquecimento e 101 amostras por cenário. Percentis por posto superior, nas posições 51, 96 e 100. [Amostras em nanossegundos, versão e hash do compilador](benchmarks/beta3/beta2.json).

```sh
cargo build --locked --release --bin bfster
taskset -c 2 python3 benchmarks/beta3/build.py target/release/bfster > target/build-candidate.json
```

Use uma CPU disponível se a 2 estiver indisponível e registre a diferença. Preserve os dados da beta2. Ao comparar com a candidata, repita também a referência na mesma máquina e sob a mesma carga.
