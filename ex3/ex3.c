#include <stdio.h>

#define MAX 100

typedef struct {
    int v[MAX];
    int top;
} Stack;

void initStack(Stack *s) {
    s->top = -1;
}

int isEmpty(Stack *s) {
    if (s->top == -1)
        return 1;
    else
        return 0;
}

int isFull(Stack *s) {
    if (s->top == MAX - 1)
        return 1;
    else
        return 0;
}

void push(Stack *s, int x) {
    if (isFull(s) == 1) {
        printf("Stiva plina!\n");
        return;
    }

    s->top = s->top + 1;
    s->v[s->top] = x;
}

int pop(Stack *s) {
    if (isEmpty(s) == 1) {
        printf("Stiva goala!\n");
        return -1;
    }

    int val = s->v[s->top];
    s->top = s->top - 1;

    return val;
}

//coada cu 2 stive
typedef struct {
    Stack s1;
    Stack s2;
} QueueWithStacks;

//inițializeaza ambele stive ca fiind goale
void initQueue(QueueWithStacks *q) {
    initStack(&q->s1);
    initStack(&q->s2);
}

//adauga elementul in coada
void enqueue(QueueWithStacks *q, int x) {
    push(&q->s1, x);
}

int dequeue(QueueWithStacks *q) {

    //daca s2 este goala, mutam elementele
    if (isEmpty(&q->s2) == 1) {

        while (isEmpty(&q->s1) == 0) {

            int val = pop(&q->s1);
            push(&q->s2, val);
        }
    }

    //daca inca e goala
    if (isEmpty(&q->s2) == 1) {
        printf("Coada este goala!\n");
        return -1;
    }

    return pop(&q->s2);
}

int main() {
    QueueWithStacks q;
    initQueue(&q);

    enqueue(&q, 1);
    enqueue(&q, 2);
    enqueue(&q, 3);
    enqueue(&q, 4);

    printf("Dequeue: %d\n", dequeue(&q));
    printf("Dequeue: %d\n", dequeue(&q));

    enqueue(&q, 5);

    printf("Dequeue: %d\n", dequeue(&q));
    printf("Dequeue: %d\n", dequeue(&q));
    printf("Dequeue: %d\n", dequeue(&q));

    return 0;
}