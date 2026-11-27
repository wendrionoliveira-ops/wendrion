
#include <stdio.h>

struct Quarto {
    int numero;
    int categoria;
    float diaria;
    int ocupado;
};

struct Hospede {
    int codigo;
    char nome[50];
    char contato[20];
};

struct Reserva {
    int codigoHospede;
    int numeroQuarto;
    int diarias;
    int ativa;
};

int main() {

    struct Quarto quartos[20];
    struct Hospede hospedes[20];
    struct Reserva reservas[20];

    int totalQuartos = 0;
    int totalHospedes = 0;
    int totalReservas = 0;

    int opcao;

    do {

        printf("\n===== SISTEMA DE HOTEL =====\n");
        printf("1 - Cadastrar quarto\n");
        printf("2 - Listar quartos\n");
        printf("3 - Cadastrar hospede\n");
        printf("4 - Listar hospedes\n");
        printf("5 - Fazer reserva\n");
        printf("6 - Check-in\n");
        printf("7 - Check-out\n");
        printf("8 - Relatorio de ocupacao\n");
        printf("0 - Sair\n");

        printf("\nEscolha uma opcao: ");
        scanf("%d", &opcao);

        switch (opcao) {

            case 1: {

                if (totalQuartos >= 20) {
                    printf("Limite de quartos atingido!\n");
                    break;
                }

                int numero;
                int existe = 0;

                printf("Numero do quarto: ");
                scanf("%d", &numero);

                for (int i = 0; i < totalQuartos; i++) {
                    if (quartos[i].numero == numero) {
                        existe = 1;
                    }
                }

                if (existe == 1) {
                    printf("Quarto ja cadastrado!\n");
                    break;
                }

                quartos[totalQuartos].numero = numero;

                printf("Categoria (1-Simples / 2-Luxo): ");
                scanf("%d", &quartos[totalQuartos].categoria);

                printf("Valor da diaria: ");
                scanf("%f", &quartos[totalQuartos].diaria);

                quartos[totalQuartos].ocupado = 0;

                totalQuartos++;

                printf("Quarto cadastrado!\n");

                break;
            }

            case 2: {

                printf("\n===== LISTA DE QUARTOS =====\n");

                if (totalQuartos == 0) {
                    printf("Nenhum quarto cadastrado!\n");
                }

                for (int i = 0; i < totalQuartos; i++) {

                    printf("\nNumero: %d", quartos[i].numero);

                    printf("\nCategoria: %d", quartos[i].categoria);

                    printf("\nDiaria: R$ %.2f", quartos[i].diaria);

                    if (quartos[i].ocupado == 1) {
                        printf("\nSituacao: Ocupado\n");
                    } else {
                        printf("\nSituacao: Disponivel\n");
                    }
                }

                break;
            }

            case 3: {

                if (totalHospedes >= 20) {
                    printf("Limite de hospedes atingido!\n");
                    break;
                }

                int codigo;
                int existe = 0;

                printf("Codigo do hospede: ");
                scanf("%d", &codigo);

                for (int i = 0; i < totalHospedes; i++) {
                    if (hospedes[i].codigo == codigo) {
                        existe = 1;
                    }
                }

                if (existe == 1) {
                    printf("Codigo ja cadastrado!\n");
                    break;
                }

                hospedes[totalHospedes].codigo = codigo;

                printf("Nome do hospede: ");
                scanf(" %49[^\n]", hospedes[totalHospedes].nome);

                printf("Contato: ");
                scanf(" %19[^\n]", hospedes[totalHospedes].contato);

                totalHospedes++;

                printf("Hospede cadastrado!\n");

                break;
            }

            case 4: {

                printf("\n===== LISTA DE HOSPEDES =====\n");

                if (totalHospedes == 0) {
                    printf("Nenhum hospede cadastrado!\n");
                }

                for (int i = 0; i < totalHospedes; i++) {

                    printf("\nCodigo: %d", hospedes[i].codigo);

                    printf("\nNome: %s", hospedes[i].nome);

                    printf("\nContato: %s\n", hospedes[i].contato);
                }

                break;
            }

            case 5: {

                if (totalReservas >= 20) {
                    printf("Limite de reservas atingido!\n");
                    break;
                }

                int codigo, numero, diarias;
                int posHospede = -1;
                int posQuarto = -1;

                printf("Codigo do hospede: ");
                scanf("%d", &codigo);

                for (int i = 0; i < totalHospedes; i++) {
                    if (hospedes[i].codigo == codigo) {
                        posHospede = i;
                    }
                }

                if (posHospede == -1) {
                    printf("Hospede nao encontrado!\n");
                    break;
                }

                printf("Numero do quarto: ");
                scanf("%d", &numero);

                for (int i = 0; i < totalQuartos; i++) {
                    if (quartos[i].numero == numero) {
                        posQuarto = i;
                    }
                }

                if (posQuarto == -1) {
                    printf("Quarto nao encontrado!\n");
                    break;
                }

                if (quartos[posQuarto].ocupado == 1) {
                    printf("Quarto ocupado!\n");
                    break;
                }

                printf("Quantidade de diarias: ");
                scanf("%d", &diarias);

                if (diarias <= 0) {
                    printf("Quantidade invalida!\n");
                    break;
                }

                reservas[totalReservas].codigoHospede = codigo;
                reservas[totalReservas].numeroQuarto = numero;
                reservas[totalReservas].diarias = diarias;
                reservas[totalReservas].ativa = 1;

                totalReservas++;

                printf("Reserva realizada com sucesso!\n");

                break;
            }

            case 6: {

                int codigo, numero;
                int encontrou = 0;

                printf("Codigo do hospede: ");
                scanf("%d", &codigo);

                printf("Numero do quarto: ");
                scanf("%d", &numero);

                for (int i = 0; i < totalReservas; i++) {

                    if (reservas[i].codigoHospede == codigo &&
                        reservas[i].numeroQuarto == numero &&
                        reservas[i].ativa == 1) {

                        for (int j = 0; j < totalQuartos; j++) {

                            if (quartos[j].numero == numero &&
                                quartos[j].ocupado == 0) {

                                quartos[j].ocupado = 1;
                                encontrou = 1;

                                break;
                            }
                        }

                        break;
                    }
                }

                if (encontrou == 1) {
                    printf("Check-in realizado!\n");
                } else {
                    printf("Reserva nao encontrada ou quarto ocupado!\n");
                }

                break;
            }

            case 7: {

                int numero;
                int encontrou = 0;

                printf("Numero do quarto: ");
                scanf("%d", &numero);

                for (int i = 0; i < totalQuartos; i++) {

                    if (quartos[i].numero == numero &&
                        quartos[i].ocupado == 1) {

                        quartos[i].ocupado = 0;
                        encontrou = 1;

                        for (int j = 0; j < totalReservas; j++) {

                            if (reservas[j].numeroQuarto == numero &&
                                reservas[j].ativa == 1) {

                                printf("Total da hospedagem: R$ %.2f\n",
                                quartos[i].diaria * reservas[j].diarias);

                                reservas[j].ativa = 0;

                                break;
                            }
                        }

                        break;
                    }
                }

                if (encontrou == 1) {
                    printf("Check-out realizado!\n");
                    printf("Quarto liberado!\n");
                } else {
                    printf("Quarto nao esta ocupado!\n");
                }

                break;
            }

            case 8: {

                int ocupados = 0;
                int disponiveis = 0;

                for (int i = 0; i < totalQuartos; i++) {

                    if (quartos[i].ocupado == 1) {
                        ocupados++;
                    } else {
                        disponiveis++;
                    }
                }

                printf("\n===== RELATORIO DO HOTEL =====\n");

                printf("Total de quartos: %d\n", totalQuartos);
                printf("Quartos ocupados: %d\n", ocupados);
                printf("Quartos disponiveis: %d\n", disponiveis);

                break;
            }

            case 0:

                printf("Sistema encerrado!\n");

                break;

            default:

                printf("Opcao invalida!\n");
        }

    } while (opcao != 0);

    return 0;
}