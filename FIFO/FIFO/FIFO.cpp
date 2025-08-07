#include <stdio.h>
#include <stdlib.h>
#include "QFIFO.h"

void freeInfo( const void* pInfo );
QINFO* allocInfo( int a, int b, int c );
void printInfo( const void* pInfo );

int main()
{
    FQueue* q = FQCreate();
    // sprawdzic q i komunikat
    if( !q )
    {
        printf("ERROR: Queue not created\n");
        return 1;
    }

    //dodac 4 elementy do kolejki (wydrukowac kolejke)
    for( int i = 1; i <= 4; i++ )
    {
        QINFO* p = allocInfo( i,i+1, i+2 );
        if( !p )
        {
            printf("Allocation error\n");
            return 2;
            //!!
        } 
        if( !FQEnqueue( q, p ) )         //!!!!
        {
            printf("Enqueueing error\n");
            return 3;
        }
    }
    printf("kolejka pierwsza (4 elementy):\n");
    FQPrint( q, printInfo );  
    // usunac trzy elementy (wypisac info)
    printf("\nUsuniete elementy:\n");
    for( int i = 1; i <= 3; i++ )
    {
        QINFO* p = FQDequeue(q);
        if( !p )
        {
            printf("queue already empty\n");
            return 1;
        }
        printInfo(p);
        freeInfo( p );
        //!!!
    }
    //wypisac pozostala kolejke (1 element)
    printf("\nkolejka druga (1 element):\n");
    FQPrint( q, printInfo );
    //dodac 2 elementy (wydrukowac kolejke)
    for( int i = 1; i <= 2; i++ )
    {
        QINFO* p = allocInfo( i, i + 1, i + 2 );
        if( !p )
        {
            printf("Allocation error\n");
            return 1;
        }
        if( !FQEnqueue(q, p) )         //!!!!
        {
            printf("Enqueueing error\n");
            return 1;
        }
    }
    printf("\nkolejka trzecia(3 elementy) :\n");
    FQPrint( q, printInfo );
    //wyczyscic kolejke
    FQClear( q, freeInfo );
    //dodac trzy elementy (wydrukowac kolejke)
    for( int i = 1; i <= 3; i++ )
    {
        QINFO* p = allocInfo( i, i + 1, i + 2 );
        if( !p )
        {
            printf("Allocation error\n");
            return 1;
        }
        if( !FQEnqueue(q, p) )         //!!!!
        {
            printf("Enqueueing error\n");
            return 1;
        }
    }
    printf("\nkolejka czwarta (3 elementy):\n");
    FQPrint( q, printInfo );
    //usunac jeden element (wypisac info) (wydrukowac kolejke)
    
    QINFO* p = FQDequeue( q );
    printf("\nUsuniety element\n");
    printInfo( p );
    freeInfo( p );

    printf("\nkolejka piata (2 elementy):\n");
    FQPrint( q, printInfo );
    //usunac ca³¹ kolejkê  
    FQRemove( &q, freeInfo );
    return 0;
}
void freeInfo( const void* pInfo )
{
    //zwolnic pTab
    if( pInfo ) {
        free( ((QINFO*)pInfo)->pTab );
        free( (QINFO*)pInfo );
    }
}

QINFO* allocInfo( int a, int b, int c )
{
    //zaalokowac informacje 
    QINFO* p = (QINFO*)malloc(sizeof(QINFO));
    //sprwdzic (jak blad to zwrocic NULL)
    if( !p )
        return NULL;
    //alokacja pTab (pole struktury)
    p->pTab = (int*)malloc(2*sizeof(int));
    //sprawdzic (jesli blad to free na info i zwrocic NULL
    if( !(p->pTab) )
    {
        free( p );
        return NULL;
    }
    //wstawic a do klucza i b i c odpowiednio do zerowego i pierwszego elem tablicy
    p->pTab[0] = b;
    p->pTab[1] = c;
    p->key = a; 
    //zwrocic wskaznik na info
    return p;
}

void printInfo( const void* pInfo )
{
    printf( "Klucz=%d, pTab[0] = %d, pTab[1] = %d\n", 
        ((QINFO*)pInfo)->key, 
        ((QINFO*)pInfo)->pTab[0], 
        ((QINFO*)pInfo)->pTab[1]);
}