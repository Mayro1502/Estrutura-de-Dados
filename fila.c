#include <stdio.h>

#define TAM 5

int fila[TAM];
int inicio = 0;
int fim = 0;

void enqueue(int valor) {

    if (fim == TAM) {
        printf("Fila cheia!\n");
    } else {
        fila[fim] = valor;
        fim++;
    }
}

void dequeue() {

    if (inicio == fim) {
        printf("Fila vazia!\n");
    } else {
        printf("Elemento removido: %d\n", fila[inicio]);
        inicio++;
    }
}

void mostrar() {

    int i;

    for(i = inicio; i < fim; i++) {
        printf("%d\n", fila[i]);
    }
}

int main() {

    enqueue(10);
    enqueue(20);
    enqueue(30);

    printf("Elementos da fila:\n");
    mostrar();

    dequeue();

    return 0;
}