#include <stdio.h>
#include <string.h>
#include <stdlib.h>
#include <windows.h>

#define MAXTAREFA 10

typedef struct
{
    int codigo;
    char nome[50];
    char desc[100];
    int prioridade;
    int status;
} TipoTarefa;

void salvaTarefa(TipoTarefa tarefa[], int posicao)
{
    FILE *arquivo = fopen("tarefa.txt", "w");
    if (arquivo == NULL)
    {
        printf("Erro ao abrir o arquivo!");
        return;
    }

    for (int i = 0; i < posicao; i++)
    {
        fprintf(arquivo, "%d\n", tarefa[i].codigo);
        fprintf(arquivo, "%s\n", tarefa[i].nome);
        fprintf(arquivo, "%s\n", tarefa[i].desc);
        fprintf(arquivo, "%d\n", tarefa[i].prioridade);
        fprintf(arquivo, "%d\n", tarefa[i].status);
    }
    fclose(arquivo);
}

int carregarTarefa(TipoTarefa tarefa[], int posicao)
{
    FILE *arquivo = fopen("tarefa.txt", "r");

    if (arquivo == NULL)
    {
        return 0;
    }

    while (posicao < MAXTAREFA &&
           fscanf(arquivo, "%d", &tarefa[posicao].codigo) ==
               1)
    {
        fscanf(arquivo, " %49[^\n]",
               tarefa[posicao].nome);
        fscanf(arquivo,  " %99[^\n]",
               tarefa[posicao].desc);
        fscanf(arquivo, "%d",
               &tarefa[posicao].prioridade);
        fscanf(arquivo, "%d",
               &tarefa[posicao].status);

        posicao++;
    }
    fclose(arquivo);
    return posicao;
}

int mostrarMenu()
{
    int opcao;
    char entrada[50];
    char lixo;
    int valido;

    do
    {
        printf(
            "==================================================="
            "\n   :::: SISTEMA DE GERENCIAMENTO DE TAREFAS ::::"
            "\n==================================================="
            "\n1-Cadastrar tarefa"
            "\n2-Listar tarefas"
            "\n3-Buscar tarefa"
            "\n4-Concluir tarefa"
            "\n5-Exibir estatísticas"
            "\n6-Excluir tarefa"
            "\n7-Sair do programa"
            "\nInforme sua opção: ");
        fgets(entrada, sizeof(entrada), stdin);
        if (entrada[0] == '\n')
        {
            printf("Não é permitido deixar o campo em branco!\n");
            valido = 0;
        }
        else if (sscanf(entrada, "%d %c", &opcao, &lixo) != 1)
        {
            printf("Entrada inválida!\n");
            valido = 0;
        }
        else
        {
            valido = 1;
        }
    } while (valido == 0);
    return opcao;
}

void mostrarTarefa(TipoTarefa tarefa)
{
    printf(
        "\nCódigo: %d"
        "\nNome: %s"
        "\nDescrição: %s",
        tarefa.codigo, tarefa.nome, tarefa.desc);

    printf("\nPrioridade: %s",
           tarefa.prioridade == 1 ? "baixa" : tarefa.prioridade == 2 ? "media"
                                          : tarefa.prioridade == 3   ? "alta"
                                                                     : "inválida!");

    printf("\nStatus: %s\n",
           tarefa.status == 1 ? "pendente\n" : tarefa.status == 2 ? "concluída\n"
                                                                  : "inválida!");
}

int cadastrarTarefa(TipoTarefa tarefa[], int posicao)
{
    char entrada[50];
    char lixo;
    int valido = 1; // flag

    printf("\n===================\n"
           "CADASTRAR TAREFA\n"
           "===================\n");
    do
    {
        valido = 1;
        printf("Informe o código da tarefa: ");
        fgets(entrada, sizeof(entrada), stdin);
        if (entrada[0] == '\n')
        {
            printf("Não é permitido deixar o campo em branco!\n");
            valido = 0;
        }

        else if (sscanf(entrada, "%d %c", &tarefa[posicao].codigo, &lixo) != 1)
        {
            printf("Entrada inválida!\n");
            valido = 0;
        }
        else
        {
            for (int i = 0; i < posicao; i++)
            {
                if (tarefa[posicao].codigo == tarefa[i].codigo)
                {
                    printf("\nCódigo inválido! Já existe uma tarefa com o mesmo código.\n");
                    valido = 0;
                }
            }
            if (tarefa[posicao].codigo < 0)
            {
                printf("Não é permitido códigos com números negativos!\n");
                valido = 0;
            }
        }
    } while (valido == 0);

    do
    {
        printf("Informe o nome da tarefa: ");
        fgets(tarefa[posicao].nome, sizeof(tarefa[posicao].nome), stdin);
        tarefa[posicao].nome[strcspn(tarefa[posicao].nome, "\n")] = '\0';

        if (strlen(tarefa[posicao].nome) == 0)
        {
            printf("Não é permitido deixar o campo em branco!\n");
        }
    } while (strlen(tarefa[posicao].nome) == 0);

    do
    {
        printf("Informe a descrição da tarefa: ");
        fgets(tarefa[posicao].desc, sizeof(tarefa[posicao].desc), stdin);
        tarefa[posicao].desc[strcspn(tarefa[posicao].desc, "\n")] = '\0';

        if (strlen(tarefa[posicao].desc) == 0)
        {
            printf("Não é permitido deixar o campo em branco!\n");
        }
    } while (strlen(tarefa[posicao].desc) == 0);

    // FINALIZADO
    do
    {
        valido = 1;
        printf("Informe a prioridade (1-Baixa, 2-Média, 3-Alta): ");
        fgets(entrada, sizeof(entrada), stdin);
        if (entrada[0] == '\n')
        {
            printf("Não é permitido deixar o campo em branco!\n");
            valido = 0;
        }

        else if (sscanf(entrada, "%d %c", &tarefa[posicao].prioridade, &lixo) != 1)
        {
            printf("Entrada inválida!\n");
            valido = 0;
        }
        else
        {
            if (tarefa[posicao].prioridade < 1 || tarefa[posicao].prioridade > 3)
            {
                printf("Prioridade inválida! Digite 1, 2 ou 3.\n");
                valido = 0;
            }
        }
    } while (valido == 0);

    tarefa[posicao].status = 1;

    return 1;
}

int buscarTarefa(TipoTarefa tarefa[], int posicao, int codigoBuscado)
{
    for (int i = 0; i < posicao; i++)
    {
        if (tarefa[i].codigo == codigoBuscado)
        {
            return i;
        }
    }
    return -1;
}

void concluirTarefa(TipoTarefa tarefa[], int posicao)
{
    int codigoBuscado, mudar;
    char entrada[50];
    char lixo;
    int valido;

    do
    {
        valido = 1;
        printf("Informe o código da tarefa que deseja concluir: ");
        fgets(entrada, sizeof(entrada), stdin);
        if (entrada[0] == '\n')
        {
            printf("Não é permitido deixar o campo em branco!\n");
            valido = 0;
        }

        else if (sscanf(entrada, "%d %c", &codigoBuscado, &lixo) != 1)
        {
            printf("Entrada inválida!\n");
            valido = 0;
        }
    } while (valido == 0);

    int indice = buscarTarefa(tarefa, posicao, codigoBuscado);
    if (indice == -1)
    {
        printf("\nTarefa não encontrada!\n");
        return;
    }

    if (tarefa[indice].status != 2)
    {
        mostrarTarefa(tarefa[indice]);

        do
        {
            valido = 1;
            printf("Certeza que deseja mudar o status da tarefa? Digite 1 para sim ou 2 para não: ");
            fgets(entrada, sizeof(entrada), stdin);
            if (entrada[0] == '\n')
            {
                printf("Não é permitido deixar o campo em branco!\n");
                valido = 0;
            }

            else if (sscanf(entrada, "%d %c", &mudar, &lixo) != 1)
            {
                printf("Entrada inválida!\n");
                valido = 0;
            }
            else
            {
                if (mudar == 1)
                {
                    tarefa[indice].status = 2;
                    printf("\nTarefa concluída com sucesso!\n");
                    valido = 1;
                }
                else if (mudar == 2)
                {
                    printf("\nOperação cancelada!\n");
                    valido = 1;
                }
                else
                {
                    printf("\nInforme 1 ou 2: ");
                    valido = 0;
                }
            }
        } while (valido == 0);
    }
    else
    {
        printf("\nA tarefa \"%s\" já está concluída!\n", tarefa[indice].nome);
    }
}

void estatisticas(TipoTarefa tarefa[], int posicao)
{
    int pendente = 0, concluido = 0, alta = 0;

    for (int i = 0; i < posicao; i++)
    {
        if (tarefa[i].status != 2)
            pendente++;
        else
            concluido++;

        if (tarefa[i].prioridade == 3)
            alta++;
    }

    printf("\n::: ESTATÍSTICAS :::\n");
    printf("\nTotal de tarefas cadastradas: %d", posicao);
    printf("\nTotal de tarefas pendentes: %d", pendente);
    printf("\nTotal de tarefas concluídas: %d", concluido);
    printf("\nTotal de tarefas com prioridade alta: %d\n", alta);
}

void excluirTarefa(TipoTarefa tarefa[], int *posicao)
{ // usa um ponteiro para alterar o vetor diretamente
    int codigoBuscado;
    char entrada[50];
    char lixo;
    int valido;
    int pos;

    do
    {
        valido = 1;
        printf("\nInforme o código da tarefa que deseja excluir: ");
        fgets(entrada, sizeof(entrada), stdin);
        if (entrada[0] == '\n')
        {
            printf("Não é permitido deixar o campo em branco!\n");
            valido = 0;
        }

        else if (sscanf(entrada, "%d %c", &codigoBuscado, &lixo) != 1)
        {
            printf("Entrada inválida!\n");
            valido = 0;
        }
    } while (valido == 0);

    pos = buscarTarefa(tarefa, *posicao, codigoBuscado);
    if (pos == -1)
    {
        printf("Tarefa com código %d nao encontrada.\n", codigoBuscado);
        return;
    }

    //  Desloca as structs seguintes para a esquerda
    for (int i = pos; i < *posicao - 1; i++)
    {
        tarefa[i] = tarefa[i + 1];
    }

    //  Diminui o contador lógico
    (*posicao)--;
    printf("Tarefa excluida com sucesso.\n");
}

int main()
{
    SetConsoleOutputCP(CP_UTF8);
    SetConsoleCP(CP_UTF8);

    int opcao;
    int posicao = 0;
    int codigoBuscado;
    char entrada[50];
    char lixo;
    int valido;

    TipoTarefa tarefa[MAXTAREFA];
    posicao = carregarTarefa(tarefa, posicao);

    do
    {
        opcao = mostrarMenu();
        switch (opcao)
        {

        case 1:
            if (posicao >= MAXTAREFA)
            {
                printf("\nLimite de tarefas atingido!\n");
            }
            else
            {
                if (cadastrarTarefa(tarefa, posicao) == 1)
                {
                    posicao++;
                }
            }
            salvaTarefa(tarefa, posicao);
            system("pause");
            system("cls");
            break;

        case 2:
            if (posicao == 0)
            {
                printf("\nNenhuma tarefa cadastrada!\n");
            }
            else
            {
                printf("===================\n"
                       "TAREFAS CADASTRADAS\n"
                       "===================\n");
                for (int i = 0; i < posicao; i++)
                {
                    mostrarTarefa(tarefa[i]);
                }
            }

            system("pause");
            system("cls");
            break;

        case 3:
            if (posicao == 0)
            {
                printf("\nNenhuma tarefa cadastrada!\n");
            }
            else
            {
                do
                {
                    valido = 1;
                    printf("Informe o código da tarefa: ");
                    fgets(entrada, sizeof(entrada), stdin);
                    if (entrada[0] == '\n')
                    {
                        printf("Não é permitido deixar o campo em branco!\n");
                        valido = 0;
                    }

                    else if (sscanf(entrada, "%d %c", &codigoBuscado, &lixo) != 1)
                    {
                        printf("Entrada inválida!\n");
                        valido = 0;
                    }
                    else
                    {
                        int indice = buscarTarefa(tarefa, posicao, codigoBuscado);

                        if (indice != -1)
                        {
                            printf("\n::: TAREFA ENCONTRADA :::");
                            mostrarTarefa(tarefa[indice]);
                        }
                        else
                        {
                            printf("\nTarefa com código %d não encontrada!\n", codigoBuscado);
                        }
                    }
                } while (valido == 0);
            }
            system("pause");
            system("cls");
            break;

        case 4:
            if (posicao == 0)
            {
                printf("\nNenhuma tarefa cadastrada!\n");
            }
            else
            {
                concluirTarefa(tarefa, posicao);
            }
            salvaTarefa(tarefa, posicao);

            system("pause");
            system("cls");
            break;

        case 5:
            if (posicao == 0)
            {
                printf("\nNenhuma tarefa cadastrada!\n");
            }
            else
            {
                estatisticas(tarefa, posicao);
            }
            system("pause");
            system("cls");
            break;

        case 6:
            if (posicao == 0)
            {
                printf("\nNenhuma tarefa cadastrada!\n");
            }
            else
            {
                excluirTarefa(tarefa, &posicao);
            }
            salvaTarefa(tarefa, posicao);
            system("pause");
            system("cls");
            break;

        case 7:
            printf("\nEncerrando sistema...\n");
            break;

        default:
            printf("\nOpção inválida!\n");
            system("pause");
            system("cls");
            break;
        }

    } while (opcao != 7);
    return 0;
}
