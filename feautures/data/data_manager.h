//
// Created by Temleitner Denes on 2026. 11. 13..
//
#pragma once
#include "../data.h"

#ifndef LOAD_BALANCER_DATA_MANAGER_H
#define LOAD_BALANCER_DATA_MANAGER_H

TaskItem* create_task_item(int id, int num1, int num2, TaskItemRes* res);

TaskItemRes* create_task_res(int res_num, int worker_num, double runtime_ms);

void free_linked_list(TaskItem* head);


#endif //LOAD_BALANCER_DATA_MANAGER_H
