# Segurança durante o desenvolvimento

A linguagem está em desenvolvimento na série 0.x. Use fontes e ferramentas de compilação confiáveis. `run`, `bench`, `test` e os comandos de execução da extensão iniciam processos nativos com as permissões do usuário. Não existe sandbox. A extensão exige workspace confiável. `CC` e `befaster.compilerPath` devem apontar para executáveis confiáveis.

Para comunicar uma falha, encaminhe de forma privada ao mantenedor um exemplo mínimo sem credenciais nem dados pessoais, a versão de bfster, o alvo e o resultado observado. Em um futuro repositório público, habilitar canal privado de reporte antes da distribuição. Não há canal público configurado neste repositório local.

O cache opcional de `build --incremental` fica em `.bfster/<perfil>/.cache` e contém C gerado, opções, caminhos de busca e cópia do binário. Trate-o como artefato privado do projeto. Use apenas diretórios confiáveis. O cache não autentica conteúdo. Depois de mudar cabeçalhos, bibliotecas, wrappers ou componentes do sistema, execute um build normal e remova o cache antigo antes de voltar ao modo incremental. `run`, `test` e `bench` sempre compilam em diretório temporário próprio.
