#include <stdio.h>
#include <pthread.h>
#include <sys/sysctl.h>
#include <time.h>
#include "simulator.h"
#include "../file_manager/file_manager.h"
#include "../../debugmalloc.h"
#include "algorithms.h"
#include "../data/data_manager.h"
#include "../viewer/viewer.h"

/**
 * A feladatok Pool struktúrája, ennek átadásávla tudják lockolni
 * és léptetni hoyg aktuálisan hoyg állnak a feladatokkal
 * @param actual A hátralévő feladatok láncolt listában
 * @param lock A zároláshoz szükséges lock, az olvasás vagy léptetés miatt hibák elkerülésére
 */
typedef struct Quee {
    TaskItem* actual;
    pthread_mutex_t lock;
} Quee;

/**
 * A szálnak átadott alapvető adatok
 * @param id Szál azonosítója
 * @param quee Feladatok pool
 * @param type A végrehajtani kívánt algoritmusnak a típusa
 */
typedef struct ThreadData {
    int id;
    Quee* quee;
    SimulationType type;
} ThreadData;

static void start_simulation(SimulationType type);

/**
 * Szimulációs menü, menüpont választással
 */
void simulation_menu() {
    int menupont = 0;

    while (menupont != -1) {
        printf("Kérlek válassz mely szimulációs műveltet szeretnéd használni a futtatáskor!:\n");
        printf("[1] Prímszámok megszámolása\n");
        printf("[2] Legnagyobb közös osztó\n");
        printf("[-1] Kilépés\n");
        if (scanf("%d", &menupont) != 1) {
            printf("Hiba: Kérlek, csak számot adj meg!\n");
            while (getchar() != '\n');
            menupont = 0;
        } else {
            while (getchar() != '\n');
            switch (menupont) {
                case 1:
                    start_simulation(COUNT_PRIMES);
                    break;
                case 2:
                    start_simulation(GCD);
                    break;
                case -1:
                    break;
                default:
                    printf("Hibás menüpont!\n");
                    break;
            }
        }
    }
}

void* thread_workflow(void *data) {
    ThreadData* thread_data;
    thread_data = (ThreadData*) data;
    while (1) {
        pthread_mutex_lock(&thread_data->quee->lock);
        if (thread_data->quee->actual != NULL) {
            TaskItem* current_task = thread_data->quee->actual;
            thread_data->quee->actual = thread_data->quee->actual->next;
            pthread_mutex_unlock(&thread_data->quee->lock);
            clock_t start = clock();
            int res_num = thread_data->type ==  COUNT_PRIMES ?
                count_primes_interval(current_task->num1, current_task->num2) :
                get_gcd(current_task->num1, current_task->num2);
            clock_t end = clock();
            double runtime_ms = ((double)(end - start) / CLOCKS_PER_SEC) * 1000.0;
            TaskItemRes* res;
            res = (TaskItemRes*) malloc(sizeof(TaskItemRes));
            res->res_num = res_num;
            res->worker_num = thread_data->id+1;
            res->runtime_ms = runtime_ms;
            current_task->res = res;
        } else {
            pthread_mutex_unlock(&thread_data->quee->lock);
            break;
        }
    }
    free(thread_data);
    pthread_exit(NULL);
}

/**
 * A szimulációs eredmény menü, lehet választani, a mentés, megtekintés és kilépés közt a menüből
 * @param tasks A szimulációs eredményeknek a káncolt listája
 */
static void simulation_res_menu(TaskItem* tasks) {
    char* file_name = NULL;
    int selection_menu = 0;
    while (selection_menu != -1) {
        printf("[1]  Szimuláció mentése\n");
        printf("[2]  Szimulációs adatok megtekintése\n");
        printf("[-1] Kilépés a szimlációból\n");
        printf("Kérjük válassz a fentebbi menüpontok közül: ");
        scanf("%d", &selection_menu);
        while (getchar() != '\n');
        /**
        * Forrás: https://zetcode.com/clang/getline/
        **/
        size_t save_len = 0;
        ssize_t read = 0;
        switch (selection_menu) {
            case 1:
                printf("Add meg a menteni kívánt fájl nevét kiterjesztések nélkül: ");
                read = getline(&file_name, &save_len, stdin);
                if (read > 0 && file_name[read - 1] == '\n') {
                    file_name[read - 1] = '\0';
                }
                if (save_simulation_res_data(file_name, tasks)) {
                    printf("A fájl mentése sikeres!\n");
                } else {
                    printf("A fájl mentése sikertelen\n");
                }
                break;
            case 2:
                view_res_data(tasks);
                break;
            case -1:
                break;
            default:
                printf("Hibás menüpont!\n");
        }
    }
}

/**
 * Elindítja a szimulációt
 * Bekéri a fájlt, betölti a fájlból az adatokat
 * Lekrédezi a számítógép magajainak számát,
 * elindítja a masgszámtól függően a szálakat és kezelei azokat
 * @param type Szimuláció futtatási típusa
 */
static void start_simulation(SimulationType type) {
    char *file_name = NULL;
    TaskItem* tasks = NULL;
    do {
        /**
         * Forras: https://zetcode.com/clang/getline/
        **/
        size_t len = 0;
        ssize_t read;

        printf("Add meg a csv forrás fájlt: ");
        read = getline(&file_name, &len, stdin);
        if (read > 0 && file_name[read - 1] == '\n') {
            file_name[read - 1] = '\0';
        }
        tasks = load_simulation_source_data(file_name);
    } while (tasks == NULL);
    pthread_mutex_t mutex = PTHREAD_MUTEX_INITIALIZER;
    Quee* quee;
    quee = (Quee*) malloc(sizeof(Quee));
    quee->lock = mutex;
    quee->actual = tasks;

    int core_count = 0;
    size_t size = sizeof(core_count);

    /** Források a cpu magok lekéréséhez:
     *  https://developer.apple.com/documentation/kernel/1387446-sysctlbyname
     *  https://developer.apple.com/documentation/kernel/1387446-sysctlbyname/determining_system_capabilities
    */
    sysctlbyname("hw.physicalcpu", &core_count, &size, NULL, 0);
    // Részben forrás a thread kezeléshez: https://www.tutorialspoint.com/article/posix-threads-in-os
    pthread_t thread[core_count];
    int created_thread_count = 0;
    for (int i = 0; i < core_count; i++) {
        ThreadData* thread_data;
        thread_data = malloc(sizeof(ThreadData));
        thread_data->id = i;
        thread_data->quee = quee;
        thread_data->type = type;
        if (pthread_create(&thread[i], NULL, thread_workflow, (void*)thread_data)) {
            free(thread_data);
            break;
        }
        created_thread_count++;
    }
    for (int i = 0; i < created_thread_count; i++) {
        pthread_join(thread[i], NULL);
    }
    free(quee);
    simulation_res_menu(tasks);
    free_linked_list(tasks);
}
