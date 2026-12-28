
## Histórico de versões

### Versão 1 — Implementação inicial

- Criação da estrutura `TipoTarefa` e do vetor de tarefas;
- Menu interativo no terminal;
- Cadastro com verificação de código duplicado e rejeição de códigos negativos;
- Validação da faixa de prioridade e status inicial pendente;
- Listagem e busca por código;
- Conclusão com confirmação e verificação do status;
- Estatísticas e exclusão por deslocamento dos elementos do vetor;
- Uso de ponteiro para atualizar o contador na exclusão.

### Versão 2 — Refatoração da busca e das operações

- Alteração de `buscarTarefa()` para retornar o índice encontrado ou `-1`, em vez de exibir diretamente a tarefa;
- Reutilização da busca na conclusão e na exclusão;
- Tratamento explícito de tarefa não encontrada na busca pelo menu;
- Correção do limite da busca para percorrer apenas as posições cadastradas;
- Confirmação de conclusão com repetição para opções diferentes de 1 e 2;
- Simplificação das estatísticas, com contagem de status e prioridade em um único laço;
- Simplificação da verificação de cadastro e mensagem para opção inválida no menu.

### Versão 3 — Validação de entradas

- Substituição de leituras numéricas com `scanf()` por `fgets()` e `sscanf()` nos pontos de entrada do usuário;
- Verificação de campos em branco e de entradas numéricas inválidas;
- Validação de código, nome, descrição e prioridade no cadastro;
- Validação do código nas operações de busca, conclusão e exclusão;
- Validação da confirmação de conclusão;
- Uso de uma variável de controle para repetir entradas inválidas.

### Versão 4 — Persistência em arquivos

- Implementação de `salvaTarefa()` para gravar as tarefas em `tarefa.txt`;
- Implementação de `carregarTarefa()` para recuperar os dados ao iniciar o programa;
- Salvamento após cadastro, conclusão e exclusão;
- Manutenção dos dados entre execuções do programa.

A validação da leitura do arquivo e o tratamento de arquivos incompletos são melhorias a verificar nesta etapa.


## Melhorias futuras

- Validar o retorno das operações de leitura e escrita em arquivos;
- Tratar arquivos vazios, incompletos ou com dados inválidos;
- Garantir o limite do vetor durante o carregamento;
- Reduzir a repetição das rotinas de validação;
- Separar o código em arquivos `.c` e `.h`;
- Melhorar a portabilidade e a documentação das funções.
