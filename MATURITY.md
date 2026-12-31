# Maturidade da BeFaster · 0.1.4-beta3

A [beta3.1 em desenvolvimento](BETA14_31.md) acrescenta uma referência de álgebra linear no MIR. A [beta3](BETA14_3_CLOSE.md) permanece no catálogo. O próximo critério é validar dimensões maiores, custo de empacotamento e ARM64 físico.

Esta é uma versão experimental. **Autocompilação parcial**, sem promessa de estabilidade de ABI ou uso geral em produção. As áreas abaixo agrupam os critérios recebidos. Um recurso só conta como implementado no alcance descrito pela especificação e pelos testes. A lista de recursos de [Peter Chapin](https://www.pchapin.org/VTSU/cis-3030/checklist.html) orienta a separação entre linguagem e ambiente. As [orientações do WG23, itens 49–55](https://www.open-std.org/jtc1/sc22/wg23/docs/ISO-IECJTC1-SC22-WG23_N0727-language-designer-advice-after-meeting-49-20170127.pdf#page=6) motivam os controles de fluxo estruturado, acesso a parâmetros, duração de referências, assinaturas e falhas. Esta revisão não é uma certificação ISO.

## Mudanças verificáveis da 0.1.4-beta2

A [beta2](BETA14_2.md) cobre recuperação de E/S e texto, liberação seletiva de capacidade pelo GC e nova tentativa após falha parcial na criação do pool. O [estudo de retenção](benchmarks/beta14_gc/README.md) mostra também o custo de reduzir buffers a cada coleta. Continuam pendentes controle de RSS, latência máxima, OOM generalizado, escrita atômica e autocompilação integral. As [propostas decorrentes da pesquisa](RESEARCH.md) têm critérios de teste para as próximas etapas.

### Como interpretar a evidência da beta2

- **Memória.** No [teste com 131.072 filhos por lote](benchmarks/beta14_gc/README.md), a redução final liberou os 3.203.160 bytes de capacidade auxiliar retidos. O pico instrumentado permaneceu em 13.689.000 bytes. RSS, fragmentação e páginas efetivamente devolvidas ao sistema ficaram fora da medição.
- **Plataformas.** Houve execução local em Linux x86-64, Windows GNU via Wine e ARM64 emulado. Essas execuções não validam Windows nativo nem hardware ARM64 físico. A [CI da beta2](https://github.com/Ugovvv/BeFaster/actions/runs/52836452264) terminou com sucesso em Linux, macOS e Windows nos cenários de cada job. A validação do instalador em máquina limpa, a arquitetura dos dispositivos físicos e a CI das próximas revisões exigem evidência própria.
- **Testes.** Foram 134 testes em cada configuração local na entrega da beta2. As três configurações exercitam a mesma suíte. ASan, UBSan e TSan podem detectar defeitos nos caminhos exercitados, sem provar ausência de erros ou corridas em todos os caminhos.
- **Equivalência.** Dos 625 programas confrontados com a beta1, 476 foram aceitos e 149 rejeitados por ambas. Houve comparação de saída em 313 execuções. A concordância de aceitação não estabelece equivalência de ASTs, mensagens e posições dos diagnósticos.
- **Comparações externas.** A [pesquisa de Blood e Rattle](RESEARCH.md) reanalisa dados publicados pelos projetos. Não houve disputa direta com a BeFaster sob o mesmo protocolo.

### Evidências da beta3

Consulte a [consolidação](BETA14_3_CLOSE.md) para a invalidação de objetos, a auditoria com oito pacotes e os testes da distribuição.

A [CI de fb81628](https://github.com/Ugovvv/BeFaster/actions/runs/53012044313) passou nos três sistemas. Na [revisão complementar](BETA14_3_REVIEW.md#revisão-complementar-de-3112), o p95 de edição ficou abaixo de 100 ms em três séries com objetos e no alvo direto, com ressalvas sob carga. Os diagnósticos de duas sessões do LSP coincidiram em 106 edições e a seleção foi auditada em um diamante de pacotes.

A [primeira rodada](BETA14_3.md) comparou 2.243 entradas com a beta2. Na [segunda rodada](BETA14_3_EVOLUTION.md), 454 programas históricos foram executados, 149 rejeitados estaticamente e 22 permaneceram fora do MIR. Houve 2.270 verificações finitas de folding. O cache sintático do LSP e o cache de objetos escalares Linux têm granularidade de função. Naquela etapa ficaram pendentes produtos tipados persistentes, efeitos transversais, cobertura do runtime no MIR e auditoria independente do cache. A [latência de edição](benchmarks/beta3/evolution/README.md) cumpriu o alvo local na segunda rodada, com custo elevado no primeiro build de objetos.

A [revisão de robustez](BETA14_3_ROBUSTNESS.md) de `f29d059` passou em 171 testes por configuração local e 3.595 entradas diferenciais em dois caminhos do núcleo. A revisão cobre as oito regressões relatadas, autocompilação parcial e limites explícitos. A substituição atômica aplica-se ao formatador e ao lock de pacotes. Não há garantia geral de escrita atômica no runtime. As medições locais são Linux x86-64. Para o histórico de CI da revisão anterior, veja a [execução 52880516917](https://github.com/Ugovvv/BeFaster/actions/runs/52880516917).

Na [quarta rodada](BETA14_3_NEXT.md), o parser de corpos em BeFaster passou a ser padrão e 467 programas chegaram ao MIR, com nove ainda fora dele. O cache binário de análise é optativo e o grafo de efeitos é refeito após recuperar funções. O modelo de tarefas é serial. A independência de C está demonstrada para geração de programas escalares Linux x86-64 com as e ld. O bootstrap completo, o compilador principal e a cobertura de todos os tipos ainda dependem de trabalho adicional.

Na [quinta rodada](BETA14_3_REVIEW.md), o MIR executou os 476 programas aceitos dos 625 históricos. Cinco cargas usaram tamanho reduzido. A validação diferencial passou a comparar também backends nativos por opção do usuário. O alvo direto continua restrito a Linux x86-64 e a um subconjunto de operações. Reproduzir a saída do tradutor com entradas embutidas cobre parte do bootstrap. A ferramenta completa continua dependendo de Rust e C.

## Mudanças verificáveis da 0.1.4-beta1

- **Autocompilação.** A gramática de declarações, a ordenação de tipos por valor e parte da análise de empréstimos passaram para [BeFaster](compiler/core.bfster). O [guia da prévia](BETA14.md) lista as fronteiras com Rust e C e os comandos de reprodução.
- **Memória.** São aceitos empréstimos de campos irmãos e de fatias com separação demonstrada. A suíte cobre 5.292 combinações de intervalos em três contextos e 512 grafos de tipos. Permanecem em aberto referências retornadas, movimentação parcial e provas sobre índices dinâmicos.
- **Custo de análise.** Em [sete cargas com 21 amostras por versão](benchmarks/beta14/README.md), a maior aceleração observada foi de 9,90× na checagem de 4.096 empréstimos sequenciais. Houve aumento de 2,47% no tempo mediano de 2.000 funções e de 1,28% no núcleo. A análise de muitos aliases vivos ainda pode custar tempo quadrático. O build frio completo permanece uma questão separada.
- **Distribuição.** A [CI da 0.1.3](https://github.com/Ugovvv/BeFaster/actions/runs/51609932030) passou em Linux, Windows e macOS. A beta1 acrescenta o exemplo de regiões aos três sistemas e cobre a reversão do catálogo local. A instalação nativa dos pacotes e a assinatura permanente ainda precisam de validação.

O [roteiro da série](ROADMAP.md) distribui as demais frentes pelas próximas prévias. O histórico abaixo conserva os resultados e as pendências da época.

## Histórico da 0.1.3

As oito metas originais continuam no fim para preservar a base de comparação. As tarefas têm tamanhos diferentes e não tinham pesos ou custos estimados na beta. Os estados abaixo usam verificações de saída. O progresso de 60% em cada frente, a melhoria global de implementação de 2,5× e o ganho de 10× por área continuam sem comprovação.

| Frente | Entrega verificável na 0.1.3 | O que impede encerrar a frente |
|---|---|---|
| 1. Autocompilação | [Núcleo](compiler/core.bfster) monta tokens e valida escapes, resolve movimentos lineares e extrai cabeçalhos. Três gerações do seed, incluindo testes sem Rust. | AST, símbolos, módulos, especialização, tipos completos, construção de MIR, diagnósticos, CLI e emissor em Rust. O runtime usa C. Faltam duas gerações da CLI inteira sem Rust. |
| 2. Memória | Variantes String, empréstimo nomeado por projeção, transferência no retorno e em try. [Exploração de históricos](tests/properties.rs), ASan, UBSan, layout de Array e falhas injetadas. | Separar campos irmãos, suportar referências retornadas, limitar custo de GC, pilha e OOM geral. Auditar toda a ABI. |
| 3. Confiabilidade | [Códigos de E/S, alocação de texto e tarefas](RELEASE13.md), recuperação parcial, regras numéricas, depreciação e publicação no pool. | Contratos de falha em toda a biblioteca, liberação de recursos em encerramento fatal e compatibilidade entre máquinas. |
| 4. Produtividade | LSP entre arquivos, doc com cabeçalhos genéricos, pacote offline com hashes e lockfile relativo, teste em diretório novo. | Lambdas, métodos, interfaces, FFI pública, preservação integral de comentários e prova de builds reproduzíveis byte a byte. |
| 5. Build | Lexer sem expansão de bytes, análise linear de múltiplos donos e cache de dependências. [Medição de 600 funções](benchmarks/stable13/README.md) com RAM e espaço de cache. | Corrigir regressões frias e após edição. Separar link, reusar AST, MIR e objetos por assinatura e verificar alterações na toolchain inteira. |
| 6. Vetorização | Matrizes f64 com blocos 4×8, produtos largos i32, palavras AVX2, ARM emulado e x86 sem AVX. Comparação com OpenBLAS em três formas. | Superar a biblioteca otimizada, medir alocação e empacotamento isolados, testar ARM físico e perfis numéricos mais amplos. |
| 7. Aplicações | Texto de 9,2 MB, BFS esparsa, [pipeline de 16.384 tarefas](benchmarks/stable13/pipeline.bfster), prazos, cancelamento, p95/p99, RSS e TSan. | Serviços de longa duração, E/S assíncrona, energia, pausas sob carga e escalabilidade fora do computador local. |
| 8. Distribuição | ZIPs, VSIX, manifesto assinado com chave de teste, catálogo com rollback, instalação limpa Linux, Windows em Wine e diretório Unicode. | Identidade de publicação permanente, Windows e macOS nativos, ambientes restritos e mais versões de libc. |

O [relatório da validação](VALIDATION13.md) mostra 3,53× mais entradas diferenciais e 2,59× mais saídas confrontadas. O [estudo de desempenho](benchmarks/stable13/README.md) obteve 1,108× frente à melhor mediana por família entre Rust e C++, e 0,904× incluindo o controle em C. Próximas prioridades mensuráveis são dividir a construção de AST em unidades autocompiláveis com equivalência de diagnósticos, retirar a regressão de build frio e investigar o tráfego de memória da BFS.

## Situação e critérios de saída

| Área | O que se pode usar | O que ainda precisa ser demonstrado |
|---|---|---|
| Tipos | Genéricos explícitos, tipos aninhados, variantes com dados, Option e Result, match exaustivo | Inferência genérica, interfaces e restrições, aliases, tuplas, métodos, closures, funções como valores, guardas, cargas proprietárias compostas e compactação de variantes vazias |
| Escopo | Módulos transitivos, detecção de ciclos e nomes ambíguos, pacotes locais por hash | Privacidade, exportação de tipos e genéricos, compilação separada por assinatura, registro remoto, SemVer e dependências simultâneas |
| Memória | Move e destruição recursiva de registros proprietários, empréstimos com último uso, campos escalares mutáveis, fatias disjuntas, GC seletivo e Weak | Referências em estruturas, retornos com lifetimes, movimentação parcial, modo sem alocação, arenas, alocadores e compartilhamento seguro entre threads |
| Controle de fluxo | Laços, Push, match, assert e conversão decimal e propagação com try | Contratos, enum de erros padronizado e documentação das falhas em toda a biblioteca |
| Concorrência | Reduções de intervalo, pool fixo, tarefas de CPU e canais limitados para i32 | Contrapressão configurável, canais tipados com vários produtores, async de E/S, detecção de corridas e prevenção de starvation |
| Compilador | Bootstrap independente das unidades BeFaster do núcleo, MIR em grafo e geração C | Bootstrap integral sem Rust, emissor e runtime portáteis, compilação incremental por função, otimização interprocedural, perfil e depuração por fonte |
| Biblioteca | Dez módulos, arquivos de texto e argumentos | Streams e binários, Unicode completo, coleções associativas, serialização, processos, rede, tempo e integração com bibliotecas especializadas |
| Ferramentas | CLI, bfup, pacotes locais, lockfile, testes, formatador e LSP parcial | Chave permanente de publicação, modelos genéricos no LSP, preservação de genéricos em expand, depurador, formatador de projetos e revisão de APIs |
| Portabilidade | Linux x86-64, Windows GNU cruzado e executado em Wine, CI nativa em Windows e macOS | Testar instalação e atualização nativas, validar ARM64 físico, BSD, WebAssembly e sistemas embarcados |
| Estabilidade | Testes locais em dois backends C e comparação entre versões | Política de mudanças, suíte independente, auditoria de segurança, múltiplas máquinas e manutenção de dependências |

### Riscos que merecem testes permanentes

1. Proibir uso após movimento em laços e junções. Manter testes de retorno antecipado com campos String e rejeitar empréstimos que escapam.
2. Acompanhar a memória dos descritores do lexer e do fluxo por proprietário em funções grandes. Acompanhar o build de 600 auxiliares.
3. Comparar o núcleo gerado com a versão anterior e revisar manualmente a ABI entre C e Rust. Manter os sanitizadores nas unidades geradas e nos exemplos.
4. Validar campos, códigos de variantes e assinaturas entre módulos antes de estabilizar representação externa. Hoje as bibliotecas entram na mesma unidade de compilação.
5. Incluir entradas inválidas, extremos inteiros, arquivos truncados, falta de espaço e falhas de permissões. Manter recuperáveis os erros de leitura.
6. Comparar throughput em execução prolongada separadamente da latência de processo. Registrar alocação, RAM, p95, p99 e custo de build em hardware independente.

## Matriz das 16 referências

A meta solicitada de +210% a +320% equivale a **3,1× a 4,2× de vazão** para trabalho idêntico. Uma redução de tempo tem outra escala. Segurança, expressividade e ergonomia pedem evidências próprias. Nenhuma diferença percentual de arquitetura foi inferida a partir de densidade de código ou de contagem de funcionalidades.

| Referência | Evidência acumulada até esta beta | Prova pendente |
|---|---|---|
| C | Texto, matriz, BFS e relatório | Memória por operação e previsibilidade em baixo nível |
| C++ | Quatro casos de primos e as quatro cargas de aplicação | Templates, vetorização e custo de abstrações equivalentes |
| Rust | Mesmas oito cargas | Suíte de aliasing, diagnósticos e tempo de projeto incremental |
| Zig | Matriz i32, dois tamanhos | Alocador determinístico, ABI C e build cruzado |
| Nim | Matriz i32, dois tamanhos | Código gerado e custo das estratégias de memória |
| D | Matriz i32, dois tamanhos | Alocações em região sem GC e uso de templates |
| Go | Matriz i32, dois tamanhos | Fila de tarefas, latência de canais e tempo de build |
| Java | Quatro processos CLI frios | JIT aquecido, pausas e throughput sustentado |
| C# | Matriz i32, dois tamanhos | Comparar AOT e JIT com as mesmas tarefas assíncronas |
| Swift | Matriz i32, dois tamanhos | Retenções, liberações e transferência de propriedade |
| Kotlin | Matriz i32, dois tamanhos | Corrotinas, interoperabilidade e latência por plataforma |
| Julia | Matriz i32, dois tamanhos | Especialização, compilação inicial e kernel aquecido |
| Fortran | Multiplicação de matrizes i32 | Matrizes f64, SIMD e variação por tamanho |
| OCaml | Matriz i32, dois tamanhos | Inferência e análise de variantes em um compilador |
| Ada | Matriz i32, dois tamanhos | Contratos, rejeições estáticas e limites numéricos |
| TypeScript | Quatro processos CLI via Node | Checagem estática, latência do editor e execução aquecida |

As dez referências sem medição na beta anterior participaram da [mesma multiplicação i32](benchmarks/beta13/README.md). A tabela também conserva os testes anteriores de [aplicações](benchmarks/architecture/README.md). As colunas de prova pendente continuam necessárias mesmo onde BeFaster venceu a comparação de matrizes.

## Ordem de trabalho para chegar à 1.0

1. **Autocompilação completa.** Substituir a montagem de tokens e AST em Rust. Implementar tabelas de símbolos, resolução de módulos, especializações, checagem de tipos, construção do MIR e diagnóstico em BeFaster. Migrar o emissor completo, CLI e ferramentas. Reduzir a interface C a primitivas documentadas. O teste de saída é construir a CLI inteira em duas gerações sem Rust, compilar a suíte e comparar diagnósticos e resultados.
2. **Segurança da memória.** Modelar empréstimos por campo, donos em variantes, referências retornadas e ciclos de destruição. Rodar testes gerativos de programas válidos e inválidos, verificar a ABI nativa e cobrir todos os caminhos de saída com sanitizadores. Definir comportamento de OOM, limite de pilha e custo máximo de uma coleta.
3. **Confiabilidade.** Padronizar erros recuperáveis de leitura, escrita, alocação e execução de tarefas. Documentar erros parciais, recuperação, compatibilidade de formatos, política de depreciação, modelo de memória concorrente e comportamento numérico.
4. **Produtividade.** Resolver imports no editor, tipar lambdas, métodos e interfaces, preservar comentários no formatador, gerar documentação de APIs, estabilizar FFI C e importar bibliotecas externas de modo verificável. Publicar o formato do manifesto e lockfile e testar builds offline reproduzíveis.
5. **Tempo de construção.** Evitar ampliar cada byte do lexer para i32. Medir custo do solucionador por dono. Reusar AST, MIR e objetos por função ou módulo, invalidando mudanças de interface e atributos. Medir builds frios e quentes de projetos multifile, custo de link, espaço de cache e pico de RAM.
6. **Desempenho vetorial.** Melhorar acesso a cache em matrizes grandes, validar SIMD em ARM64 e em x86 sem AVX2, medir formas retangulares, i32 amplo e f64. Comparar kernels equivalentes e bibliotecas otimizadas com o mesmo orçamento de threads, contabilizando cópias e empacotamento.
7. **Aplicações e concorrência.** Incluir serviços, processamento de arquivos grandes, grafos esparsos, pipelines de tarefas e cancelamento. Medir vazão sustentada, p95/p99, memória, energia, pausas de GC e escalabilidade por núcleo. Rodar sanitizador de threads onde suportado.
8. **Portabilidade e distribuição.** Validar instalação limpa e atualizações nativas nos três sistemas, inclusive caminhos Unicode e ambientes restritos. Definir suporte mínimo de CPU e libc. Assinar artefatos, publicar procedência e dependências, implementar rollback e documentar compatibilidade entre releases.

## Como avaliar as metas

Para tempo menor ser melhor, use a razão mediana da referência / mediana de BeFaster. Relate 2× somente quando a razão alcançar 2 contra a melhor implementação da categoria. Para afirmar superioridade geral de 210–320%, exigir 3,1–4,2× em uma cesta pública pré-definida, com pesos por família, média geométrica dos fatores, intervalo de incerteza e resultados individuais inclusive regressões. Repetir em hardware independente, com entradas externas, resultados validados e implementações revisadas. Separar kernels de aplicações, inicialização de regime aquecido e build sem alterações de recompilação real. Dois tamanhos da mesma operação não contam como duas famílias. As 320 vitórias independentes e a superioridade geral pedidas como meta permanecem sem demonstração.
