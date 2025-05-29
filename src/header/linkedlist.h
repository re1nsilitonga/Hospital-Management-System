#ifndef LINKED_LIST_H
#define LINKED_LIST_H

#include "user.h"
#include "boolean.h"

typedef struct NodeQueue {
    Akun *pasien;
    struct NodeQueue *next;
} NodeQueue;

typedef struct {
    NodeQueue *head;
    NodeQueue *tail;
    int length;
} LinkedListQueue;

void createLinkedListQueue(LinkedListQueue *q);
boolean isLinkedListQueueEmpty(LinkedListQueue *q);
void enqueueLinkedListQueue(LinkedListQueue *q, Akun *p);
Akun *dequeueLinkedListQueue(LinkedListQueue *q);
void displayLinkedListQueue(LinkedListQueue *q);
void freeLinkedListQueue(LinkedListQueue *q);
Akun* peekLinkedListQueue(LinkedListQueue *queue);

#endif