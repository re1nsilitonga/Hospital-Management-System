#ifndef STACK_H
#define STACK_H

#include "boolean.h"
#include "obat.h"

#define Nil -1
#define MaxEl 100

typedef struct{
    Obat data[MaxEl]; // Array of obat
    int TOP; // Elemen puncak
} Stack;

#define Top(S) (S).TOP
#define InfoTop(S) (S).data[(S).TOP]

void CreateEmpty(Stack *S);
boolean IsEmpty(Stack S);
boolean IsFull(Stack S);
void Push(Stack * S, Obat X);
void Pop(Stack * S, Obat* X);

#endif
