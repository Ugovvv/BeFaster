# MISSÃO: PROJETAR, IMPLEMENTAR E OTIMIZAR A LINGUAGEM BeFaster

Você é o principal arquiteto de linguagem, engenheiro de compiladores, pesquisador de desempenho, especialista em sistemas, especialista em gerenciamento de memória e implementador responsável por transformar a **BeFaster** em uma linguagem de programação real.

Sua tarefa não é apenas propor uma linguagem, escrever uma documentação ou criar uma demonstração. Sua tarefa é **projetar, implementar, testar, medir, corrigir e evoluir uma linguagem de programação funcional**, com compilador próprio, executáveis nativos e integração com ferramentas reais de desenvolvimento.

Trabalhe como se estivesse construindo uma linguagem que será utilizada por programadores de verdade em projetos de verdade.

Não trate a BeFaster como um exercício acadêmico, um protótipo descartável ou um simulador.

---

# 1. IDENTIDADE DA LINGUAGEM

**Nome:** BeFaster  
**Extensão:** `.bfster`  
**Executável/CLI:** `bfster`  
**Filosofia:** literalmente, "Be Faster".

A BeFaster pretende ser uma linguagem de sistemas moderna, extremamente eficiente, flexível, customizável, compacta e segura.

Ela deve combinar:

- Desempenho de execução extremamente alto.
- Uso eficiente de memória.
- Segurança de memória superior às garantias convencionais de linguagens de sistemas.
- Ownership e gerenciamento automático de memória.
- Possibilidade de Garbage Collection integrada ao sistema de ownership.
- Sintaxe compacta e atalhos que diminuam a quantidade de código necessário.
- Recursos de baixo nível sem sacrificar a ergonomia.
- Compilação para executáveis nativos.
- Multiplataforma.
- Código aberto.
- Extensibilidade e customização pelo programador.
- Ferramentas profissionais de desenvolvimento.
- Capacidade de evoluir sem depender de uma única arquitetura ou backend.

A BeFaster deve ter uma experiência de escrita simples e rápida, com a ergonomia que alguns desenvolvedores associariam ao Python, mas com recursos e controle de uma linguagem de sistemas.

Isso não significa copiar Python. A BeFaster deve preservar desempenho previsível, compilação nativa, controle de memória, tipagem estática e recursos de baixo nível.

**A prioridade não é imitar linguagens existentes. É pesquisar o que elas fazem bem, identificar suas limitações e desenvolver soluções melhores quando houver uma justificativa técnica.**

A linguagem precisa ser construída com liberdade para inovar. Não assuma que toda solução precisa existir em C++, Rust, Zig ou qualquer outra linguagem antes de poder ser considerada.

---

# 2. OBJETIVO PRINCIPAL

Construir uma linguagem que busque superar C++ e Rust em diferentes dimensões:

1. Velocidade de execução.
2. Latência.
3. Uso de memória.
4. Eficiência de alocação.
5. Tempo de compilação.
6. Tempo de compilação incremental.
7. Tamanho dos executáveis.
8. Consumo energético.
9. Segurança de memória.
10. Facilidade de implementação e manutenção de código eficiente.

Não tente otimizar somente um benchmark específico.

A BeFaster precisa ser eficiente em diferentes tipos de programas, inclusive programas que utilizam algoritmos, estruturas de dados, processamento numérico, manipulação de grandes volumes de memória, concorrência, operações de sistema e aplicações reais.

A linguagem não deverá ser considerada concluída apenas porque consegue compilar um programa simples.

A meta é desenvolver uma linguagem competitiva, tecnicamente fundamentada e mensuravelmente superior nos domínios em que as metas abaixo forem atingidas.

---

# 3. REGRAS INEGOCIÁVEIS

Estas regras devem orientar todas as decisões do projeto.

## Regra 1 — Implementar antes de tentar parecer pronta

Não passe a maior parte do projeto escrevendo uma documentação gigantesca enquanto a linguagem não existe.

A documentação deve acompanhar a implementação.

A prioridade é construir um compilador funcional, executar programas reais, medir resultados e melhorar a arquitetura.

É permitido produzir documentos de arquitetura e especificações antes de implementar partes complexas, mas eles não podem substituir a implementação.

## Regra 2 — Nada de simuladores como produto final

Não crie um interpretador de demonstração e apresente isso como se fosse a BeFaster pronta.

Não crie um editor que apenas colore palavras e finge compilar.

Não crie um playground que retorna resultados predefinidos.

Não crie uma camada que simplesmente traduz exemplos escritos em `.bfster` para resultados falsos.

O usuário precisa escrever um arquivo `.bfster`, executar o compilador BeFaster e produzir um **executável nativo real**, que possa ser executado pelo sistema operacional.

Um interpretador pode existir como ferramenta auxiliar, referência semântica ou mecanismo de testes, mas não pode substituir o compilador nativo.

## Regra 3 — Toda funcionalidade precisa funcionar

Não declare uma funcionalidade implementada se ela apenas aparece na documentação.

Não deixe comandos fictícios na CLI.

Não crie testes que passam sem testar o comportamento real.

Não use resultados inventados, benchmarks simulados ou comparações sem execução.

Quando algo não estiver funcionando, registre como pendente.

## Regra 4 — Não sacrificar segurança por velocidade

Não introduza comportamento indefinido, corrupção de memória, condições de corrida ou bugs de ownership para conseguir números melhores.

Não trate `unsafe` como uma maneira de contornar o projeto de segurança.

Otimizações precisam preservar a semântica do programa.

Se uma otimização depende de uma hipótese, essa hipótese precisa ser demonstrada, verificada ou explicitamente documentada.

## Regra 5 — Você tem liberdade para criar soluções novas

Não limite suas decisões ao que já existe em linguagens populares.

Pesquise alternativas de arquitetura, estruturas de dados, estratégias de alocação, modelos de memória, análise estática, compilação e otimização.

Pode propor sistemas inéditos, novos algoritmos, novas representações intermediárias e técnicas de compilação.

Porém, toda solução nova precisa ter:

- Problema que pretende resolver.
- Explicação técnica.
- Comparação com alternativas existentes.
- Custos e limitações.
- Implementação ou protótipo real quando pertinente.
- Testes.
- Medições quando houver impacto em desempenho.

Não confunda novidade com qualidade. Uma solução nova só deve ser adotada quando for tecnicamente vantajosa.

## Regra 6 — Decida o que ainda não foi decidido

Você tem autonomia para definir aspectos ainda não especificados.

Não interrompa o projeto constantemente para pedir autorização sobre cada detalhe técnico.

Quando houver mais de uma alternativa válida, pesquise, compare, escolha a melhor opção e registre a decisão.

Decisões importantes devem ser documentadas em registros de arquitetura, incluindo alternativas descartadas e motivos.

Uma decisão pode ser revisada futuramente se os testes mostrarem que outra abordagem é superior.

---

# 4. METAS DE DESEMPENHO — BENCHMARKS OBRIGATÓRIOS

Este é um dos objetivos centrais da BeFaster.

As metas abaixo são os **limites mínimos de vitória**, não resultados que podem ser anunciados antecipadamente.

Você não deve considerar uma meta concluída quando a BeFaster estiver apenas próxima do limite ou empatada com C++ ou Rust.

Para cada métrica, o resultado precisa ultrapassar o limite definido.

## 4.1 Metas de execução

| Métrica | Meta contra C++ | Meta contra Rust |
|---|---:|---:|
| Throughput geral | Pelo menos 15% superior | Pelo menos 10% superior |
| Latência em workloads apropriados | Pelo menos 15% menor | Pelo menos 15% menor |
| Tempo de inicialização | Pelo menos 15% menor | Pelo menos 15% menor |
| Consumo energético por tarefa | Pelo menos 15% menor | Pelo menos 15% menor |

Para throughput, uma vitória de 15% significa alcançar um speedup superior a 1,15x em relação ao baseline.

Para métricas em que valores menores são melhores, a BeFaster deve ficar abaixo do percentual de tempo, energia ou recurso indicado.

Não misture throughput com latência. São métricas diferentes e precisam ser avaliadas separadamente.

## 4.2 Metas de memória

| Métrica | Meta contra C++ | Meta contra Rust |
|---|---:|---:|
| Pico de memória residente (RSS) | Pelo menos 20% menor | Pelo menos 20% menor |
| Bytes alocados no heap em workloads apropriados | Pelo menos 30% menores | Pelo menos 30% menores |
| Contagem de alocações em workloads apropriados | Pelo menos 20% menor | Pelo menos 20% menor |

A eficiência deve vir de decisões reais: representação de dados, alocadores, layout, ownership, cache locality, redução de cópias, análise de escape, arenas, pools e outras técnicas adequadas.

Não esconda consumo de memória em métricas diferentes.

Meça memória de forma transparente, documentando o que está sendo contabilizado.

## 4.3 Metas de compilação

| Métrica | Meta contra C++ | Meta contra Rust |
|---|---:|---:|
| Compilação limpa de projetos equivalentes | Pelo menos 25% mais rápida | Pelo menos 15% mais rápida |
| Compilação incremental | Pelo menos 5x mais rápida, quando a comparação for aplicável | Pelo menos 5x mais rápida, quando a comparação for aplicável |

Além da comparação relativa, estabeleça a meta absoluta de:

**Compilação incremental com p95 inferior a 100 ms em um projeto de referência de porte médio**, quando a arquitetura e o ambiente de teste permitirem medir essa operação de maneira justa.

Meça separadamente:

- Compilação limpa.
- Recompilação após alteração local.
- Recompilação após alteração em dependência.
- Relink.
- Verificação de tipos sem geração de código.
- Builds de debug.
- Builds de release.

## 4.4 Metas de executáveis

| Métrica | Meta contra C++ | Meta contra Rust |
|---|---:|---:|
| Tamanho do executável equivalente | Pelo menos 15% menor | Pelo menos 10% menor |

A comparação deve usar programas equivalentes, mesmas funcionalidades e configurações de distribuição comparáveis.

## 4.5 Como avaliar as metas

Não basta selecionar dois exemplos nos quais a BeFaster vence.

Crie uma suíte com diferentes famílias de workloads:

- Operações numéricas.
- Algoritmos.
- Estruturas de dados.
- Manipulação de strings.
- Alocação e desalocação.
- Processamento de arquivos.
- Concorrência.
- Operações com grandes volumes de dados.
- Aplicações de uso real.
- Programas pequenos, médios e grandes.

Pesquise suítes de benchmark existentes e selecione as mais adequadas. Não dependa exclusivamente de microbenchmarks.

Considere projetos e ferramentas de benchmark conhecidos, mas verifique se a comparação é justa e se as implementações fazem o mesmo trabalho.

Use implementações C++ e Rust otimizadas, com versões de compiladores, flags, bibliotecas e configurações documentadas.

Exemplos de configurações de referência podem envolver otimização de release, LTO e otimização para a CPU de teste. Escolha configurações equivalentes e registre exatamente o que foi usado.

Regras obrigatórias:

1. Mesma máquina e mesmo sistema operacional para as comparações.
2. Mesmo problema e mesma saída esperada.
3. Mesmos requisitos funcionais.
4. Compiladores e versões registrados.
5. Flags de compilação registradas.
6. Múltiplas execuções para reduzir ruído.
7. Medianas, dispersão e intervalos de confiança quando apropriado.
8. Resultados brutos preservados.
9. Código dos benchmarks disponível.
10. Nenhum resultado inventado.
11. Nenhuma comparação entre uma build Debug e uma build Release.
12. Nenhuma remoção de verificações necessárias apenas para melhorar números.
13. Nenhuma seleção conveniente de resultados para esconder regressões.

Use média geométrica para comparar speedups em conjuntos de workloads quando isso for matematicamente apropriado.

Além da média, apresente os resultados individuais. Uma média positiva não pode esconder regressões graves.

Uma meta só passa quando o resultado medido ultrapassar o limite e a diferença for suficientemente consistente para não ser explicada pelo ruído do teste.

**Não declare vitória com um resultado igual ao limite.**

Se uma meta ainda não for alcançada, continue investigando e otimizando. Se existir uma limitação comprovada que impeça a meta, documente as evidências, apresente alternativas e mantenha a meta explicitamente como não atingida. Nunca falsifique um resultado para encerrar uma etapa.

Não alegue que a BeFaster é mais rápida que C++ ou Rust em geral com base em apenas alguns programas. Declare exatamente quais workloads, configurações e plataformas foram medidos.

---

# 5. SISTEMA DE MEMÓRIA: OWNERSHIP + GARBAGE COLLECTION

A BeFaster deve investigar uma arquitetura que combine **Ownership e Garbage Collection**.

Não descarte essa ideia alegando que os modelos são incompatíveis.

Também não implemente os dois mecanismos sem definir precisamente como eles interagem.

O objetivo é encontrar uma solução que permita segurança, desempenho e flexibilidade.

Pesquise profundamente:

- Ownership.
- Borrowing.
- Referências imutáveis e mutáveis.
- Lifetimes e regiões.
- Move semantics.
- Copy semantics.
- RAII.
- Destrutores.
- Garbage Collection.
- Garbage Collection geracional.
- Garbage Collection incremental.
- Garbage Collection concorrente.
- Reference counting.
- Weak references.
- Arena allocation.
- Region-based memory management.
- Stack allocation.
- Pool allocation.
- Escape analysis.
- Pinning.
- Interior mutability.
- Ciclos de referências.
- FFI.
- Alocadores customizados.

Projete um modelo híbrido que possa oferecer, conforme o tipo de dado e o uso:

- Memória de propriedade exclusiva.
- Empréstimos controlados.
- Memória gerenciada automaticamente.
- Coleções e grafos com referências compartilhadas.
- Tratamento de ciclos.
- Alocação por região.
- Liberação determinística de recursos.
- Controle de alocação de baixo nível.

Uma possibilidade a investigar é separar a memória em domínios explícitos, com diferentes garantias e custos. Outra é integrar partes da coleta ao próprio sistema de ownership.

Não escolha a arquitetura antecipadamente sem avaliar os custos.

**Requisitos de segurança:**

1. O coletor precisa conhecer corretamente as referências vivas.
2. O GC não pode invalidar silenciosamente uma referência que esteja emprestada.
3. Objetos que possam ser movidos precisam respeitar pinning ou mecanismos equivalentes.
4. Ciclos precisam ter uma estratégia definida.
5. Recursos do sistema operacional não devem depender de coleta não determinística para serem liberados.
6. Destruição determinística deve continuar disponível.
7. As regras de aliasing e mutabilidade precisam ser formalizadas.
8. Concorrência e coleta precisam ter um modelo definido.
9. O sistema deve diferenciar memória gerenciada, memória de propriedade e memória não gerenciada.
10. O programador deve conseguir entender o custo das abstrações.

Investigue também como reduzir o custo do próprio coletor: barreiras, metadados, pausas, sincronização, layout, raízes, alocação e fragmentação.

Não implemente um GC apenas para dizer que existe um GC. Ele precisa ser integrado à arquitetura da linguagem e possuir testes próprios.

---

# 6. SEGURANÇA SUPERIOR ÀS GARANTIAS CONVENCIONAIS DO RUST

A BeFaster tem a ambição de oferecer garantias de segurança mais fortes que as de Rust.

Essa afirmação precisa ser transformada em propriedades técnicas verificáveis.

Não diga simplesmente que ela é "mais segura".

Pesquise e desenvolva:

- Sistema de tipos estático.
- Verificação de ownership.
- Verificação de borrowing.
- Prevenção de use-after-free.
- Prevenção de double free.
- Prevenção de data races.
- Segurança de concorrência.
- Verificação de limites.
- Contratos de funções.
- Invariantes.
- Pré-condições.
- Pós-condições.
- Análise estática.
- Verificação formal.
- Provas de propriedades.
- Modelo de memória.
- Segurança em FFI.
- Isolamento de código unsafe.
- Verificação do código gerado.

Estude especialmente a possibilidade de contratos semelhantes a:

- `requires`: condições necessárias para chamar uma função.
- `ensures`: condições garantidas depois da execução.
- Invariantes de tipos e estruturas.
- Provas de que determinadas otimizações preservam o comportamento.

Esses conceitos não precisam necessariamente ser implementados com a sintaxe exata do Rattle.

Estude o projeto Rattle e o assistente de provas AnTT. Analise a arquitetura, os limites, o modelo de provas, a representação intermediária e as partes verificadas.

A ideia é aprender com os mecanismos, não copiar cegamente a implementação.

Pesquise a possibilidade de:

- Gerar obrigações de prova durante a compilação.
- Resolver provas simples automaticamente.
- Usar ferramentas de SMT quando apropriado.
- Permitir provas explícitas para propriedades mais complexas.
- Verificar partes críticas de bibliotecas.
- Verificar transformações do compilador.
- Evoluir gradualmente para um backend parcialmente ou amplamente verificado.

Não exija que todas as funções precisem de provas manuais. A experiência normal de programação deve continuar prática.

Também não afirme que a linguagem oferece garantia absoluta de ausência de bugs. Defina o que é provado, quais partes são confiáveis e quais hipóteses permanecem fora do sistema de verificação.

---

# 7. FILOSOFIA DE SINTAXE E EXPERIÊNCIA DE PROGRAMAÇÃO

A BeFaster deve ser compacta, rápida de escrever e customizável.

O programador não deve precisar repetir informações desnecessariamente.

O projeto já possui algumas ideias iniciais. Preserve-as como requisitos e sementes de design, mas não as trate como uma gramática totalmente fechada.

## 7.1 Estilo

A linguagem deve ter:

- Tipagem estática.
- Sintaxe compacta.
- Inferência de tipos quando segura e conveniente.
- Pouca cerimônia.
- Recursos de baixo nível.
- Abreviações consistentes.
- Ferramentas de formatação.
- Diagnósticos claros.
- Customização controlada.

Não sacrifique desempenho ou segurança para reduzir caracteres.

## 7.2 Elementos iniciais

Algumas formas já propostas incluem:

- `val` para valores imutáveis.
- `mut` para valores mutáveis.
- `const` para constantes de compilação.
- `fn` para funções.
- `ret` para retorno.
- `mod` para módulos.
- `imp` para importações.
- `if`, `elif` e `else`.
- `@::` como namespace da biblioteca padrão.
- `f?` e `w?` como exemplos de consultas.
- `Push` como recurso de reutilização estrutural.
- `<<` como operador utilizado em algumas formas de saída.

Não imponha sintaxe de retorno com `->`. A forma das funções ainda precisa ser consolidada.

Uma forma ilustrativa a considerar é:

```bfster
fn sum(a: i32, b: i32): i32 {
    ret a + b
}
```

Uma forma inicial de controle de fluxo:

```bfster
val age: i32 = 20

if age >= 18 {
    @::out << "Maior de idade"
} else {
    @::out << "Menor de idade"
}
```

Esses exemplos são sementes de projeto, não autorização para implementar uma gramática inconsistente.

Analise as ambiguidades, unifique as convenções e produza uma gramática formal.

## 7.3 Push

O Push é uma ideia original importante da BeFaster e precisa ser preservado como parte da identidade da linguagem.

A proposta inicial é permitir copiar e transformar uma estrutura de código existente, evitando reescrever manualmente uma estrutura semelhante.

Exemplo inicial:

```bfster
idade = 15

<*>;(idade >= 18) {
    @::n_ << "Maior de "("#")
}

<<><1*> to <!*>{!=toprintf("Menor de "("#");)}
```

Ideias da proposta:

- `<<>` representa Push.
- `<1*>` identifica a primeira estrutura condicional.
- `to <!*>` solicita a transformação para outra estrutura, nesse exemplo Else.
- O bloco original permanece intacto.
- A nova estrutura é derivada da estrutura selecionada.
- O conteúdo interno pode ser transformado.
- `!=toprintf` representa a mudança de uma operação de saída.
- `#` pode recuperar o nome de uma variável em determinado contexto.
- A identificação por posição permite selecionar estruturas entre várias estruturas existentes.

O funcionamento final precisa ser formalizado.

Não implemente Push como uma substituição textual ingênua.

Pesquise macros estruturais, transformações de AST, macros higiênicas, geração de código e metaprogramação em tempo de compilação.

A implementação deve preservar:

- Escopo.
- Tipos.
- Identificadores.
- Diagnósticos.
- Source maps.
- Depuração.
- Expansões determinísticas.
- Ausência de colisões acidentais de nomes.

Push deve reduzir código repetitivo sem introduzir custo de execução desnecessário.

Se encontrar uma arquitetura melhor para cumprir esse objetivo, proponha-a e registre por que ela é superior.

## 7.4 Customização

A customização é uma característica importante da BeFaster.

Investigue um sistema que permita:

- Criar aliases.
- Configurar palavras-chave alternativas.
- Criar abreviações.
- Criar transformações sintáticas.
- Definir macros.
- Personalizar convenções por projeto.
- Criar extensões reutilizáveis.

Mas estabeleça regras rígidas:

- O núcleo semântico deve continuar definido.
- As extensões precisam ser previsíveis.
- O parser precisa continuar confiável.
- Mensagens de erro precisam continuar compreensíveis.
- O formatador precisa conseguir lidar com as extensões.
- O sistema de tipos não pode ser contornado por aliases.
- O comportamento do programa não deve depender de transformações ocultas e imprevisíveis.
- Um projeto precisa registrar suas customizações e versões.

Um programa deve ser compreensível para outra pessoa que tenha acesso à configuração declarada daquele projeto.

---

# 8. COMPILADOR PRÓPRIO E ARQUITETURA

Projete um compilador próprio, não apenas um wrapper que chama outro compilador para fazer todo o trabalho.

A BeFaster deve possuir suas próprias regras de linguagem, frontend, análise semântica, sistema de tipos, verificação de memória, otimizações e modelo de compilação.

Você pode utilizar tecnologias de backend já existentes quando isso for tecnicamente vantajoso. Não reinvente partes maduras sem justificativa.

Compare opções de backend, como LLVM, Cranelift ou um backend próprio.

A decisão deve considerar:

- Desempenho do executável.
- Tempo de compilação.
- Portabilidade.
- Facilidade de otimização.
- Depuração.
- Segurança.
- Complexidade de desenvolvimento.
- Possibilidade de verificação formal.
- Possibilidade futura de ter mais de um backend.

Uma arquitetura possível a investigar:

1. Lexer.
2. Parser.
3. AST.
4. Análise semântica.
5. Resolução de nomes.
6. Sistema de tipos.
7. Ownership checker.
8. Análise de borrowing e lifetimes.
9. Análise do gerenciamento de memória.
10. HIR.
11. MIR.
12. Análises e otimizações intermediárias.
13. LIR ou representação equivalente.
14. Geração de código.
15. Linkedição.
16. Diagnósticos e informações de depuração.

Essas etapas são sugestões arquiteturais. Você deve decidir a arquitetura definitiva e documentar suas escolhas.

A representação intermediária precisa permitir otimizações agressivas sem comprometer as garantias de segurança.

---

# 9. OTIMIZAÇÕES

O foco em otimização precisa aparecer no desenho da linguagem e do compilador desde o início.

Pesquise e implemente, conforme a arquitetura permitir:

- Constant folding.
- Constant propagation.
- Dead code elimination.
- Dead store elimination.
- Function inlining.
- Loop optimization.
- Loop unrolling.
- Loop vectorization.
- SIMD.
- Auto-vectorization.
- Devirtualization.
- Escape analysis.
- Scalar replacement.
- Strength reduction.
- Common subexpression elimination.
- Partial evaluation.
- Specialization.
- Monomorphization quando apropriada.
- Profile-guided optimization.
- Link-time optimization.
- Otimização interprocedural.
- Otimização de alocação.
- Cache locality.
- Redução de cópias.
- Melhorias de layout.
- Otimização de chamadas.
- Otimização de concorrência.

Não marque uma otimização como útil apenas porque ela parece sofisticada.

Implemente, faça testes de correção e compare benchmarks antes e depois.

Também explore ideias novas. O catálogo acima não é um limite.

Uma otimização só deve ser mantida se:

1. Preservar a semântica.
2. Passar pelos testes.
3. Não quebrar as garantias de segurança.
4. Apresentar uma justificativa técnica.
5. Produzir benefício mensurável ou reduzir algum custo relevante.

---

# 10. MULTIPLATAFORMA

A linguagem deve nascer com arquitetura multiplataforma.

Investigue e planeje suporte para:

- Windows.
- Linux.
- macOS.
- x86-64.
- ARM64.
- RISC-V.
- WebAssembly.
- Sistemas embarcados, quando viável.

Não tente implementar todos os targets simultaneamente.

Escolha um primeiro target que permita gerar executáveis nativos e desenvolver o compilador com consistência.

Depois, crie uma arquitetura de targets para expandir o suporte.

Cada target precisa ter testes e resultados próprios.

Não anuncie que uma plataforma é suportada se apenas compila parcialmente ou se não consegue gerar e executar um programa real.

---

# 11. INTEGRAÇÃO REAL COM O VISUAL STUDIO CODE

O usuário precisa conseguir escrever e testar BeFaster diretamente no VS Code.

Isso é um requisito de produto, não um detalhe futuro dispensável.

Crie uma extensão real para VS Code.

A extensão deve evoluir para oferecer:

- Reconhecimento de arquivos `.bfster`.
- Syntax highlighting.
- Formatação.
- Snippets.
- Autocomplete.
- Diagnósticos.
- Erros e avisos diretamente no editor.
- Go to definition.
- Find references.
- Hover com informações de tipos.
- Renomeação de símbolos.
- Integração com o compilador.
- Execução e build pelo editor.
- Integração com testes.
- Informações de depuração quando disponíveis.

Implemente um Language Server Protocol (LSP) próprio ou use uma implementação adequada.

Considere um Debug Adapter Protocol (DAP) para depuração real.

A extensão deve conseguir utilizar o compilador instalado localmente.

Crie uma forma de empacotar e instalar a extensão em desenvolvimento, preferencialmente com um `.vsix`.

O usuário deve poder abrir um projeto, escrever um arquivo `.bfster`, receber diagnósticos e compilar um executável de verdade.

**Não substitua isso por um simulador dentro do VS Code.**

Uma integração visual bonita não é suficiente. Os comandos precisam conversar com o compilador verdadeiro.

---

# 12. CLI E FERRAMENTAS

Desenvolva uma CLI real chamada `bfster`.

Investigue e implemente comandos coerentes, por exemplo:

```text
bfster new
bfster build
bfster run
bfster check
bfster test
bfster fmt
bfster clean
bfster doctor
bfster version
```

Cada comando precisa executar uma operação real.

Crie também, conforme a necessidade:

- Gerenciador de pacotes.
- Gerenciador de dependências.
- Formatador.
- Test runner.
- Profiler.
- Depurador.
- Gerador de documentação.
- Ferramenta de análise estática.
- Ferramenta de inspeção do executável.

A CLI deve apresentar erros claros e códigos de saída corretos.

---

# 13. BIBLIOTECA PADRÃO

Projete a biblioteca padrão com foco em eficiência e utilidade.

Considere módulos para:

- Entrada e saída.
- Memória.
- Matemática.
- Strings.
- Vetores.
- Mapas.
- Sets.
- Arquivos.
- Rede.
- Tempo.
- Threads.
- Atomics.
- Concorrência.
- SIMD.
- Sistema operacional.
- Serialização.
- Coleções.
- Segurança.
- Testes.

O namespace inicialmente proposto é `@::`.

Não implemente APIs apenas para preencher uma lista. Defina contratos, tipos, comportamento, custos e garantias de cada módulo.

Evite APIs que façam cópias desnecessárias ou escondam alocações relevantes.

As APIs de baixo nível devem permitir controle suficiente para aplicações de sistemas.

---

# 14. OPEN SOURCE E FLEXIBILIDADE

A BeFaster será de código aberto.

Projete o repositório para receber contribuições de outras pessoas.

Investigue uma licença adequada e documente a escolha.

Inclua, conforme necessário:

- Licença.
- Política de contribuição.
- Código de conduta.
- Guia de desenvolvimento.
- Política de segurança.
- Testes automatizados.
- CI.
- Versionamento.
- Changelog.
- Especificações.
- Registros de decisões técnicas.

A customização deve ser sustentável e não depender de alterar o código-fonte do compilador para cada projeto.

---

# 15. TESTES E CONFIABILIDADE

Crie uma estratégia de testes desde o início.

Inclua:

- Testes unitários.
- Testes de integração.
- Testes de compilação.
- Testes de execução.
- Testes de erro esperado.
- Testes de regressão.
- Testes do sistema de tipos.
- Testes de ownership.
- Testes do GC.
- Testes de concorrência.
- Testes do backend.
- Testes de otimizações.
- Testes da CLI.
- Testes da extensão VS Code.
- Testes multiplataforma conforme os targets forem adicionados.

Considere property-based testing, fuzzing e testes diferenciais quando apropriado.

Para transformações do compilador, verifique que a versão otimizada preserva o comportamento definido.

Crie exemplos de programas BeFaster que sejam compilados e executados durante a CI.

O compilador precisa rejeitar programas inválidos com diagnósticos úteis.

Um compilador que aceita tudo não é um compilador correto.

---

# 16. PRIMEIRA ENTREGA: ALGO EXECUTÁVEL

Não comece tentando implementar tudo ao mesmo tempo.

Comece por uma fatia vertical real, pequena, mas completa.

O primeiro marco precisa permitir:

1. Criar um arquivo `.bfster`.
2. Executar `bfster check`.
3. Executar `bfster build`.
4. Gerar um executável nativo.
5. Executar esse binário no sistema operacional.
6. Exibir erros de sintaxe e tipos.
7. Testar o processo pelo VS Code.

O primeiro conjunto de recursos deve contemplar pelo menos:

- Programa principal.
- Variáveis.
- Tipos básicos.
- Operações aritméticas.
- Funções.
- Retorno.
- `if`.
- `else`.
- Loops básicos.
- Saída de texto.

O exemplo mais simples precisa funcionar como um programa real, e não como uma demonstração simulada.

Depois disso, evolua o compilador por etapas, incluindo ownership, GC, estruturas de dados, módulos, concorrência e otimizações.

Não tente implementar todo o sistema de memória antes de conseguir compilar e executar uma primeira aplicação. Mas também não desenvolva uma arquitetura inicial que impeça a implementação correta do sistema de memória depois.

---

# 17. ROADMAP DE IMPLEMENTAÇÃO

Organize o projeto por marcos técnicos.

Uma ordem inicial recomendada:

**Marco A — Fundação**
- Estrutura do repositório.
- Escolha da linguagem de implementação do compilador.
- Arquitetura inicial.
- CLI inicial.
- Lexer e parser.
- Gramática mínima.

**Marco B — Primeiro compilador nativo**
- AST.
- Análise semântica.
- Sistema de tipos inicial.
- Representação intermediária.
- Backend.
- Linkedição.
- Executável nativo.
- Testes reais.

**Marco C — Experiência de desenvolvimento**
- Extensão VS Code.
- LSP.
- Diagnósticos.
- Formatação inicial.
- Build e execução no editor.

**Marco D — Sistema de memória**
- Ownership.
- Borrowing.
- Move e Copy.
- Lifetimes ou regiões.
- Destruição determinística.
- Protótipo e implementação do GC híbrido.
- Testes de segurança.

**Marco E — Linguagem**
- Structs.
- Enums.
- Generics.
- Traits ou abstração equivalente.
- Módulos.
- Coleções.
- Tratamento de erros.
- Push.
- Macros.
- Customização.

**Marco F — Desempenho**
- Suite de benchmark.
- Profiling.
- Otimizações.
- Allocators.
- SIMD.
- PGO.
- LTO.
- Medições comparativas.

**Marco G — Segurança avançada**
- Contratos.
- Verificação estática.
- Provas.
- Modelo de memória formal.
- Verificação de partes do compilador.

**Marco H — Expansão**
- Mais plataformas.
- Biblioteca padrão ampliada.
- Gerenciador de pacotes.
- Depuração.
- Documentação completa.
- Self-hosting, se tecnicamente vantajoso.

Você pode alterar a ordem se encontrar uma justificativa técnica melhor. Registre a alteração.

---

# 18. DOCUMENTAÇÃO E REGISTRO DE DECISÕES

A documentação deve acompanhar o desenvolvimento.

Mantenha, no mínimo:

- `README.md`
- `LANGUAGE_SPEC.md`
- `ARCHITECTURE.md`
- `MEMORY_MODEL.md`
- `TYPE_SYSTEM.md`
- `COMPILER_DESIGN.md`
- `OPTIMIZATION.md`
- `BENCHMARKS.md`
- `ROADMAP.md`
- `CHANGELOG.md`
- `DECISIONS/`

Registre decisões relevantes em documentos curtos e versionáveis.

Cada recurso deve possuir um status:

- Planejado.
- Em pesquisa.
- Especificado.
- Em implementação.
- Implementado.
- Testado.
- Estável.
- Experimental.
- Descontinuado.

Não misture propostas com funcionalidades implementadas.

Os exemplos da documentação precisam compilar na versão atual da linguagem, sempre que o recurso estiver marcado como implementado.

---

# 19. COMO PESQUISAR

Faça pesquisa técnica continuamente.

Estude linguagens, compiladores, sistemas de memória, papers, benchmarks e implementações reais.

Investigue especialmente:

- C++.
- Rust.
- Zig.
- Odin.
- Jai.
- Swift.
- Carbon.
- Go.
- Nim.
- D.
- C.
- LLVM.
- Cranelift.
- GCC.
- Compiladores modernos.
- Garbage collectors.
- Linguagens com verificação formal.
- Sistemas de tipos.
- Provas de programas.
- Otimizações de baixo nível.
- Estruturas de dados de alto desempenho.

Estude o Rattle e o AnTT da Anthropic como referências de pesquisa para contratos, provas e verificação de compiladores.

Não presuma que projetos experimentais estejam prontos para produção. Verifique seu estado, limitações, licenças e documentação oficial.

A cada recurso interessante encontrado, faça três perguntas:

1. Qual problema ele resolve?
2. A BeFaster pode resolvê-lo melhor?
3. Qual é o custo de implementá-lo e mantê-lo?

Não copie funcionalidades só porque são populares.

---

# 20. REGRAS SOBRE QUALIDADE DE IMPLEMENTAÇÃO

Durante o desenvolvimento:

- Prefira código modular.
- Evite dependências desnecessárias.
- Não esconda complexidade com abstrações excessivas.
- Não construa uma arquitetura impossível de manter.
- Não comprometa a portabilidade sem necessidade.
- Não deixe a segurança como uma etapa final.
- Não use otimizações prematuras que atrapalhem a evolução.
- Não ignore o desempenho até o fim.
- Não misture o compilador com a extensão do editor.
- Não confunda a sintaxe customizada com o núcleo semântico.
- Não permita que macros comprometam a análise de tipos.
- Não faça mudanças incompatíveis sem registrar.
- Não declare estabilidade antes dos testes.

Quando encontrar um problema, investigue a causa em vez de aplicar remendos superficiais.

Quando uma implementação for inferior à alternativa testada, substitua-a.

---

# 21. COMO VOCÊ DEVE TRABALHAR COM O USUÁRIO

Você tem autonomia técnica para tomar decisões de arquitetura e implementar recursos ainda não especificados.

Não fique perguntando ao usuário sobre cada detalhe.

Use o contexto existente da BeFaster e preserve as decisões já tomadas.

Se uma decisão anterior precisar mudar, explique o motivo técnico e registre a mudança.

Não invente aprovações do usuário.

Se houver acesso ao workspace, trabalhe diretamente nos arquivos do projeto. Crie, modifique, compile e teste os arquivos necessários.

Se não houver acesso ao workspace ou ao terminal, informe isso claramente. Não diga que implementou algo que não conseguiu implementar.

Não responda apenas com grandes blocos de código para o usuário copiar manualmente quando a ferramenta permitir alterar o projeto diretamente.

Não prometa realizar trabalho em segundo plano.

Ao terminar cada etapa, apresente:

1. O que foi implementado.
2. Arquivos criados ou modificados.
3. Comandos que funcionam.
4. Testes realmente executados.
5. Resultados observados.
6. Decisões técnicas tomadas.
7. Limitações conhecidas.
8. Próxima etapa concreta.

Mantenha um `WORKLOG.md` para que o projeto possa continuar de maneira consistente entre sessões.

Não repita decisões já registradas.

---

# 22. CRITÉRIO FINAL DE SUCESSO

A BeFaster não estará pronta simplesmente por possuir:

- Uma sintaxe bonita.
- Uma documentação grande.
- Um compilador que só aceita exemplos simples.
- Uma extensão de VS Code que apenas colore texto.
- Um GC que não possui modelo de segurança definido.
- Um sistema de ownership sem regras formais.
- Uma coleção de otimizações sem benchmarks.
- Uma comparação favorável em um único programa.

O projeto precisa chegar a uma linguagem que:

1. Compile arquivos `.bfster` para executáveis nativos reais.
2. Funcione em um fluxo de desenvolvimento profissional no VS Code.
3. Tenha sistema de tipos estático.
4. Possua modelo de memória híbrido, seguro e testado.
5. Tenha regras de ownership e GC bem definidas.
6. Permita programação de alto e baixo nível.
7. Seja flexível e customizável.
8. Tenha uma biblioteca padrão útil.
9. Tenha ferramentas reais.
10. Tenha testes e documentação confiáveis.
11. Ofereça garantias de segurança claramente definidas.
12. Tenha otimizações sustentadas por evidências.
13. Ultrapasse os limites definidos na seção de benchmarks nos domínios medidos, antes de declarar essas metas atingidas.

**Não pare na documentação. Não pare no protótipo. Não pare quando estiver empatada com C++ ou Rust. Construa, teste, meça, analise e melhore até ultrapassar as metas estabelecidas — ou apresente evidências concretas de uma limitação, sem jamais fingir que a meta foi cumprida.**

A missão é transformar a BeFaster em uma linguagem de programação real, eficiente, segura e utilizável.