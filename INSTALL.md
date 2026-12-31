# Instalação da BeFaster 0.1.4-beta3

Na árvore em desenvolvimento, `cargo build --release --locked` gera a beta3.1. Os ZIPs, o catálogo e os procedimentos abaixo continuam relativos à beta3. Para conferir esses arquivos, use `python3 scripts/verify_bundles.py --revision 9c05b6d`. Para recriá-los, use a revisão correspondente em uma árvore separada.

Extraia o ZIP inteiro. Mantenha `releases` ao lado do gerenciador. O `bfup` é um programa de terminal para x86-64. Não altera o PATH ou a instalação de `bfster` já existente. O comando `install` sem versão escolhe a versão deste pacote, inclusive se for beta.

O arquivo opcional `befaster-0.1.4-beta3.vsix` contém a extensão para VS Code. Para instalá-la no editor, escolha “Install from VSIX” no menu das extensões e selecione esse arquivo. O VSIX usa a versão numérica 0.1.4 com a marca de pré-lançamento. O [guia da beta3](BETA14_3_CLOSE.md) inclui exemplos e a reprodução do compilador mínimo a partir de C.

## Linux

Use Linux x86-64 com glibc 2.39 ou posterior para os binários locais (maior versão de símbolo requerida pelo bfster). Para gerar executáveis, tenha GCC ou Clang instalado. Na pasta extraída, rode

```sh
chmod +x bfup
./bfup list
./bfup install
./bfup run version
./bfup run doctor
./bfup run run examples/telemetry.bfster --release
./bfup run run tests/regions.bfster --release --no-gc
./bfup verify
./bfup path
```

O primeiro `run` encaminha os argumentos ao compilador. Para evitar a repetição, use `"$(./bfup path)" run examples/telemetry.bfster`. Se a 0.1.3 aparecer em `list`, use `./bfup install 0.1.3` e depois `./bfup rollback` para voltar à beta3. O comando `use` exige uma versão já instalada.

Com GNU as e ld no Linux x86-64, experimente `./bfup run run examples/sieve.bfster --x64 --release -- 1000000`. Para comparar o MIR com os dois backends, use `./bfup run validate examples/sieve.bfster --range 0 5 --native --x64`. Os modos nativos executam o programa. Use apenas fontes e ferramentas confiáveis.

## Windows

Em PowerShell, na pasta extraída, rode

```powershell
.\bfup.exe list
.\bfup.exe install
.\bfup.exe verify
.\bfup.exe run version
.\bfup.exe run check examples/telemetry.bfster
.\bfup.exe run doctor
& (.\bfup.exe path) run examples/telemetry.bfster --release
```

A validação de Windows usa GNU x86-64. `check` e `std` funcionam sem GCC. Para compilar, instale MinGW-w64 x86-64 com `gcc.exe` no PATH. Para paralelismo, use uma distribuição com winpthreads. `CC` pode indicar o caminho do compilador sem argumentos. A validação Windows desta entrega foi feita via Wine e compilação cruzada em Linux. Falta validar toda a cadeia em Windows nativo.

## Versões, integridade e distribuição

- `rollback` reativa a última versão instalada que estava ativa, após conferir seu hash. Veja [procedência e limitações](RELEASE13.md).
- `list` mostra as versões conhecidas para o sistema. `fetch V` baixa e confere a versão sem alterar a seleção. `install V` copia ou baixa V e a ativa. `use V` seleciona uma versão instalada. `verify`, `path` e `run` conferem o SHA-256 da versão ativa. Use o caminho retornado por `path` em `befaster.compilerPath` no editor. Ao trocar de versão, atualize esse caminho.
- A pasta `BFUP_HOME` é opcional. O padrão é `.befaster` dentro da pasta pessoal (no Windows, `%USERPROFILE%\.befaster`). O arquivo `current` indica a versão em `versions/V/`. Para desinstalar, selecione outra versão e remova apenas o diretório da antiga.
- `BFUP_SOURCE` aceita um diretório de releases ou uma URL HTTPS que aponte para sua raiz. O caminho acrescentado é `V/bfster-linux-x86_64` ou `V/bfster-windows-x86_64.exe`. Para HTTPS tenha `curl` ou `curl.exe` no PATH. Não há servidor público configurado. Distribua o conteúdo de `target/dist/releases/` sem renomeá-lo.
- O gerenciador traz os hashes de `releases.json` incorporados na compilação. Um espelho não pode acrescentar versões por conta própria. Obtenha um gerenciador novo de fonte confiável para atualizar o catálogo. O hash verifica integridade e não autentica a origem do próprio gerenciador. Os arquivos `.sha256` externos acompanham os ZIPs e os gerenciadores avulsos.
- Para reproduzir no projeto Linux com Rust, Cargo, GCC e `x86_64-w64-mingw32-gcc`, adicione o alvo com `rustup target add x86_64-pc-windows-gnu` e execute `python3 scripts/distribute.py target/previous/bfster`. Esse argumento opcional deve ser uma cópia confiável do binário Linux estável 0.1.1. Sem ele a 0.1.1 fica fora do catálogo. O script conserva os executáveis anteriores catalogados, incluindo a beta2, encontrados em target/dist/releases se seus hashes corresponderem aos de releases.json. O script regrava `releases.json` e empacota em `target/dist`. Execute `python3 scripts/test_bfup.py` para testar instalações, troca quando disponível, adulteração e HTTPS local com OpenSSL e curl.
