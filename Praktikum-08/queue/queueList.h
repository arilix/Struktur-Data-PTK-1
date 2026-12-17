#ifndef QUEUELIST_H_INCLUDED
#define QUEUELIST_H_INCLUDED

typedef struct ElmQueue *address;

struct ElmQueue {
    int info;
    address next;
    address prev;
};

struct Queue {
    address head;
    address tail;
};

void createQueue(Queue &q);
address createElmQueue(int isi);
bool isEmpty(Queue q);
void add(Queue &q, address p);      // enqueue = insert last
address del(Queue &q);              // dequeue = delete first
void view(Queue q);

#endif // QUEUELIST_H_INCLUDED
