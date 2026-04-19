#include <stdio.h>

#define MAX 100

//stiva
typedef struct {
    int v[MAX];
    int top;
} Stack;

void initStack(Stack *s) {
    s->top = -1;//initializeaza stiva ca fiind goala
}

int isStackEmpty(Stack *s) {
    if (s->top == -1)
        return 1;
    else
        return 0;
}

int isStackFull(Stack *s) {
    if (s->top == MAX - 1)
        return 1;
    else
        return 0;
}

void push(Stack *s, int x) {
    if (isStackFull(s) == 1) {
        printf("Stiva este plina!\n");
        return;
    }
    s->top = s->top + 1;
    s->v[s->top] = x;
}

int pop(Stack *s) {
    if (isStackEmpty(s) == 1) {
        printf("Stiva este goala!\n");
        return -1;
    }
    int val = s->v[s->top];
    s->top = s->top - 1;
    return val;
}

int peekStack(Stack *s) {
    if (isStackEmpty(s) == 1) {
        printf("Stiva este goala!\n");
        return -1;
    }
    return s->v[s->top];
}

//coada
typedef struct {
    int v[MAX];
    int front, rear;
} Queue;

void initQueue(Queue *q) {
    q->front = 0;
    q->rear = -1;
}

int isQueueEmpty(Queue *q) {
    if (q->front > q->rear)
        return 1;
    else
        return 0;
}

int isQueueFull(Queue *q) {
    if (q->rear == MAX - 1)
        return 1;
    else
        return 0;
}

void enqueue(Queue *q, int x) {
    if (isQueueFull(q) == 1) {
        printf("Coada este plina!\n");
        return;
    }
    q->rear = q->rear + 1;
    q->v[q->rear] = x;
}

int dequeue(Queue *q) {
    if (isQueueEmpty(q) == 1) {
        printf("Coada este goala!\n");
        return -1;
    }
    int val = q->v[q->front];
    q->front = q->front + 1;
    return val;
}

int peekQueue(Queue *q) {
    if (isQueueEmpty(q) == 1) {
        printf("Coada este goala!\n");
        return -1;
    }
    return q->v[q->front];
}

int main() {
    Stack s;
    Queue q;

    initStack(&s);
    initQueue(&q);

    printf("=== STIVA ===\n");
    push(&s, 10);
    push(&s, 20);
    push(&s, 30);

    printf("Peek: %d\n", peekStack(&s));

    printf("Pop: %d\n", pop(&s));
    printf("Pop: %d\n", pop(&s));
    printf("Pop: %d\n", pop(&s));

    printf("\n=== COADA ===\n");
    enqueue(&q, 1);
    enqueue(&q, 2);
    enqueue(&q, 3);

    printf("Peek: %d\n", peekQueue(&q));

    printf("Dequeue: %d\n", dequeue(&q));
    printf("Dequeue: %d\n", dequeue(&q));
    printf("Dequeue: %d\n", dequeue(&q));

    return 0;
}