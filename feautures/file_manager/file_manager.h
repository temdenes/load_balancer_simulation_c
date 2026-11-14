#pragma once
#include "../data.h"
#include <stdbool.h>

#ifndef LOAD_BALANCER_FILE_MANAGER_H
#define LOAD_BALANCER_FILE_MANAGER_H

TaskItem* load_simulation_source_data(const char* file_name);

bool save_simualtion_tasks_source(char* file_name, TaskItem* data);

TaskItem* load_simulation_res_data(char* file_name);

bool save_simulation_res_data(char* file_name, TaskItem* data);

#endif //LOAD_BALANCER_FILE_MANAGER_H
