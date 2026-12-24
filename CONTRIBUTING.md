# Desenvolvimento

Use Rust estável com rustfmt e Clippy, GCC e Clang. O teste de sanitizadores exige o runtime do Clang. Para o editor, instale Node 22 e VS Code. Os arquivos de lock fazem parte do projeto.

```sh
cargo fmt --check
cargo clippy --locked --all-targets -- -D warnings
CC=gcc cargo test --locked
CC=clang cargo test --locked
cargo build --release --locked
cargo test --release --locked
bash tests/sanitize.sh
python3 tests/ownership_trace.py
python3 tests/gc_model.py
target/release/bfster test examples --release
target/release/bfster test --release
cd editors/vscode
npm ci
npm test
npm run package
```

O teste de editor cria um projeto temporário e inicia uma janela isolada do VS Code em sessão gráfica. Ajuste `VSCODE_BIN` para o binário Electron do VS Code se o caminho diferir de `/usr/share/code/code`. O teste valida diagnósticos, correção, definição, hover, renomeação e operações da CLI. O workflow de CI cobre o compilador, sanitizadores e empacotamento. A janela real é testada localmente.

Inclua um caso aceito e um rejeitado ao mudar o frontend. Compare ambos os perfis para mudanças no backend. Preserve resultados brutos em análises de desempenho. Atualize especificação, decisões relevantes e WORKLOG. Ao atualizar dependências do cliente LSP, confira os avisos de licença no pacote.

Mantenha as discussões técnicas respeitosas. Critique código com exemplos reproduzíveis. Evite ataques pessoais, assédio ou publicação de dados de terceiros.
