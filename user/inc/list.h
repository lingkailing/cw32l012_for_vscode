#ifndef __LIST_H__
#define __LIST_H__

#include "stddef.h"

typedef struct list_node{
    struct list_node *prev;
    struct list_node *next;
}list_t;



#endif /* END OF LIST.H */
