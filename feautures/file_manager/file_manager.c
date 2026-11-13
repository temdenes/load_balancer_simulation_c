#include <stdio.h>
#include "../data.h"
#include <stdbool.h>
#include <string.h>
#include <stdlib.h>
#include "../../debugmalloc.h"


static TaskItem* create_task_item(int id, int num1, int num2, TaskItemRes* res) {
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

static TaskItemRes* create_task_res(int res_num, int worker_num, double runtime_ms) {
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
 * Betölti az adatokat egy láncolt listába, az álaltunk megadott helyről
 * @param file_name Fájl név/fájl elérési út ahonnan ahonnan be akarjuk tölteni az adatokat
 * @return Egy láncolt lista, mely visszadja az összes adatot ami helyesen volt benne a fájlba
 */
TaskItem* load_simulation_source_data(char* file_name) {
    FILE* file;
    file = fopen(file_name, "r");
    if (file == NULL) {
        printf("A file nem talalhato!\n");
        return NULL;
    }
    char elso_sor[21];
    if (fgets(elso_sor, 21, file) == NULL ) {
        fclose(file);
        return NULL;
    }
    if (strcmp(elso_sor, "task_id;num1;num2") != 0 && strcmp(elso_sor, "task_id;num1;num2\n") != 0) {
        fclose(file);
        return NULL;
    }
    TaskItem* root = NULL;
    TaskItem* current = NULL;
    char line[150];
    while (fgets(line, 150, file)) {
        int index, num1, num2;
        if (sscanf(line, "%d;%d;%d", &index, &num1, &num2) == 3) {
            if (root == NULL) {
                root = create_task_item(index, num1, num2, NULL);
                current = root;
            } else {
                TaskItem *actual = NULL;
                actual = create_task_item(index, num1, num2, NULL);
                current->next = actual;
                current = actual;
            }
        }
    }
    fclose(file);
    return root;
}

/**
 * Elmenti a szimulációs alapadatok, más néven forrásadatokat egy fájlba
 * @param file_name A fájl neve
 * @param data Adatok amiket el szeretnénk menteni
 * @return Sikerült-e a mentés vagy sem
 */
bool save_simualtion_tasks_source(char* file_name, TaskItem* data) {
    return true;
}

/**
 * Egy fájlból megnyitja és beimportálja a szimulációs eredményadatokat
 * @param file_name A fájl neve/Elérési útja
 * @return Szimulációs adatok, láncolt listában
 */
TaskItem* load_simulation_res_data(char* file_name) {
    FILE* file;
    file = fopen(file_name, "r");
    if (file == NULL) {
        return NULL;
    }
    char elso_sor[58];
    if (fgets(elso_sor, 58, file) == NULL ) {
        fclose(file);
        return NULL;
    }
    if (strcmp(elso_sor, "task_id;in_num1;in_num2;out_num;runtime_ms;worker_num") != 0 &&
        strcmp(elso_sor, "task_id;in_num1;in_num2;out_num;runtime_ms;worker_num\n") != 0) {
        fclose(file);
        return NULL;
    }
    TaskItem* root = NULL;
    TaskItem* current = NULL;
    char line[250];
    while (fgets(line, 250, file)) {
        TaskItemRes* res;
        int index, num1, num2, res_num, worker_num;
        double runtime_ms;
        if (sscanf(line, "%d;%d;%d;%d;%lf;%d;", &index, &num1, &num2, &res_num, &runtime_ms, &worker_num) == 6) {
            if (root == NULL) {
                res = create_task_res(res_num, worker_num, runtime_ms);
                root = create_task_item(index, num1, num2, res);
                current = root;
            } else {
                res = create_task_res(res_num, worker_num, runtime_ms);
                TaskItem *actual = create_task_item(index, num1, num2, res);
                current->next = actual;
                current = actual;
            }
        }
    }
    fclose(file);
    return root;
}

/**
 * Elmenti a szumláció után a szimulációnál kapott eredményeket egy fájlba
 * @param file_name A fájl neve
 * @param data Eredményadatok
 * @return Sikeres-e a mentés
 */
bool save_simulation_res_data(char* file_name, TaskItem* data) {
    FILE* file;
    strcat(file_name, ".csv");
    file = fopen(file_name, "w");
    if (file == NULL) {
        fclose(file);
        return false;
    }
    fprintf(file, "task_id;in_num1;in_num2;out_num;runtime_ms;worker_num\n");
    while (data != NULL) {
        TaskItemRes* res = data->res;
        fprintf(file, "%d;%d;%d;%d;%lf;%d\n", data->id, data->num1, data->num2,
            res->res_num, res->runtime_ms, res->worker_num);
        data = data->next;
    }
    fclose(file);
    return true;
}

