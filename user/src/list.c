#include "list.h"

typedef enum{
    EOK = 0,
    ERROR,
    E_MAX
}state_t;

state_t list_init(list_t *plist)
{
    if (plist == NULL)
    {
        return ERROR; 
    }
    plist->next = plist->prev = plist;
    return EOK;
}