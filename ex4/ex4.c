#include <stdio.h>
#include <stdlib.h>
#include <time.h>

#define MAX 100

typedef struct {
    int v[MAX];
    int front;
    int rear;
} Queue;

void initQueue(Queue *q) {
    q->front = 0;
    q->rear = -1;
}

int isEmpty(Queue *q) {
    if (q->front > q->rear)
        return 1;
    else
        return 0;
}

int isFull(Queue *q) {
    if (q->rear == MAX - 1)
        return 1;
    else
        return 0;
}

void enqueue(Queue *q, int x) {
    if (isFull(q) == 1) {
        printf("Coada este plina!\n");
        return;
    }

    q->rear = q->rear + 1;
    q->v[q->rear] = x;
}

int dequeue(Queue *q) {
    if (isEmpty(q) == 1) {
        printf("Coada este goala!\n");
        return -1;
    }

    int val = q->v[q->front];
    q->front = q->front + 1;

    return val;
}

// numarul de elemente din coada
int size(Queue *q) {
    int nr;
    nr = q->rear - q->front + 1;
    return nr;
}

int main() {
    Queue q;
    int eliminati[MAX];
    int n;
    int i;
    int k;
    int hotPotato;
    int eliminat;
    int castigator;

    initQueue(&q);
    k = 0;//nr de jucatori eliminati pana acum

    printf("Numar jucatori: ");
    scanf("%d", &n);

    // introducem jucatorii in coada
    i = 1;
    while (i <= n) {
        enqueue(&q, i);
        i = i + 1;
    }

    srand((unsigned int)time(NULL));

    // continuam cat timp mai ramane mai mult de un jucator
    while (size(&q) > 1) {

        hotPotato = rand() % size(&q) + 1;//genereaza un nr între 1 și nr curent de jucatori din coada
        printf("\nNumar hot potato: %d\n", hotPotato);

        i = 1;
        while (i < hotPotato) {
            int x;

            x = dequeue(&q);
            enqueue(&q, x);

            i = i + 1;
        }

        eliminat = dequeue(&q);
        eliminati[k] = eliminat;
        k = k + 1;

        printf("Eliminat: jucatorul %d\n", eliminat);
    }

    castigator = dequeue(&q);

    printf("\n=== Afisare descrescatoare ===\n");
    printf("Castigator: jucatorul %d\n", castigator);

    i = k - 1;
    while (i >= 0) {
        printf("Eliminat anterior: jucatorul %d\n", eliminati[i]);
        i = i - 1;
    }

    return 0;
}