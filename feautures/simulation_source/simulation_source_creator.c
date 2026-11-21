#include <stdio.h>
#include <string.h>
#include "../../debugmalloc.h"
#include "../data.h"
#include "../file_manager/file_manager.h"
#include "../data/data_manager.h"

/**
 * Szimulációs adatokat készít, folyamatosan kéri be  a felhasználótól a szimulációs adatokat,
 * amíg -1-et nem ír be a felahsználó, ezeket elmenti a memóriába egy láncolt listába.
 * A végén elkér a felhasználótól egy fájlnevet majd elmenti.
 */
void create_simulation_source_file() {
    TaskItem* tasks = NULL;
    TaskItem* current = NULL;
    int index = 0;
    int num1 = 0;
    int num2 = 0;
    while (num1 != - 1) {
        printf("Adj meg két pozitív egész számot az alábbi formátumban: szám1;szám2\n");
        printf("Add meg a számot, vagy írj be -1-t a kilépéshez: ");
        int scanned_count = scanf("%d;%d", &num1, &num2);
        while (getchar() != '\n');
        switch (scanned_count) {
            case 2:
                if (num1 > 0 && num2 > 0) {
                    TaskItem* res = create_task_item(index, num1, num2, NULL);
                    if (tasks == NULL) {
                        tasks = res;
                        current = tasks;
                    } else {
                        current->next = res;
                        current = current->next;
                    }
                    index++;
                } else {
                    printf("A megadatott bemeneti értékek nem pozitívak!\n");
                }
                break;
            case 1:
                if (num1 != -1) {
                    printf("Hibás formétum, használd az alábbi formátumot: szám1;szám2\n");
                } else if (tasks != NULL) {
                    /**
                     * Forrás: https://zetcode.com/clang/getline/
                    **/
                    size_t save_len = 0;
                    ssize_t read = 0;
                    char* file_name = NULL;

                    printf("Add meg a menteni kívánt fájl nevét kiterjesztések nélkül: ");
                    read = getline(&file_name, &save_len, stdin);
                    if (read > 0 && file_name[read - 1] == '\n') {
                        file_name[read - 1] = '\0';
                    }
                    if (save_simualtion_tasks_source(file_name, tasks)) {
                        printf("A fájl mentése sikeres!\n");
                    } else {
                        printf("A fájl mentése sikertelen\n");
                    }
                }
                break;
            default:
                printf("Hibás formétum, használd az alábbi formátumot: szám1;szám2\n");
        }
    }
    free_linked_list(tasks);
}