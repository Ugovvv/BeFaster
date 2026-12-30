# BeFaster para VS Code

Abra uma pasta confiável com um arquivo `.bfster`. Configure `befaster.compilerPath` com o caminho absoluto de `bfster` se necessário. Recarregue a janela após trocar de versão.

A extensão oferece diagnósticos, conclusão, definição, referências, hover, formatação e F2 para renomear símbolos locais. A paleta BeFaster permite verificar, compilar, executar, testar, mostrar a MIR, expandir Push, medir memória ou cronometrar em release. Os comandos salvam o arquivo ativo antes da execução. Veja o canal de saída BeFaster. O benchmark roda o executável nativo 23 vezes, incluindo dois aquecimentos.

Use `pushelse`, `pushelif`, `write`, `usestd`, `vec`, `slice`, `adopt` e `parcount` nos snippets. `Mostrar expansão do Push` imprime BeFaster com os ramos explícitos.

O ícone da extensão adapta o emblema fornecido em BeFaster.png. O arquivo `icons/bfster.svg` incorpora BfsterIcon.png, preservando o PNG fornecido. Para [Material Icon Theme](https://github.com/material-extensions/vscode-material-icon-theme#custom-icon-associations), copie o SVG para `$HOME/.vscode/extensions/icons/bfster.svg` e acrescente esta associação às configurações de usuário. Mescle com outras associações que já existirem.

```json
"material-icon-theme.files.associations": {
    "*.bfster": "../../icons/bfster"
}
```

