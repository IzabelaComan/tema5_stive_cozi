#include <stdio.h>

#define MAX 20

typedef struct {
    int v[MAX];
    int top1;
    int top2;
} TwoStacks;

void initTwoStacks(TwoStacks *ts) {
    ts->top1 = -1;
    ts->top2 = MAX;
}

// verificare daca vectorul e plin
int isFull(TwoStacks *ts) {
    if (ts->top1 + 1 == ts->top2)
        return 1;
    else
        return 0;
}

// verificari stive goale
int isEmpty1(TwoStacks *ts) {
    if (ts->top1 == -1)
        return 1;
    else
        return 0;
}

int isEmpty2(TwoStacks *ts) {
    if (ts->top2 == MAX)
        return 1;
    else
        return 0;
}

void push1(TwoStacks *ts, int x) {
    if (isFull(ts) == 1) {
        printf("Nu mai este loc!\n");
        return;
    }

    ts->top1 = ts->top1 + 1;
    ts->v[ts->top1] = x;
}

void push2(TwoStacks *ts, int x) {
    if (isFull(ts) == 1) {
        printf("Nu mai este loc!\n");
        return;
    }

    ts->top2 = ts->top2 - 1;
    ts->v[ts->top2] = x;
}

int pop1(TwoStacks *ts) {
    if (isEmpty1(ts) == 1) {
        printf("Stiva 1 este goala!\n");
        return -1;
    }

    int val = ts->v[ts->top1];
    ts->top1 = ts->top1 - 1;

    return val;
}

int pop2(TwoStacks *ts) {
    if (isEmpty2(ts) == 1) {
        printf("Stiva 2 este goala!\n");
        return -1;
    }

    int val = ts->v[ts->top2];
    ts->top2 = ts->top2 + 1;

    return val;
}

int main() {
    TwoStacks ts;
    initTwoStacks(&ts);

    push1(&ts, 10);
    push1(&ts, 20);
    push1(&ts, 30);

    push2(&ts, 100);
    push2(&ts, 200);
    push2(&ts, 300);

    printf("\n=== POP ===\n");

    printf("Pop stiva 1: %d\n", pop1(&ts));
    printf("Pop stiva 1: %d\n", pop1(&ts));

    printf("Pop stiva 2: %d\n", pop2(&ts));
    printf("Pop stiva 2: %d\n", pop2(&ts));

    return 0;
}