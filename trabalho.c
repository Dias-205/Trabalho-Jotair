#include <stdio.h>
#include <stdlib.h>
#include <string.h>


typedef struct Reserva {
    char professor[50];
    char laboratorio[50];
    char horario[50];
    struct Reserva *prox;
} Reserva;


Reserva* inicializar() {
    return NULL;
}


Reserva* inserir(Reserva *lista, char prof[], char lab[], char hor[]) {
    Reserva *novo = (Reserva*) malloc(sizeof(Reserva));

    strcpy(novo->professor, prof);
    strcpy(novo->laboratorio, lab);
    strcpy(novo->horario, hor);

    novo->prox = lista;

    return novo;
}


void imprimir(Reserva *lista) {
    Reserva *aux = lista;

    if (aux == NULL) {
        printf("sem reserva cadastrada\n");
        return;
    }

    while (aux != NULL) {
        printf("\nProfessor: %s\n", aux->professor);
        printf("Laboratorio: %s\n", aux->laboratorio);
        printf("Horario: %s\n", aux->horario);
        printf("------------------------");
        aux = aux->prox;
    }
    printf("\n");
}


void buscar(Reserva *lista, char nome[]) {
    Reserva *aux = lista;
    int encontrado = 0;

    while (aux != NULL) {
        if (strcmp(aux->professor, nome) == 0) {
            printf("\nReserva encontrada:\n");
            printf("Professor: %s\n", aux->professor);
            printf("Laboratorio: %s\n", aux->laboratorio);
            printf("Horario: %s\n", aux->horario);
            encontrado = 1;
        }
        aux = aux->prox;
    }

    if (!encontrado) {
        printf("Reserva nao encontrada.\n");
    }
}


Reserva* remover(Reserva *lista, char nome[]) {
    Reserva *aux = lista;
    Reserva *ant = NULL;

    while (aux != NULL && strcmp(aux->professor, nome) != 0) {
        ant = aux;
        aux = aux->prox;
    }

    if (aux == NULL) {
        printf("reserva nao encontrada\n");
        return lista;
    }

    if (ant == NULL) {
        lista = aux->prox;
    } else {
        ant->prox = aux->prox;
    }

    free(aux);
    printf("Reserva removida\n");

    return lista;
}


int main() {
    Reserva *lista = inicializar();
    int opcao;
    char prof[50], lab[30], hor[20];

    do {
        printf("\n--- SISTEMA DE RESERVAS ---\n");
        printf("1 - Inserir reserva\n");
        printf("2 - Remover reserva\n");
        printf("3 - Buscar reserva\n");
        printf("4 - Listar reservas\n");
        printf("0 - Sair\n");
        printf("Escolha: ");
        scanf("%d", &opcao);
        getchar();

        switch(opcao) {
            case 1:
                printf("Nome do professor: ");
                fgets(prof, 50, stdin);
                prof[strcspn(prof, "\n")] = 0;

                printf("Laboratorio (info1, info2, anatomia, metodologias, sala2, criatividade, matematica): ");
                fgets(lab, 30, stdin);
                lab[strcspn(lab, "\n")] = 0;

                printf("Horario: ");
                fgets(hor, 20, stdin);
                hor[strcspn(hor, "\n")] = 0;

                lista = inserir(lista, prof, lab, hor);
                break;

            case 2:
                printf("Nome do professor pra remover: ");
                fgets(prof, 50, stdin);
                prof[strcspn(prof, "\n")] = 0;

                lista = remover(lista, prof);
                break;

            case 3:
                printf("Nome do professor pra buscar: ");
                fgets(prof, 50, stdin);
                prof[strcspn(prof, "\n")] = 0;

                buscar(lista, prof);
                break;

            case 4:
                imprimir(lista);
                break;
        }

    } while (opcao != 0);

    return 0;
}