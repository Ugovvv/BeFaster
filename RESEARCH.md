# Blood, Rattle e decisões para a BeFaster

A [investigação da beta3](RESEARCH_BETA3.md) acompanha os caminhos no código dos dois projetos e as decisões derivadas para cache, seleção de testes, análise de efeitos e validação simbólica.

Revisão de 30/12/2026. Foram lidos os projetos [Blood em cde4117](https://github.com/anomalyco/blood/tree/cde4117bc26bf60822c06dd5e7cdaba1f5acfca4) e [Rattle em 3237c14](https://github.com/anthropics/rattle/tree/3237c1496bb7566637d2bacf51c67d8c984d4e56). Blood se apresenta como pré-alfa [MIT](https://github.com/anomalyco/blood/blob/cde4117bc26bf60822c06dd5e7cdaba1f5acfca4/LICENSE). Rattle é uma prévia de pesquisa [Apache 2.0](https://github.com/anthropics/rattle/blob/3237c1496bb7566637d2bacf51c67d8c984d4e56/LICENSE) que o autor declara sem manutenção. O escopo da [beta2](BETA14_2.md) permanece o runtime. As implementações locais foram escritas para a BeFaster sem incorporar fontes desses projetos.

**Como ler os dados.** Os números externos são publicados pelos autores. Recalculei razões e contei linhas das tabelas, sem executar as toolchains externas. O [experimento local do GC](benchmarks/beta14_gc/README.md) compara versões da própria BeFaster. Misturar tempo de verificação, vazão de uma biblioteca e tamanho de executável produziria uma classificação enganosa.

## Blood

### Por que uma edição pequena pode custar pouco

O [compilador em Blood](https://github.com/anomalyco/blood/blob/cde4117bc26bf60822c06dd5e7cdaba1f5acfca4/compiler/README.md) separa análise sintática, resolução, tipos, geração em tempo de compilação, fluxo de controle, ownership, representações intermediárias, emissão e link. As consultas e a persistência têm implementações distintas. Segundo o [README](https://github.com/anomalyco/blood/blob/cde4117bc26bf60822c06dd5e7cdaba1f5acfca4/README.md), uma alteração de uma linha em uma função do compilador em uma base de 3,6 milhões de linhas levou cerca de 0,2 s para verificar. Faltam amostras, hardware e estado inicial suficientes para reproduzir essa afirmação isoladamente. Dividir o total de linhas por 0,2 s superestimaria o trabalho realizado.

A [decisão de reutilização](https://github.com/anomalyco/blood/blob/cde4117bc26bf60822c06dd5e7cdaba1f5acfca4/compiler/query/cache/verdict.blood) verifica uma versão específica do armazenamento, domínio de cada fase, cobertura da consulta, parâmetros e invalidações. A [sessão residente](https://github.com/anomalyco/blood/blob/cde4117bc26bf60822c06dd5e7cdaba1f5acfca4/compiler/query/cache/resident.blood) limita a 16 os caches retidos por estado e contabiliza acertos e perdas. Uma conclusão para a BeFaster é registrar **por que** uma entrada foi invalidada. Uma alteração de assinatura pode mudar o chamador mesmo que o arquivo do chamador permaneça idêntico.

O [protocolo de testes incrementais](https://github.com/anomalyco/blood/blob/cde4117bc26bf60822c06dd5e7cdaba1f5acfca4/bench/blood-test/README.md) separa tempo sem instrumentação, memória e tempo das fases. Confere quantos testes realmente rodaram. O [manifesto](https://github.com/anomalyco/blood/blob/cde4117bc26bf60822c06dd5e7cdaba1f5acfca4/bench/manifest.json) contém 29 suítes, 15 ativas e 14 planejadas. Dez ativas declaram um total de 30 cargas no campo de contagem. Outras cinco deixam a enumeração para cada suíte. Essas quantidades descrevem cobertura declarada.

### WebAssembly

O [estudo oficial de seis cargas](https://github.com/anomalyco/blood/blob/cde4117bc26bf60822c06dd5e7cdaba1f5acfca4/bench/wasm/README.md) compara Blood 0.0.18 a Rust 1.100.1 com SIMD e sem importações do host. A tabela mostra a redução em relação aos bytes do módulo Rust, calculada por `100 × (1 − Blood/Rust)`.

| Configuração | Módulo bruto | Com gzip |
|---|---:|---:|
| Otimização de velocidade | 10,45% | 26,56% |
| Otimização de tamanho | 23,13% | 25,06% |
| Tamanho e pós-processamento com wasm-opt | 19,92% | 27,11% |

Os autores retiraram os tempos de execução até uma nova medição. A escolha da biblioteca padrão do Rust e a diferença de algoritmo na busca de padrões limitam a comparação. Antes de propor um backend Wasm, vale adaptar as verificações do protocolo para executáveis nativos. Fixar entradas e respostas de referência, variar o número de iterações, verificar crescimento do tempo e publicar os bytes do mesmo binário cronometrado.

### Segurança, serviços e ferramentas

Blood combina [ownership e serviços](https://github.com/anomalyco/blood/blob/cde4117bc26bf60822c06dd5e7cdaba1f5acfca4/README.md), verificação sem parâmetros explícitos de lifetime, geração de código e substituição de serviços nos testes. A [política de segurança](https://github.com/anomalyco/blood/blob/cde4117bc26bf60822c06dd5e7cdaba1f5acfca4/.github/SECURITY.md) documenta programas inseguros ainda aceitos e fronteiras com código nativo. O [guia de testes](https://github.com/anomalyco/blood/blob/cde4117bc26bf60822c06dd5e7cdaba1f5acfca4/docs/guide/testing.md) e os exemplos com sistema de arquivos em memória sugerem um caminho incremental para testar falhas sem precisar substituir o SO inteiro.

Na BeFaster, a primeira etapa já é útil com a linguagem atual. A [injeção de falhas](tests/io_faults.c) substitui apenas as chamadas de E/S dentro do binário de teste, mantendo o mesmo código de produção. As propriedades observadas são fechamento único, saída intacta em erro e liberação dos buffers. Um sistema de efeitos público exigiria ainda definir inferência, propagação entre módulos, permissões e compatibilidade com FFI.

## Rattle e AnTT

### Qual é a garantia

O [guia de Rattle](https://github.com/anthropics/rattle/blob/3237c1496bb7566637d2bacf51c67d8c984d4e56/rattle/docs/GUIDE.md) usa contratos de entrada e saída. O compilador gera obrigações sobre o MIR. AnTT verifica os termos produzidos. O [teorema do backend](https://github.com/anthropics/rattle/blob/3237c1496bb7566637d2bacf51c67d8c984d4e56/rattle/compiler/backend/refinement/README.md) relaciona execuções da máquina e do MIR sob hipóteses de progresso e de ambiente, com restrições sobre código estrangeiro. A fidelidade da tradução do fonte para MIR continua sendo uma hipótese crítica. Também se confia nas especificações. Uma prova pode estabelecer precisamente uma propriedade mais fraca que a desejada.

O [modelo de ameaças](https://github.com/anthropics/rattle/blob/3237c1496bb7566637d2bacf51c67d8c984d4e56/rattle/docs/THREAT_MODEL.md) inclui x86-64-v3, comportamento de Linux 6.18, ferramentas, caches e a interface com AnTT. Faltas de recursos podem abortar um programa verificado. Uma chamada ao sistema bem especificada ainda pode deixar uma escrita incompleta no disco. Código estrangeiro reduz o alcance da garantia. O modo sem provas não a oferece. Há ressalvas documentadas sobre caches desatualizados, edição durante o build, axiomas e erros do frontend.

O [bootstrap](https://github.com/anthropics/rattle/blob/3237c1496bb7566637d2bacf51c67d8c984d4e56/rattle/bootstrap/README.md) começa com Cargo e AnTT, passa por um compilador mínimo e chega a dois estágios O3 comparados byte a byte. A [CLI que executa a compilação](https://github.com/anthropics/rattle/blob/3237c1496bb7566637d2bacf51c67d8c984d4e56/rattle/README.md) ainda integra componentes confiados. A meta de compilação debug dez vezes mais rápida que Rust e de edição até binário abaixo de 100 ms aparece como **objetivo** no [projeto](https://github.com/anthropics/rattle/blob/3237c1496bb7566637d2bacf51c67d8c984d4e56/README.md). O primeiro build com lógica e biblioteca pode ocupar cerca de cinco minutos em 12 núcleos, em um cenário diferente.

[AnTT](https://github.com/anthropics/rattle/blob/3237c1496bb7566637d2bacf51c67d8c984d4e56/antt/README.md) implementa teoria de tipos cúbica cartesiana predicativa, com um núcleo que revalida termos, cache por declaração e controle sobre a expansão das definições. A distinção entre dependência da assinatura e dependência da implementação é relevante para especialização de genéricos. A [suíte do assistente](https://github.com/anthropics/rattle/blob/3237c1496bb7566637d2bacf51c67d8c984d4e56/antt/bench/README.md) relata 0,52 s e 0,22 GB no ForceTree 21, contra 2,0 s e 0,8 GB no 23. No teste stlc_small de 10 mil linhas, AnTT levou 0,66 s e smalltt 0,21 s. A [metodologia](https://github.com/anthropics/rattle/blob/3237c1496bb7566637d2bacf51c67d8c984d4e56/antt/bench/cross/README.md) distingue elaboração de conversão no núcleo. Esses custos não representam a execução de programas Rattle. Lean aparece na modelagem e nas comparações. Não encontrei evidência nas fontes examinadas de que Z3, CVC5, Rocq ou Cranelift sejam requisitos para a BeFaster.

### Resultados que mudam com a carga

A [comparação preliminar de zlib](https://github.com/anthropics/rattle/blob/3237c1496bb7566637d2bacf51c67d8c984d4e56/rattle/examples/zlib/benchmark/README.md) inclui 42 arquivos separados para avaliação, porções menores e outras coleções. Os autores relatam três ou quatro repetições nos servidores compartilhados e variação próxima de 5%. A tabela abaixo resume a variante com assembly sobre libdeflate 1.26. Fator acima de 1 indica maior vazão em Rattle.

| Cenário | Compressão nível 6 | Descompressão |
|---|---:|---:|
| AMD, arquivos reservados, processo aquecido | 2,10× | 1,56× |
| Intel, arquivos reservados, processo aquecido | 1,73× | 1,45× |
| AMD, blocos de 4 KiB, processo novo | 0,21× | 0,36× |

Na descompressão, a variante com assembly supera 1 em 7 de 8 linhas aquecidas e 2 de 5 linhas de processo novo. São cenários correlacionados, com conjuntos diferentes entre as duas condições. Há diferenças de alocação, PGO e inicialização. O estudo não mede memória. O custo estimado pelos autores é de aproximadamente 35 horas de um núcleo para as medições completas.

O [renderizador](https://github.com/anthropics/rattle/blob/3237c1496bb7566637d2bacf51c67d8c984d4e56/rattle/examples/ray_tracer/README.md) compara a implementação rápida com uma referência em C++ que usa Embree 4.4. Em cenas grandes, o tempo relativo foi de 0,9 a 1,0. Em pequenas, de 1,2 a 1,6. Construir a hierarquia de volumes isoladamente levou de 4 a 5 vezes o tempo da referência nas grandes. Os autores relatam variação de cerca de 10% e uma versão anterior do compilador. O código do comparativo não acompanha o exemplo. Isso reforça a necessidade de separar preparação, núcleo e aplicação completa.

## O que implementar do zero

| Etapa proposta | Mudança interna | Teste que deve decidir a adoção |
|---|---|---|
| beta3 | Identificar funções por módulo e símbolo. Guardar versão da gramática, assinatura, corpo, dependências efetivamente lidas e opções. | Comparar com build limpo após edições só de comentários, corpo privado, assinatura exportada, constante, tipo e remoção de símbolo. Conferir diagnósticos, resultados e decisões de invalidação. |
| beta3 | Selecionar testes pelo grafo de chamadas e arquivos declarados. Rodar a suíte inteira quando houver dependência opaca. | Executar em paralelo lógico com a seleção completa e bloquear a adoção se uma falha for omitida. Separar tempo de selecionar, compilar, linkar e rodar. |
| beta3 | Criar um interpretador mínimo de MIR para aritmética verificada, desvios, movimentos e destruições. | Gerar casos pequenos com sementes fixas e reduzir divergências entre interpretador, C sem otimização e C otimizado. Testar também fonte contra MIR. |
| beta3.1 | Comparar operações vetoriais com implementação escalar legível e tolerância definida por operação. | Dimensões irregulares, caudas, erro numérico, bytes copiados e tempo de preparação. Separar resultados por ISA. |
| beta3.2 | Modelar a fila de tarefas, estados de cancelamento e propriedade de cada slot. | Enumerar históricos pequenos, comparar com a fila nativa e testar serviço prolongado com pressão, p99 e retenção de memória. |
| beta4 | Revalidar artefatos por um caminho independente, fixar versões de ferramentas e política de descarte de cache. | Repetir em dois sistemas limpos, alterar uma dependência e confirmar invalidação. Verificar instalação, atualização e reversão de versões. |
| Depois | Formalizar um subconjunto do MIR começando por inteiros, saídas de erro e destruição única. | Especificar estado, transições, abortos e hipótese de memória. Buscar contraexemplos antes de escolher um assistente de provas. |

O caminho atual de [compilação incremental](src/incremental.rs) já verifica entradas e o executável local. A proposta é tornar a unidade menor. A [autocompilação parcial](BETA14.md) e os testes diferenciais continuam úteis, mas não constituem prova de equivalência.

## Como atualizar os cálculos

Na raiz do repositório, com Python 3 e acesso à rede, execute

```sh
python3 benchmarks/research/audit.py > target/research.json
diff -u benchmarks/research/summary.json target/research.json
```

O [script](benchmarks/research/audit.py) lê três documentos de dados nas revisões fixadas e recalcula o [resumo](benchmarks/research/summary.json). Também aceita uma pasta com as árvores `blood/` e `rattle/` para leitura offline. Registre novas revisões junto com o resumo, confira os cabeçalhos e os denominadores antes de comparar épocas. A reprodução dos experimentos externos exige as ferramentas e máquinas descritas em cada projeto.
