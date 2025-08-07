#ifndef QFIFO_H
#define QFIFO_H

#include "Global.h" // dostarczany przez uzytkownika tej kolejki

typedef struct tagFQItem
{
    QInfo* pInfo;
    tagFQItem* pNext;
} FQItem;   //FIFO Queue Item

typedef struct
{
    FQItem* pHead;  // ptr to the first queue item
    FQItem* pTail;  // ptr to the last queue item
} FQueue;  /// typ kolejkowy

FQueue* FQCreate();                  // queue initiating  (NULL - fail)
int     FQEmpty( FQueue* q );          // if FIFO empty returned 1 else 0
int     FQEnqueue( FQueue* q, QINFO* x ); // insert new item at the end //zwraca 0
QINFO*  FQDequeue( FQueue* q );        // take out the first item    //zwraca int_min  
void    FQClear( FQueue* q, void (__cdecl* freeMem) (const void*) );          // clears the queue
void    FQRemove( FQueue** q, void (__cdecl* freeMem) (const void*) );        // clears the queue  (=QFClear()) and removes

void FQPrint( FQueue* q, void(__cdecl* printInfo) (const void*) );//drukuje cala kolejke

#endif 