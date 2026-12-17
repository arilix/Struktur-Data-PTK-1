#ifndef STACKLIST_H_INCLUDED
#define STACKLIST_H_INCLUDED

typedef struct ElmStack *address;

struct ElmStack {
    int info;
    address next;
};

struct Stack {
    address top;
};

void createStack(Stack &s);
address createElm(int isi);
bool isEmpty(Stack s);
void push(Stack &s, address p);
address pop(Stack &s);      // mengembalikan elemen yang dilepas (NULL jika kosong)
int peek(Stack s);
void view(Stack s);

#endif // STACKLIST_H_INCLUDED
