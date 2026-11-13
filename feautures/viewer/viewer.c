#include <stdio.h>
#include "../../debugmalloc.h"
#include "../data.h"

void open_and_and_view_res() {

}

void view_res_data(TaskItem* tasks) {
    for (int i = 1; i <= 80; i++) printf("#");
    printf("\n#  ID  #   1. szám   #   2. szám   #  Eredmény   # Futtatási idő  # Szál száma #\n");
    for (int i = 1; i <= 80; i++) printf("#");
    printf("\n");
    while (tasks != NULL) {
        TaskItemRes* res = tasks->res;
        printf("# %4d # %11d # %11d # %11d # %14.6f # %10d #\n",
            tasks->id, tasks->num1, tasks->num2, res->res_num, res->runtime_ms, res->worker_num);
        tasks = tasks->next;
    }
    for (int i = 1; i <= 80; i++) printf("#");
    printf("\n");
}