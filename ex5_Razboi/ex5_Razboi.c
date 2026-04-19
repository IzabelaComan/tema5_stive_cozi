#include <stdio.h>
#include <stdlib.h>
#include <time.h>

#define MAX 200

typedef struct {
    int v[MAX];
    int front;
    int rear;
} Queue;

// initializare coada
void initQueue(Queue *q) {
    q->front = 0;
    q->rear = -1;
}

//verificare coada goala
int isEmpty(Queue *q) {
    if (q->front > q->rear)
        return 1;
    else
        return 0;
}

//verificare coada plina
int isFull(Queue *q) {
    if (q->rear == MAX - 1)
        return 1;
    else
        return 0;
}

//adaugare in coada
void enqueue(Queue *q, int x) {
    if (isFull(q) == 1) {
        printf("Coada este plina!\n");
        return;
    }

    q->rear = q->rear + 1;
    q->v[q->rear] = x;
}

//scoatere din coada
int dequeue(Queue *q) {
    int val;

    if (isEmpty(q) == 1) {
        printf("Coada este goala!\n");
        return -1;
    }

    val = q->v[q->front];
    q->front = q->front + 1;

    return val;
}

//numarul de carti
int size(Queue *q) {
    int nr;
    nr = q->rear - q->front + 1;
    return nr;
}

// amestecare pachet
void shuffleDeck(int deck[], int n) {
    int i;

    i = n - 1;
    while (i > 0) {
        int j;
        int aux;

        j = rand() % (i + 1);

        aux = deck[i];
        deck[i] = deck[j];
        deck[j] = aux;

        i = i - 1;
    }
}

//afisare valoare carte
void printCardValue(int x) {
    if (x >= 2 && x <= 10) {
        printf("%d", x);
    } else if (x == 11) {
        printf("Valet");
    } else if (x == 12) {
        printf("Dama");
    } else if (x == 13) {
        printf("Popa");
    } else if (x == 14) {
        printf("As");
    }
}

int main() {
    int deck[52];
    Queue p1;
    Queue p2;
    int i;
    int value;
    int suit;
    int index;
    int rounds;
    int c1;
    int c2;

    initQueue(&p1);
    initQueue(&p2);

    // construim pachetul:
    index = 0;
    value = 2;
    while (value <= 14) {
        suit = 1;
        while (suit <= 4) {
            deck[index] = value;
            index = index + 1;
            suit = suit + 1;
        }
        value = value + 1;
    }

    srand((unsigned int)time(NULL));
    shuffleDeck(deck, 52);

    //impartim pachetul in mod egal
    i = 0;
    while (i < 26) {
        enqueue(&p1, deck[i]);
        i = i + 1;
    }

    while (i < 52) {
        enqueue(&p2, deck[i]);
        i = i + 1;
    }

    rounds = 0;

    //jocul continua pana cand un jucator ramane fara carti
    while (isEmpty(&p1) == 0 && isEmpty(&p2) == 0) {
        c1 = dequeue(&p1);//fiecare jucator scoate prima carte
        c2 = dequeue(&p2);

        rounds = rounds + 1;

        printf("\nRunda %d:\n", rounds);
        printf("Jucatorul 1 a scos: ");
        printCardValue(c1);
        printf("\n");

        printf("Jucatorul 2 a scos: ");
        printCardValue(c2);
        printf("\n");

        if (c1 > c2) {
            printf("Castiga runda: Jucatorul 1\n");

            enqueue(&p1, c1);
            enqueue(&p1, c2);
        } else if (c2 > c1) {
            printf("Castiga runda: Jucatorul 2\n");

            enqueue(&p2, c2);
            enqueue(&p2, c1);
        } else {
            printf("Egalitate - cartile se pierd\n");
        }

        printf("Carti ramase -> J1: %d, J2: %d\n", size(&p1), size(&p2));
    }

    printf("\n============================\n");
    printf("Jocul s-a terminat.\n");
    printf("Numar runde: %d\n", rounds);

    if (isEmpty(&p1) == 1 && isEmpty(&p2) == 1) {
        printf("Rezultat: Egalitate\n");
    } else if (isEmpty(&p1) == 1) {
        printf("Castigator: Jucatorul 2\n");
    } else {
        printf("Castigator: Jucatorul 1\n");
    }

    return 0;
}