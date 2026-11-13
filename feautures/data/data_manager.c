//
// Created by Temleitner Denes on 2026. 11. 13..
//

#include "data_manager.h"
#include "../data.h"
#include <stdlib.h>
#include "../../debugmalloc.h"

void free_linked_list(TaskItem* head) {
    TaskItem* next = NULL;
    while (head != NULL) {
        next = head->next;
        if (head->res != NULL) {
            free(head->res);
        }
        free(head);
        head = next;
    }
}