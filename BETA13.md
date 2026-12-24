# BeFaster 0.1.3-beta

Esta versão experimental sucede a 0.1.2-beta.2. A estável continua em 0.1.1. Os comandos abaixo usam a raiz do projeto, com `bfster` no PATH. Quem extrair o pacote pode usar `./bfup run` ou `.\bfup.exe run` antes de cada subcomando.

## Valores, tipos e falhas recuperáveis

```bfster
enum Event { Number(i32), Quit }
struct Box<T> { value: T }

fn identity<T>(x: T): T:
    ret x

fn main():
    val input = Box<str>("42")
    val result: Result<i32,i32> = @::parse_i32(input.value)
    match result:
        Ok(value):
            @::out(identity<i32>(value))
        Err(code):
            @::out("Erro", code)
```

A compilação cria uma versão tipada para cada lista distinta de argumentos usada no arquivo. Não há dicionários de tipos no executável. As operações são verificadas ao instanciar. Um modelo nunca usado pode conter um erro que só aparece no primeiro uso. Declare parâmetros com inicial maiúscula e use nomes distintos das variáveis. Cole o `<` ao nome e separe `>` de `=` por espaço. Não há inferência dos argumentos, restrições de interface ou exportação de modelos entre módulos. O limite por arquivo é de 512 especializações. Há limites de profundidade e tamanho para impedir expansão sem fim. A estratégia segue o princípio de [monomorfização do rustc](https://rustc-dev-guide.rust-lang.org/backend/monomorph.html).

- `Option<T>::Some(x)` e `Option<T>::None` representam presença e ausência.
- `Result<T,E>::Ok(x)` e `Result<T,E>::Err(e)` distinguem sucesso e falha. Podem ser aninhados, como em `Result<Option<i32>,i32>`.
- `@::parse_i32` aceita texto decimal UTF-8 com dígitos ASCII, sinal opcional e sem espaços. Devolve `Err(1)` ao encontrar sintaxe inválida ou `Err(2)` ao ultrapassar a faixa de i32, conforme a primeira falha. O intervalo inclui −2147483648. O chamador pode prosseguir sem encerrar o processo.
- O discriminante de `match` é uma variável local. Cada braço usa o nome da variante e pode ligar seu valor a uma variável local. `_` cobre os casos restantes e deve vir por último. Variantes duplicadas, braços inalcançáveis e faltas de cobertura são erros de compilação. Não há guardas ou desestruturação recursiva em um único padrão.
- Cada variante admite zero ou um valor copiável. Agrupe vários campos em uma struct. O backend armazena uma etiqueta e uma união anônima C11. O tamanho da carga depende da maior variante e do alinhamento. Não exponha esse layout como ABI pública.

### Retorno antecipado com `try`

```bfster
fn positive(text: str): Result<bool,i32>:
    val n = try @::parse_i32(text)
    ret Result<bool,i32>::Ok(n > 0)
```

A declaração `val nome = try expressão` avalia uma única vez. Em sucesso, associa o conteúdo de Ok ou Some ao nome. Em falha, retorna Err com o mesmo tipo de erro ou None da função atual. O tipo do sucesso pode mudar, como de i32 para bool no exemplo. Não se pode misturar Result e Option. O compilador transforma a propagação em um ramo antes da análise de ownership. A saída antecipada executa a limpeza lexical normal, verificada em [recover.bfster](tests/recover.bfster). O uso é restrito a declarações val sem anotação. Use match para tratar uma falha localmente.

A conversão numérica é a primeira operação integrada que retorna Result. O tratamento recuperável uniforme de arquivos e o suporte a cargas proprietárias ficam pendentes. Aritmética comum, dimensões inválidas e acessos fora dos limites continuam com falha de execução 101.

## Ownership aninhado

```bfster
struct Label { text: String }
struct Envelope { label: Label, size: i32 }

fn main():
    val name = String("item")
    val inner: Label = Label(move name)
    val outer: Envelope = Envelope(move inner, 1)
    val final = move outer
    @::out(final.label.text)
```

Um campo proprietário torna todo o registro proprietário, inclusive através de várias camadas. O construtor exige anotação e transferência explícita de cada proprietário. Uma leitura de String empresta o texto temporariamente. Usar `inner` depois do movimento ou extrair parcialmente um registro proprietário é erro. A destruição percorre os campos em ordem inversa e o movimento limpa a origem. Registros proprietários permanecem locais. Tipos recursivos por valor são rejeitados. O GC de grafos continua opcional e `--no-gc` aceita os dois exemplos.

Execute `bfster run tests/patterns.bfster --release --stats`. A variante de teste usa uma alocação para o texto e uma liberação. Veja [os casos de rejeição](tests/native/beta13.rs).

## Dependências e pacotes

Na raiz do projeto crie `base.bfster` com `fn answer(): i32 { ret 42 }`. Em `dep.bfster`, escreva

```bfster
use pkg::base
fn value(): i32:
    ret base::answer()
```

Em `src/main.bfster`, use

```bfster
use pkg::dep
fn main():
    @::out(dep::value())
```

```sh
bfster pkg add base base.bfster
bfster pkg add dep dep.bfster
bfster pkg list
bfster pkg verify
bfster run
```

O comando de gestão opera no diretório atual. O compilador procura o primeiro `bfster.lock` nos ancestrais da entrada. Guarde os fontes e o lockfile no projeto com caminhos relativos. O hash SHA-256 fixa o conteúdo de cada arquivo. Após revisar uma mudança, execute `pkg add` novamente. `bfster pkg remove dep` retira a entrada e preserva o fonte. O hash detecta divergência com o lockfile, sem autenticar o autor. A verificação de hashes não substitui `bfster check`.

Imports `local` partem da pasta do módulo importador. `lib` usa `BF_LIB_DIR`. Pacotes só importam `pkg` ou `std`. Os módulos fornecem funções qualificadas. O carregador rejeita ciclos, caminhos ambíguos para o mesmo nome e cadeias além de 64 níveis. Uma dependência compartilhada é emitida uma vez. Ainda não há registro remoto, resolução SemVer, privacidade ou versões simultâneas do mesmo nome.

## Pool, canais e tarefas de CPU

```bfster
fn square(x: i32): i32:
    ret x * x

fn main():
    @::pool(3)
    val ch = @::channel(2)
    assert(@::spawn(ch, 7, square))
    assert(@::send(ch, 5))
    assert(@::pending(ch) == 2)
    @::out(@::await(ch))
    @::out(@::await(ch))
```

A saída é 49 e depois 5, mesmo se 5 estiver pronto primeiro. O pool é único no processo. Configure de 1 a 64 trabalhadores antes da primeira tarefa ou aceite o padrão de 4. O tamanho fica fixo. A fila circular pré-aloca um espaço por mensagem. A capacidade inclui tarefas ainda em execução e resultados ainda não consumidos. `spawn` e `send` retornam falso sem enfileirar quando o canal está cheio. `pending` inclui os dois estados. `await` aguarda o primeiro item e falha se não houver nenhum. Ao sair do escopo, resultados pendentes são aguardados e descartados.

Apenas o produtor principal gerencia os canais locais. Cada trabalhador recebe e retorna i32 por valor. A análise transitiva rejeita E/S, GC, alocações e paralelismo aninhado nos callbacks. Não há cancelamento, múltiplos consumidores, async de E/S ou recuperação de falha no trabalhador. A ordem de entrega pode atrasar uma tarefa rápida atrás de outra longa. A [documentação de canais de Go](https://go.dev/doc/effective_go#channels) serviu como referência para distinguir capacidade e bloqueio. Valide com `bfster run tests/tasks.bfster --release --stats`.

## Matrizes e compilação

`matrix::multiply(&a, &b, &mut out, m, k, n)` calcula um produto em ordem por linhas e sobrescreve o destino. Usa blocos de quatro linhas e seleciona AVX2 em x86-64 compatível. Se os dados cabem no intervalo de −32767 a 32767 e todo produto e soma parcial cabem em i32, o caminho compacto combina pares de produtos de 16 bits e acumula em 32 bits. Usa até 16 MiB temporários. O limite de segurança é `maxabs(a) × maxabs(b) ≤ INT32_MAX / k` para k positivo. Quando a prova falha, a implementação verifica produtos e somas individualmente. O caminho convencional cobre outras arquiteturas. Compare com as [estratégias de vetorização do LLVM](https://llvm.org/docs/Vectorizers.html). O [teste independente](tests/matrix13.py) cobre resíduos de blocos, valores negativos, dimensões vazias e overflow.

Em release o objeto matricial é compilado ao construir o compilador. Estatísticas, debug e `--emit-c` conservam o código completo. Use `bfster build src/main.bfster --release --incremental` duas vezes. A primeira cria o binário e o registro de cache. A segunda verifica o conteúdo do executável antes de reutilizá-lo. Em Linux, arquivos sem a sequência literal `use` têm um caminho rápido antes da análise, condicionado ao fonte, modo, opção de GC, metadados de bfster e CC, diretório e ambiente selecionado. Outros casos resolvem as dependências e comparam o C gerado. Se o fonte mudar sem alterar o C alcançável, um segundo nível permite reutilizar o binário após a análise. O cache é local e pressupõe uma área de trabalho confiável. Após trocar headers de sistema, linker ou dependências ocultas de um wrapper, reconstrua sem a flag. Alterações de código ainda podem exigir recompilar a unidade inteira.

## Autocompilação e validação

```sh
bash scripts/selfhost.sh --from-c
cargo build --release --locked
HOST_CC=clang bash scripts/bootstrap-clean.sh
bash scripts/selfhost.sh
python3 scripts/bootstrap.py target/release/bfster --check
cargo test --locked
cargo test --locked --features reference-core
bash tests/sanitize.sh
python3 tests/matrix13.py
python3 tests/ownership_trace.py
python3 tests/gc_model.py
```

O primeiro comando usa GCC ou Clang e o C de partida incluído. A partir do ZIP, execute esse comando depois de extrair tudo. Os comandos Cargo e os testes de desenvolvimento exigem o repositório completo. O bootstrap testa também os programas internos de core e bfup, incluindo arrays e acessos verificados. Sem Rust no caminho, o compilador [seed](compiler/seed.bfster) recompila seu fonte por três gerações, compara a emissão C byte a byte, regenera as quatro unidades de produção e compila um programa independente. O segundo caminho parte do bfster completo. Durante o build normal, [host.rs](compiler/host.rs) compila seed.c para a máquina local, recompila seed.bfster e exige um ponto fixo. O próprio seed gera as unidades em OUT_DIR, incluindo os nomes da ABI. A etapa final usa as unidades novas. Os snapshots versionados de referência são comparados pelos testes. Em compilação cruzada, HOST_CC escolhe o compilador da máquina local para o bootstrap. O compilador C do alvo continua separado. A comparação é do código gerado, sem promessa de igualdade dos executáveis. Para atualizar os arquivos após revisar uma alteração intencional use `REFRESH_SEED=1 bash scripts/selfhost.sh` e confira as diferenças. O modo `reference-core` liga o núcleo legado gerado pelo frontend completo para comparação.

O seed aceita somente o dialeto interno de fontes confiáveis. A normalização de módulos aceita cabeçalhos de uma linha. O modo layout encerra antes do main de testes. O modo program inclui o main para validação. O seed não aplica toda a tipagem, análise de memória ou validação da CLI. A geração independente cobre tokens e blocos, precedência, regras binárias, análise de movimentos e empréstimos, decisões do bfup e políticas de crescimento e coleta. A árvore completa, o sistema de tipos geral, a construção do MIR, o emissor completo, a CLI, o LSP e a integração de sistema ainda dependem de Rust. As primitivas de execução dependem de C. O critério para um [bootstrap integral](https://rustc-dev-guide.rust-lang.org/building/bootstrapping/what-bootstrapping-does.html) é reconstruir e testar o bfster completo sem o frontend Rust.

Veja [resultados e protocolos](benchmarks/beta13/README.md), [matriz de pendências](MATURITY.md) e [instalação](INSTALL.md).
