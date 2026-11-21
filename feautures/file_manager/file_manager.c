#include <stdio.h>
#include "../data.h"
#include <stdbool.h>
#include <string.h>
#include <stdlib.h>
#include "../../debugmalloc.h"
#include "../data/data_manager.h"

/**
 * Betölti az adatokat egy láncolt listába, az álaltunk megadott helyről
 * @param file_name Fájl név/fájl elérési út ahonnan ahonnan be akarjuk tölteni az adatokat
 * @return Egy láncolt lista, mely visszadja az összes adatot ami helyesen volt benne a fájlba
 */
TaskItem* load_simulation_source_data(char* file_name) {
    FILE* file;
    file = fopen(file_name, "r");
    if (file == NULL) {
        printf("A fájl nem található vagy nem nyitható meg!\n");
        return NULL;
    }
    char elso_sor[21];
    if (fgets(elso_sor, 21, file) == NULL ) {
        fclose(file);
        printf("Hiba: A fájl üres vagy nem olvasható!\n");
        return NULL;
    }
    if (strcmp(elso_sor, "task_id;num1;num2") != 0 && strcmp(elso_sor, "task_id;num1;num2\n") != 0) {
        fclose(file);
        printf("Hibás formátum, ezt a fájlt nem lehet beolvasni!\n");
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
    FILE* file;
    int len = strlen(file_name);
    // Chechkolja hogy .csv végződésű, ha nem akkor beteszi mögé a .csv-t
    if (len < 4 || strcmp(file_name + len - 4, ".csv") != 0) {
        strcat(file_name, ".csv");
    }
    file = fopen(file_name, "w");
    if (file == NULL) {
        fclose(file);
        return false;
    }
    fprintf(file, "task_id;num1;num2\n");
    while (data != NULL) {
        TaskItemRes* res = data->res;
        fprintf(file, "%d;%d;%d\n", data->id, data->num1, data->num2);
        data = data->next;
    }
    fclose(file);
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
    int len = strlen(file_name);
    // Chechkolja hogy .csv végződésű, ha nem akkor beteszi mögé a .csv-t
    if (len < 4 || strcmp(file_name + len - 4, ".csv") != 0) {
        strcat(file_name, ".csv");
    }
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

