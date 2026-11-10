#include <stdio.h>
#include <pthread.h>
#include <sys/sysctl.h>
#include "simulator.h"
#include "../file_manager/file_manager.h"
#include "../../debugmalloc.h"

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
            while (getchar() != '\n')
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

void* thread_workflow(void *args) {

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
        printf("%s", file_name);
        if (read > 0 && file_name[read - 1] == '\n') {
            file_name[read - 1] = '\0';
        }
        tasks = load_simulation_source_data(file_name);
    } while (tasks == NULL);
    TaskItem* current = tasks;

    int core_count = 0;
    size_t size = sizeof(core_count);
    pthread_t thread;

    sysctlbyname("hw.physicalcpu", &core_count, &size, NULL, 0);
    for (int i = 1; i <= core_count; i++) {
        // pthread_create(&thread)
    }
    printf("%d\n", core_count);
}
