# BeFaster 0.1.3 • 24 de dezembro de 2026

Pacote local com número de versão final. O compilador continua experimental até a estabilização da linguagem. O [manual](LANGUAGE_SPEC.md), a [instalação](INSTALL.md), a [biblioteca](std/README.md), os [resultados medidos](benchmarks/stable13/README.md) e as [oito frentes até 1.0](MATURITY.md) detalham o alcance.

## Primeira execução

Extraia o ZIP da sua plataforma. Os comandos abaixo usam o gerenciador do Linux. No PowerShell use `.\bfup.exe` no lugar de `./bfup`. Para gerar executáveis é necessário um compilador C compatível. No Windows use MinGW-w64 com winpthreads.

```sh
./bfup install
./bfup verify
./bfup run version
./bfup run run tests/results13.bfster --release --stats
./bfup run run tests/cancel.bfster --release
./bfup run run tests/kernels.bfster --release
./bfup run doc tests/results13.bfster
```

Cada programa de teste termina com código zero quando todas as verificações passam. Os dois primeiros são silenciosos, salvo as estatísticas solicitadas. A assinatura da API gerada por `doc` conserva parâmetros genéricos. O comando lista cabeçalhos de tipos e funções e omite os corpos. A descrição de campos e a documentação de parâmetros continuam manuais.

## Texto com recuperação

```bfster
fn tamanho(path: str): Result<i32,i32>:
    val texto = try @::try_read_file(path)
    ret Result<i32,i32>::Ok(@::bytes(texto))

fn main():
    val r = tamanho("INSTALL.md")
    match r:
        Ok(n):
            @::out(n)
        Err(codigo):
            @::out("Falha na leitura")
            @::out(codigo)
```

`@::try_read_file(path)` e `@::try_clone(s)` devolvem `Result<String,i32>`. `@::try_write_file(path,s)` e `@::try_append_file(path,s)` devolvem `Result<i32,i32>` com o número de bytes. Argumentos textuais aceitam str, String ou &String. Os arquivos são texto UTF-8 sem NUL. Leitura exige arquivo posicionável. O caminho antigo `@::read_file` continua encerrando com 101 se falhar.

| Código | Situação e ação |
|---|---|
| 10 | Arquivo de leitura ausente. Ofereça outro caminho ou um valor padrão. |
| 11 | Falha de abertura. Confira diretório, permissões e modo. |
| 12 | Posição ou tamanho inválido. O limite da leitura é 2.147.483.647 bytes. |
| 13 | Leitura incompleta, alteração de tamanho observada ou erro no fechamento. A cópia é descartada. |
| 14 | UTF-8 inválido ou NUL. Corrija a codificação antes de repetir. |
| 15 | Memória insuficiente nas operações de leitura e cópia recuperáveis. Outras alocações ainda podem encerrar o processo. |
| 16 | Escrita ou fechamento incompleto. Pode ter ocorrido truncamento ou escrita parcial. Verifique o destino antes de repetir, especialmente em append. |

Variantes podem ser donas de uma String. Em `val r = Result<String,i32>::Ok(move texto)` o antigo nome perde a propriedade. `match` empresta a carga no braço ativo. `val texto = try r` consome o portador proprietário. No erro, a função devolve a mesma família com o mesmo tipo de erro. O retorno de uma variante proprietária local transfere a propriedade. Isso também funciona com `Err(String)`. Confira sucesso, erro e encaminhamento em [results13](tests/results13.bfster). Parâmetros proprietários por valor e variantes com registros proprietários continuam restritos.

`val v = &p.child.name` permite guardar uma referência a um campo String. Mover a raiz exige que o último uso do empréstimo já tenha ocorrido. A verificação ainda trata a raiz inteira como unidade. `val bytes = @::as_bytes("ação")` empresta bytes de str, `@::length(bytes)` vale 6 e `@::octet(bytes,0)` vale 97. O acesso verifica limites. Uma String dinâmica não origina Bytes.

## Canais e tarefas

O canal tem um único produtor e consumidor no fio principal e transporta i32. O pool executa operações de CPU com escalares copiados. Os workers retiram tarefas sob o mutex do pool, calculam fora dele e publicam o valor sob o mesmo mutex. A retirada do resultado segue a ordem de submissão, mesmo quando outra tarefa termina primeiro. A fila cheia faz `@::send` e `@::spawn` devolverem false.

- `@::try_pool(n)` resulta em `Ok(n)` ou erro. O pool é fixo entre 1 e 64 threads. Falha parcial pode deixar workers já iniciados até o desligamento.
- `@::receive(ch,ms)` devolve `Result<i32,i32>`. Use -1 para aguardar a cabeça, 0 para consultar ou milissegundos positivos para esperar até o prazo medido por CLOCK_REALTIME. Ajustes do relógio podem alterar essa espera. Se não houver itens, o erro é imediato em todos os modos.
- `@::cancel(ch)` devolve a quantidade retirada da fila de trabalho. Não interrompe o cálculo em curso. Cada posição cancelada permanece no canal até ser consumida. Use receive para drená-la. O destrutor aguarda as tarefas pendentes. [Exemplo com dois canais](tests/cancel.bfster).

| Código | Significado |
|---|---|
| 20 | Nenhum item pendente |
| 21 | Prazo expirado ou item ainda indisponível na consulta. A cabeça permanece na fila. |
| 22 | Item cancelado e consumido |
| 23 | Prazo abaixo de -1 |
| 24 | Tamanho incompatível ou fora do limite |
| 25 | Não foi possível criar uma thread |
| 26 | Falha de relógio ou espera |

## Projetos e editor

O projeto usa `src/main.bfster` por convenção. O manifesto de dependências locais e as versões fixadas ocupam o mesmo arquivo `bfster.lock`. Objeto JSON por nome, campos `path` em relação ao diretório do lockfile ou caminho absoluto e `sha256` hexadecimal do conteúdo. A resolução procura o primeiro lockfile a partir da pasta de entrada em direção à raiz. As dependências de um pacote usam `pkg` ou `std`. Os módulos externos exportam funções. O LSP resolve importações no disco e permite ir à definição em um módulo, inclusive em caminhos com espaços e acentos.

```sh
printf 'fn answer():i32{ret 42}\n' > helper.bfster
./bfup run pkg add helper helper.bfster
./bfup run pkg verify
./bfup run pkg vendor offline
printf 'use pkg::helper\nfn main(){@::out(helper::answer())}\n' > offline/main.bfster
./bfup run build offline/main.bfster --incremental --release
```

O diretório de destino deve ser novo. O comando valida as cópias e cria um lockfile com caminhos relativos. O projeto original não muda. A integridade depende da confiança no lockfile inicial. Em Linux, imports canônicos no início do arquivo permitem evitar a análise completa quando o conteúdo da árvore, a ferramenta e o executável local continuam iguais. Outras formas seguem pelo cache de C emitido. Uma edição alcançável ainda pode recompilar a unidade inteira. Em caso de alteração de headers do sistema, linker ou configuração externa não rastreada, recompile sem `--incremental`. A cache é local, descartável e pressupõe diretório confiável.

## Compatibilidade e verificação

- Fontes existentes continuam usando os intrínsecos anteriores. O limite conservador do lexer agora é 357.913.940 bytes de fonte. Inteiros assinados têm overflow verificado. O produto f64 preserva a ordem de redução e o driver desativa contração. Reprocessamentos externos do C devem usar `-ffp-contract=off`.
- Antes da 1.0, mudanças incompatíveis de sintaxe, códigos de erro e formatos persistentes devem entrar no histórico com exemplo de migração. A meta é manter o recurso anterior por pelo menos uma versão de aviso quando possível. Correções de segurança podem antecipar a remoção. Descarte caches entre versões e recompile as bibliotecas. Não há promessa de ABI binária entre versões.
- `bfup rollback` verifica a versão anteriormente ativa e instalada antes de reativá-la. Cada nova troca bem-sucedida atualiza a anterior. Se não existir histórico, instale outra versão do catálogo. O gerenciador não desfaz alterações de código, arquivos ou lockfiles.
- Os pacotes possuem checksums e um manifesto externo com hashes de entradas, dependências do Cargo e versões das ferramentas. O script de [procedência](scripts/provenance.py) usa [OpenSSL pkeyutl](https://docs.openssl.org/3.5/man1/openssl-pkeyutl/). Sem BF_SIGNING_KEY a chave é temporária e a assinatura serve para testar o processo local. Para autenticar o publicador é preciso uma chave pública confiável obtida por canal independente.

Para reproduzir a validação de desenvolvimento use o repositório completo e [os comandos de teste](VALIDATION13.md). A validação nativa local cobre Linux x86-64. A execução por Wine e a emulação AArch64 com QEMU têm escopos separados. O [ThreadSanitizer](https://clang.llvm.org/docs/ThreadSanitizer.html) observa as execuções realizadas. Corridas em outros caminhos continuam possíveis.
