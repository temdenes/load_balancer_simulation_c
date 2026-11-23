#include <stdio.h>
#include "feautures/simulation/simulator.h"
#include "feautures/viewer/viewer.h"
#include "feautures/simulation_source/simulation_source_creator.h"
#include "debugmalloc.h"

int main(void) {
    int menupont = 0;
    while (menupont != -1) {
        printf("Válasz az alábbi menüpontok közül:\n");
        printf("[1] Szimuláció konfigurációs fájl megnyitása\n");
        printf("[2] Új szimulációs adat készítése\n");
        printf("[3] Szimulációs konfigurációs eredmény fájl megnyitása\n");
        printf("[-1] Kilépés  a programból\n");
        if (scanf("%d", &menupont) != 1) {
            printf("Hiba: Kérlek, csak számot adj meg!\n");
            while (getchar() != '\n');
            menupont = 0;
            continue;
        }
        while (getchar() != '\n');
        switch (menupont) {
            case 1:
                simulation_menu();
                break;
            case 2:
                create_simulation_source_file();
                break;
            case 3:
                open_and_and_view_res();
                break;
            case -1:
                printf("Kilépés a programból folyanatban..\n");
                break;
            default:
                printf("Hibás menüpont!\n");
                break;
        }
    }
    return 0;
}
