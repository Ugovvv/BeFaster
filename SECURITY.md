# Segurança durante o desenvolvimento

A linguagem está em desenvolvimento na série 0.x. Use fontes e ferramentas de compilação confiáveis. `run`, `bench`, `test` e os comandos de execução da extensão iniciam processos nativos com as permissões do usuário. Não existe sandbox. A extensão exige workspace confiável. `CC` e `befaster.compilerPath` devem apontar para executáveis confiáveis.

`validate --native` e `validate --x64` compilam e executam binários com as permissões do usuário. O diretório temporário, o limite de saída e o tempo por execução não isolam o programa. Use apenas fontes, dependências e ferramentas confiáveis. O limite `--steps` vale para o MIR. Os processos de compilação e montagem não têm limite de tempo imposto pelo validador.

Para comunicar uma falha, encaminhe de forma privada ao mantenedor um exemplo mínimo sem credenciais nem dados pessoais, a versão de bfster, o alvo e o resultado observado. O [repositório é público](https://github.com/Ugovvv/BeFaster). Evite incluir detalhes sensíveis em issues públicas. Se a aba Security oferecer reporte privado, use esse canal.

O cache opcional de `build --incremental` fica em `.bfster/<perfil>/.cache` e contém C gerado, opções, caminhos de busca e cópia do binário. Trate-o como artefato privado do projeto. Use apenas diretórios confiáveis. O cache não autentica conteúdo. Depois de mudar cabeçalhos, bibliotecas, wrappers ou componentes do sistema, execute um build normal e remova o cache antigo antes de voltar ao modo incremental. `run`, `test` e `bench` sempre compilam em diretório temporário próprio.

Na beta3, `--units` também armazena objetos no cache privado do usuário. Trate o diretório e os wrappers do compilador como confiáveis. A detecção de corrupção não autentica os dados. `check --no-files` analisa chamadas alcançáveis a primitivas conhecidas. O processo compilado continua com as permissões do usuário.

O modo `--cache` guarda literais, símbolos e dados de análise no diretório privado `bfster-analysis-v1` do usuário em Linux. Apenas o próprio usuário deve poder escrever nesse local. O checksum detecta corrupção acidental. Ele não autentica a origem. O modo `--x64` usa os programas `as` e `ld` do PATH e gera um ELF estático que faz chamadas de sistema diretamente. As mesmas regras de confiança se aplicam a esse binário.
