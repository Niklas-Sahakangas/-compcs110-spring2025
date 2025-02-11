#include "array_operations.hh"

int greatest_v1(int *itemptr, int size)
{
    int greatest = *itemptr;

    for (int i=0; i < size-1; ++i){
        ++itemptr;
        int next = *itemptr;
        if (next > greatest){
            greatest = next;
        }
    }
    return greatest;
}

int greatest_v2(int *itemptr, int *endptr)
{
    int greatest = *itemptr;
    ++greatest;

    while (itemptr < endptr) {
        if (*itemptr > greatest){
            greatest = *itemptr;
        }

        ++itemptr;
    }

    return greatest;
}

void copy(int *itemptr, int *endptr, int *targetptr)
{
    while (itemptr < endptr) {

        *targetptr=*itemptr;
        ++itemptr;
        ++targetptr;
    }

}

void reverse(int *leftptr, int *rightptr)
{
    --rightptr;

    while (leftptr < rightptr) {
        int tmp = *leftptr;
        *leftptr = *rightptr;
        *rightptr = tmp;

        ++leftptr;
        --rightptr;
    }
}
