import java.util.Scanner;

public class RPGv2 {

    public static Scanner scanner = new Scanner(System.in);
    public static int monstro = 100;
    public static int jogador = 100;
    public static int cura = 5;

    static int menu() {
        int opcao;

        System.out.println("\n=================================================");
        System.out.println("                  SISTEMA RPG V2");
        System.out.println("=================================================");
        System.out.println("  [1] Atacar    [2] Desviar    [3] Se Curar");
        System.out.println("-------------------------------------------------");
        System.out.print("Informe sua ação: ");
        opcao = scanner.nextInt();
        scanner.nextLine();

        return opcao;
    }

    static void jogador() {
        System.out.println("\n::: SUA VEZ :::");
        System.out.print("Aperte Enter para girar o dado...");
        scanner.nextLine();

        int dado1 = (int) (1 + Math.random() * 20);
        if (dado1 >= 10) {
            System.out.printf("\n%d -> Você acertou! Aperte Enter para girar o dado de dano...", dado1);
            int dado2 = (int) (1 + Math.random() * 20);
            scanner.nextLine();

            if (dado2 == 20) {
                monstro -= 35;
                System.out.printf("%d -> ACERTO CRÍTICO! (-35 HP)\n", dado2);
            } else if (dado2 >= 16) {
                monstro -= 15;
                System.out.printf("%d -> Acerto básico (-15 HP)\n", dado2);
            } else if (dado2 >= 12) {
                monstro -= 10;
                System.out.printf("%d -> Acerto fraco (-10 HP)\n", dado2);
            } else {
                monstro -= 5;
                System.out.printf("%d -> Golpe de raspão (-5 HP)\n", dado2);
            }
        } else if (dado1 == 1) {
            jogador -= 50;
            System.out.printf("%d -> DESASTRE! VOCÊ ERROU O ATAQUE E SE MACHUCOU (-50 HP)\n", dado1);
        } else {
            System.out.printf("\n%d -> Você errou o ataque!\n", dado1);
        }

        if (monstro <= 0) {
            System.out.println("\n=============================");
            System.out.println("O MONSTRO FOI DERROTADO! :]");
            System.out.println("=============================");
            return;
        }

        if (jogador <= 0) {
            System.out.println("\n=============================");
            System.out.println("VOCÊ MORREU! GAME OVER :(");
            System.out.println("=============================");
            return;
        }
    }

    static void monstro(int desviar) {
        System.out.println("\n::: VEZ DO MONSTRO :::");
        scanner.nextLine();

        if (desviar == 1) {
            System.out.println("-> Você desviou do ataque do monstro!");
        } else {
            int dado3 = (int) (1 + Math.random() * 20);
            System.out.println("O monstro tirou: " + dado3);

            if (dado3 == 20) {
                jogador -= 35;
                System.out.println("-> ACERTO CRÍTICO! (-35 HP)");
            } else if (dado3 >= 16) {
                jogador -= 15;
                System.out.println("-> Acerto básico (-15 HP)");
            } else if (dado3 >= 12) {
                jogador -= 10;
                System.out.println("-> Acerto fraco (-10 HP)");
            } else if (dado3 > 1) {
                System.out.println("-> Errou o ataque (-0 HP)");
            } else {
                monstro -= 50;
                System.out.println("-> O MONSTRO ERROU O ATAQUE E SE MACHUCOU! (-50 HP)");
            }
        }

        if (monstro <= 0) {
            System.out.println("\n=============================");
            System.out.println("O MONSTRO FOI DERROTADO! :]");
            System.out.println("=============================");
            return;
        }

        if (jogador <= 0) {
            System.out.println("\n=============================");
            System.out.println("VOCÊ MORREU! GAME OVER :(");
            System.out.println("=============================");
            return;
        }

        System.out.println("\n-----------------------------");
        System.out.println("Vida do monstro : " + monstro + " HP");
        System.out.println("Vida do jogador : " + jogador + " HP");
        System.out.println("-----------------------------");

        scanner.nextLine();
    }

    static int desviar() {
        System.out.println("\n::: SUA VEZ :::");
        System.out.print("Aperte Enter para girar o dado...");
        scanner.nextLine();

        int dado4 = (int) (1 + Math.random() * 20);

        if (dado4 >= 14) {
            System.out.printf("Você tirou %d -> Desviou com sucesso!\n", dado4);
            return 1;
        } else {
            System.out.printf("Você tirou %d -> Falha ao desviar!\n", dado4);
            return 0;
        }
    }

    static boolean curar() {
        int escolha;

        if (cura <= 0) {
            System.out.println("\nSuas poções de cura acabaram!");
            return false;
        }

        if (jogador >= 100) {
            System.out.println("\nNão é possível se curar, sua vida já está cheia!");
            return false;
        }

        System.out.println("\nCerteza que deseja se curar? [1] Sim [2] Não");
        escolha = scanner.nextInt();
        scanner.nextLine();

        if (escolha == 1) {
            jogador += 15;
            if (jogador > 100) {
                jogador = 100;
            }
            cura--;
            System.out.println("\nVocê curou 15 de HP!");
            System.out.printf("Poções de cura restantes: %d\n", cura);
            System.out.println("-----------------------------");
            System.out.println("Vida do monstro : " + monstro + " HP");
            System.out.println("Vida do jogador : " + jogador + " HP");
            System.out.println("-----------------------------");
            return true;
        } else {
            System.out.println("\nAção cancelada!");
            return false;
        }
    }

    public static void main(String[] args) {
        int i = 1;
        int opcao;
        int desviar = 0;

        do {
            opcao = menu();

            switch (opcao) {
                case 1:
                    System.out.printf("\n========= TURNO %dº ==========\n", i);
                    jogador();
                    if (monstro > 0 && jogador > 0) {
                        monstro(0);
                    }
                    i++;
                    break;

                case 2:
                    System.out.printf("\n========= TURNO %dº ==========\n", i);
                    desviar = desviar();
                    monstro(desviar);
                    desviar = 0;
                    i++;
                    break;

                case 3:
                    if (curar()) {
                        System.out.printf("\n========= TURNO %dº ==========\n", i);
                        monstro(0);
                        i++;
                    }
                    break;

                default:
                    System.out.println("\n[!] Opção inválida!");
                    break;
            }

        } while (monstro > 0 && jogador > 0);

        scanner.close();
    }
}
