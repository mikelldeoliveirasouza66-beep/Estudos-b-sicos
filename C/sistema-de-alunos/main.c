#include <stdio.h>
#include <stdlib.h>
#include <locale.h>
#include <string.h>


#define MAXALUNO 10
#define MAXNOTAS 2

/*
=== SISTEMA DE ALUNOS ===

1 - Cadastrar aluno
2 - Listar alunos
3 - Buscar aluno
5 - Mostrar aprovados
6 - Sair
*/

typedef struct{
	char nome[30];
	int idade;
	float notas[MAXNOTAS];
	float media;
}TipoAluno;

TipoAluno aluno[MAXALUNO];

int mostrarMenu(){
	
	int opcao;
	
	printf("\n=== SISTEMA DE ALUNOS ===\n\n"
			"1 - Cadastrar aluno\n"
			"2 - Listar alunos\n"
			"3 - Buscar aluno\n"
			"4 - Mostrar aprovados\n"
			"5 - Sair\n"
			"Escolha: ");
	scanf("%d", &opcao);
	return opcao;
}

float pedirNotas(char string[]){
	float notas;
			
	printf("Informe a %s nota: ", string);
	scanf("%f", &notas);
	
	return notas;		
	}

float calcularMedia(TipoAluno aluno){
	float somarNotas = 0;
	float media;
	
	for(int i = 0; i < MAXNOTAS; i++){
			somarNotas += aluno.notas[i];	
	}
	
	media = somarNotas / MAXNOTAS;
	return media;
}


void receberDados(TipoAluno aluno[MAXALUNO], int posicao){
		
			printf("\nInforme o nome do aluno: ");
			fgets(aluno[posicao].nome, sizeof(aluno[posicao].nome), stdin);
			aluno[posicao].nome[strcspn(aluno[posicao].nome, "\n")] = '\0';
			
			printf("Informe a idade do aluno: ");
			scanf("%d", &aluno[posicao].idade);
			getchar();
					
				aluno[posicao].notas[0] = pedirNotas("primeiro");
				aluno[posicao].notas[1] = pedirNotas("segundo");
				
				aluno[posicao].media = calcularMedia(aluno[posicao]);
				
}

void mostrarDados(TipoAluno aluno[MAXALUNO], int posicao){
	
		printf("\n==== DADOS DO ALUNO ====\n\n"
			"Nome: %s\n"
			"Idade: %d\n"
			"1º nota: %.2f\n"
			"2º nota: %.2f\n"
			"Media: %.2f\n", aluno[posicao].nome, aluno[posicao].idade, aluno[posicao].notas[0], aluno[posicao].notas[1], aluno[posicao].media);
}

int buscaSequencial(TipoAluno aluno[MAXALUNO], char nomeBusca[30]){
	

	for(int i = 0; i < MAXALUNO; i++){
		if(strcmp(aluno[i].nome, nomeBusca)== 0){
			return i;
		}
	}
	return -1;
}

void calcularAprovados(TipoAluno aluno[MAXALUNO], int posicao){
	
	if(aluno[posicao].media >= 6){
		mostrarDados(aluno, posicao);
	}
}

int main(int argc, char *argv[]) {
	

	setlocale(LC_ALL, "Portuguese");
	

	int opcao;
	int posicao = 0;
	char nomeBusca[30];
	
	do{
		opcao = mostrarMenu();
		getchar();
		
		switch(opcao){
		
			case 1:
				receberDados(aluno, posicao);
				posicao++;
				system("pause");
				system("cls");
			break;
		
			case 2:
				
				if(posicao == 0){
					printf("Nenhum aluno cadastrado!!!");
				}else{
					printf("\n === ALUNOS CADASTRADOS ===\n\n");
					for(int i = 0; i < posicao; i++){
						
					mostrarDados(aluno, i);
					}
				}
					
				system("pause");
				system("cls");
			break;
			
			case 3:
				
				if(posicao == 0){
					printf("Nenhum aluno cadastrado!!!");
				}else{
				printf("Qual aluno deseja buscar? ");
				fgets(nomeBusca, sizeof(nomeBusca), stdin);
				nomeBusca[strcspn(nomeBusca, "\n")] = '\0';
				
				posicao = buscaSequencial(aluno, nomeBusca);
					
					if(posicao != -1){
						printf("\n==== DADOS DO ALUNO ====\n\n"
						"Nome: %s\n"
						"Idade: %d\n"
						"1º nota: %.2f\n"
						"2º nota: %.2f\n"
						"Media: %.2f\n", aluno[posicao].nome, aluno[posicao].idade, aluno[posicao].notas[0], aluno[posicao].notas[1], aluno[posicao].media);
					}else{
						printf("Aluno não encontrado!");
					}
				}
				system("pause");
				system("cls");
			break;
			
			case 4:
				
				if(posicao == 0){
					printf("Nenhum aluno cadastrado!!!");
				}else{
					printf("\n === ALUNOS APROVADOS ===\n\n");
					for(int i = 0; i < posicao; i++){
						
					calcularAprovados(aluno, i);
					}
				}
				
				system("pause");
				system("cls");
			break;
			
			case 5:
				
				printf("Encerrando programa...");
			break;
			
			default:
				system("cls");
				printf("\nOpção inválida! Tente novamente.\n");
		}
	}while(opcao != 5);
	
	
	return 0;
}
