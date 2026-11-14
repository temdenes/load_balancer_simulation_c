//
// Created by Temleitner Denes on 2026. 11. 13..
//

#include "data_manager.h"
#include "../data.h"
#include <stdlib.h>
#include "../../debugmalloc.h"

TaskItem* create_task_item(int id, int num1, int num2, TaskItemRes* res) {
    TaskItem* item = (TaskItem*) malloc(sizeof(TaskItem));
    if (item == NULL) {
        return NULL;
    }
    item->id = id;
    item->num1 = num1;
    item->num2 = num2;
    item->res = res;
    item->next = NULL;
    return item;
}

TaskItemRes* create_task_res(int res_num, int worker_num, double runtime_ms) {
    TaskItemRes* item = (TaskItemRes*) malloc(sizeof(TaskItemRes));
    if (item == NULL) {
        return NULL;
    }
    item->res_num = res_num;
    item->worker_num = worker_num;
    item->runtime_ms = runtime_ms;
    return item;
}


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