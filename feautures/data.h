//
// Created by Temleitner Denes on 2026. 11. 06..
//

#ifndef LOAD_BALANCER_DATA_H
#define LOAD_BALANCER_DATA_H

typedef struct TaskItem {
    int id;
    int num1;
    int num2;
    struct TaskItemRes* res;
    struct TaskItem* next;
} TaskItem;

typedef struct TaskItemRes {
    int res_num;
    double runtime_ms;
    int worker_num;
} TaskItemRes;

#endif //LOAD_BALANCER_DATA_H
