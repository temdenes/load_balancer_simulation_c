#include <stdio.h>
#include "../../debugmalloc.h"
#include "../data.h"
#include "../file_manager/file_manager.h"
#include "../data/data_manager.h"

void view_res_data(TaskItem* tasks);

/**
 * Bekéri a szimulációs eredményfájlt, majd megjeleníti az adatokat tábláaztos formátumban
 */
void open_and_and_view_res() {
    size_t len = 0;
    ssize_t read = 0;
    char *file_name = NULL;
    printf("Kérlek add meg a szimulációs eredmény fájlt: ");
    read = getline(&file_name, &len, stdin);
    if (read > 0 && file_name[read - 1] == '\n') {
        file_name[read - 1] = '\0';
    }
    TaskItem* tasks = load_simulation_res_data(file_name);
    view_res_data(tasks);
    free_linked_list(tasks);
}

/**
 * Megjeleníti a láncolt lista adatait táblázatos formátumban, ha a tasks NULL, akkor hibaüzenetet ír ki
 * @param tasks A feladatok láncolt listában
 */
void view_res_data(TaskItem* tasks) {
    if (tasks == NULL) {
        printf("HIBA: Nem található adat a megadott listában!\n");
        return;
    }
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