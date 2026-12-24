# 001 — Fundação, 2026-12-22

**Aceita para 0.1.** Rust permite modelar AST e HIR com enums, usar ferramentas de teste integradas e evitar gerenciamento manual de memória no frontend. O custo inclui a compilação inicial das dependências. A CLI usa apenas duas dependências diretas, JSON e arquivos temporários.

**Backend.** Para a primeira entrega, C gerado é inspecionável, funciona com os dois toolchains locais e delega ABI, objetos e linkedição ao sistema. Os [builtins de overflow do GCC](https://gcc.gnu.org/onlinedocs/gcc/Integer-Overflow-Builtins.html) dão uma maneira de verificar inteiros sem executar antes uma operação assinada fora da faixa. O custo é um processo por compilação, dependência de extensões e perda de informações de alto nível. [LLVM IR](https://llvm.org/docs/LangRef.html) daria controle direto de metadados, vetorização e depuração. [Cranelift](https://cranelift.dev/) é candidato para geração rápida integrada. Um emissor próprio exigiria manter ABI, seleção de instruções, registradores e formatos de objeto. Reavaliar com medições de build em projetos maiores.

**Sintaxe.** Os documentos de origem mostram dois estilos. A normalização de layout mantém uma gramática de blocos. A assinatura mantém dois-pontos antes do tipo de retorno. Push começa com uma expansão fechada que não cria nomes. A restrição mantém rastreabilidade sem exigir um sistema completo de macros.

**Editor.** O [cliente LSP do VS Code](https://code.visualstudio.com/api/language-extensions/language-server-extension-guide) reutiliza o mesmo analisador via stdio. [Testes no host de extensões](https://code.visualstudio.com/api/working-with-extensions/testing-extension) cobrem operações que um teste de manifesto não exercita.

**Distribuição.** Adotamos a [licença MIT](https://opensource.org/license/mit) pela simplicidade de redistribuição do compilador e do runtime. Os avisos das dependências empacotadas ficam no VSIX. A escolha pode ser revista antes de uma publicação externa.
