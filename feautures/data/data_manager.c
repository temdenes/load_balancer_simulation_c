//
// Created by Temleitner Denes on 2026. 11. 13..
//

#include "data_manager.h"
#include "../data.h"
#include <stdlib.h>
#include "../../debugmalloc.h"

/**
 * Létrehoz egy láncolt lista elemet a megadott paraméterek után
 * @param id A feladat id-ja
 * @param num1 Az első szám
 * @param num2 A második szám
 * @param res NULL vagy az eredményekre mutató pointer
 * @return TaskItem pointer, mely a létrehozott láncolt lista elemre mutat
 */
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


/**
 * Létrehozza a feladat eredményének eltároláshoz szüükésges struktúrát
 * @param res_num Művelet erdménye
 * @param worker_num Szál azonosító száma
 * @param runtime_ms Futási idő
 * @return Az Eredmény struktúra
 */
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


/**
 * Felszabadítja a láncolt lista és az elemeknek az eredményét ha van
 * @param head A láncolt lista első eleme
 */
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