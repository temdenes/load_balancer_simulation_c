#include <stdio.h>
#include "../data.h"
#include <stdbool.h>
#include <string.h>
#include <stdlib.h>
#include "../../debugmalloc.h"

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
        return NULL;
    }
    if (!strcmp(elso_sor, "task_id;num1;num2") && !strcmp(elso_sor, "task_id;num1;num2\n")) {
        return NULL;
    }
    TaskItem* root = NULL;
    TaskItem* current = NULL;
    char line[150];
    while (fgets(line, 150, file)) {
        int index, num1, num2;
        if (sscanf(line, "%d;%d;%d", &index, &num1, &num2) == 3) {
            if (root == NULL) {
                root = (TaskItem*) malloc(sizeof(TaskItem));
                if (root == NULL) {
                    return root;
                }
                root->id = index;
                root->num1 = num1;
                root->num2 = num2;
                current = root;
            } else {
                TaskItem *actual;
                actual = (TaskItem*) malloc(sizeof(TaskItem));
                if (actual == NULL) {
                    return root;
                }
                actual->id = index;
                actual->num1 = num1;
                actual->num2 = num2;
                current->next = actual;
                current = actual;
            }
        }
    }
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
    char elso_sor[21];
    if (fgets(elso_sor, 21, file) == NULL ) {
        fclose(file);
        return NULL;
    }
    if (!strcmp(elso_sor, "task_id;in_num1;in_num2;out_num;runtime_ms;worker_num")
        && !strcmp(elso_sor, "task_id;in_num1;in_num2;out_num;runtime_ms;worker_num\n")) {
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
                root = (TaskItem*) malloc(sizeof(TaskItem));
                if (root == NULL) {
                    fclose(file);
                    return root;
                }
                res = (TaskItemRes*) malloc(sizeof(TaskItemRes));
                if (res == NULL) {
                    fclose(file);
                    return root;
                }
                root->id = index;
                root->num1 = num1;
                root->num2 = num2;
                res->res_num = res_num;
                res->runtime_ms = runtime_ms;
                res->worker_num = worker_num;
                root->res = res;
                current = root;
            } else {
                TaskItem *actual;
                actual = (TaskItem*) malloc(sizeof(TaskItem));
                if (actual == NULL) {
                    fclose(file);
                    return root;
                }
                res = (TaskItemRes*) malloc(sizeof(TaskItemRes));
                if (res == NULL) {
                    free(actual);
                    fclose(file);
                    return root;
                }
                root->id = index;
                root->num1 = num1;
                root->num2 = num2;

                res->res_num = res_num;
                res->runtime_ms = runtime_ms;
                res->worker_num = worker_num;
                root->res = res;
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
    file = fopen(file_name, "w");

}

