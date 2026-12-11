import java.util.Scanner;

public class miniRPG {
    public static void main(String[] args) {
        
        Scanner teclado = new Scanner(System.in);

    int monstro = 100;
    int jogador = 100;
    int i = 1;

    do{

        System.out.printf("----- TURNO %dº -----", i);

        System.out.println("\n\n::: SUA VEZ :::");

        System.out.println("Aperte qualquer tecla para girar o dado ");
        teclado.nextLine();

        int dado = (int) (1 + Math.random()* 20);        

        System.out.print("Você tirou: "+ dado + "\n");

        if(dado == 20){
            monstro -= 35;
            System.out.println("ACERTO CRITICO!\n -35 HP");
        }else if(dado >= 16){
            monstro -= 15;
            System.out.println("Acerto básico\n -15 HP");
        }else if(dado >= 12){
            monstro -= 10;
            System.out.println("Acerto fraco\n -10 HP");
        }else if(dado > 1){
            System.out.println("Errou o ataque\n -0 HP");
        }else{
            jogador -= 50;
            System.out.println("DESASTRE! O MONSTRO REVIDOU!!!\n - 50 HP");
        }

        if(monstro <= 0){
            System.out.println("\nPARABENS VOCÊ DERROTOU O MONSTRO!!! :]");
            break;
        }
         if(jogador <= 0){
            System.out.println("VOCÊ MORREU! GAME OVER :(");
            break;
        }

        System.out.println("\n\n::: VEZ DO MONSTRO :::");

        teclado.nextLine();

        int dado2 = (int) (1 + Math.random()* 20);
        System.out.println("O monstro tirou: "+ dado2);

        if(dado2 == 20){
            jogador -= 35;
            System.out.println("ACERTO CRITICO!\n -35 HP");
        }else if(dado2 >= 16){
            jogador -= 15;
            System.out.println("Acerto básico\n -15 HP");
        }else if(dado2 >= 12){
            jogador -= 10;
            System.out.println("Acerto fraco\n -10 HP");
        }else if(dado2 > 1){
            System.out.println("Errou o ataque\n -0 HP");
        }else{
            monstro -= 50;
            System.out.println("O MONSTRO ERROU O ATAQUE E SE MACHUCOU!");
        }

        if(monstro <= 0){
            System.out.println("O MONSTRO FOI DERROTADO! :]");
            break;
        }

        if(jogador <= 0){
            System.out.println("VOCÊ MORREU! GAME OVER :(");
            break;
        }

        System.out.println("\n======================");
        System.out.println("Vida do monstro: "+ monstro);
        System.out.println("Vida do jogador: "+ jogador);
        System.out.println("======================");

        teclado.nextLine();
        i++;

    }while(monstro > 0 && jogador > 0);
    teclado.close();

    }
}

