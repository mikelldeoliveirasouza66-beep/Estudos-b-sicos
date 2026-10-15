#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <locale.h>

int mostrarMenu(){
	
	int opcao;
	printf("====================\n"
		"    CALCULADORA\n"
		"====================\n\n"
		"1-Adição\n"
		"2-Subtração\n"
		"3-Multiplicação\n"
		"4-Divisão\n"
		"5-Sair\n"
		"Escolha: ");
		scanf("%d", &opcao);
		
	return opcao;
}

float pedirNumero(char string[]){
	float numero;
	printf("Informe o %s numero: ", string);
	scanf("%f", &numero);
	return numero;
}

void somar(float n1, float n2){
	printf("%.2f + %.2f = %.2f\n", n1, n2, n1 + n2);
}

void subtrair(float n1, float n2){
	printf("%.2f - %.2f = %.2f\n", n1, n2, n1 - n2);
}

void multiplicar(float n1, float n2){
	printf("%.2f x  %.2f = %.2f\n", n1, n2, n1 * n2);
}

void dividir(float n1, float n2){
	if(n2 == 0){
		printf("\nÉ impossivel fazer divisão por zero!\n");
	}else{
		printf("%.2f /  %.2f = %.2f\n", n1, n2, n1 / n2);
	}
}

int main(int argc, char *argv[]) {
	
	setlocale(LC_ALL, "Portuguese");
	
	float n1, n2;
	int opcao;
	
	
	do{
		system("cls");
		opcao = mostrarMenu();
		getchar();
	
		if(opcao >= 1 && opcao <= 4){
			n1 = pedirNumero("primeiro");
			n2 = pedirNumero("segundo");
		}
	
		switch(opcao){
			case 1:
				somar(n1, n2);
	            system("pause");
			break;
			
			case 2:
				subtrair(n1, n2);
				system("pause");
			break;
				
			case 3:
				multiplicar(n1, n2);
				system("pause");
				system("cls");
			break;
			
			case 4:
				dividir(n1, n2);
				system("pause");
				system("cls");	
			break;
			
			case 5:
				printf("\nEncerrando programa...");
			break;
			
			default:
				printf("\nOpção inválida!! Tente novamente!!\n");
	            system("pause");
			break;
		}
	}while(opcao != 5);
	
	return 0;
}
