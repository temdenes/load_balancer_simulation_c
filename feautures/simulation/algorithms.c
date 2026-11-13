#include <stdbool.h>

/**
 * Megnézi hogy az adott szám prím-e
 * @param num A szám aminek meg akarjuk nézni hogy prím-e
 * @return Az adott szám prím-e
 */
static bool is_prime(int num) {
    if (num < 2) {
        return false;
    }
    if (num == 2) {
        return true;
    }
    if (num % 2 == 0) {
        return false;
    }
    for (int i = 3; i <= num / i; i += 2) {
        if (num % i == 0) {
            return false;
        }
    }
    return true;
}

/**
 * Megszámolja hogy hány prímszám van az adott tartományon belül, fontos hogy a taromány végét is beleveszi.
 * A számoknál leelnőrzi még hoyg a két szám közül melyik a kisebb és melyik a nagyobb
 * @param num1 Az egyik szélsőérték az adott tarományból
 * @param num2 Az másik szélsőérték az adott tarományból
 * @return Prímszámok száma az adott tartományban
 */
int count_primes_interval(int num1, int num2) {
    int count = 0;
    int end = num1 < num2 ? num2 : num1;
    for (int start = num1 < num2 ? num1 : num2; start <= end; start++) {
        if (is_prime(start)) {
            count++;
        }
    }
    return count;
}

/**
 * Rekurzív függvény mely két szám legnagyobb közös osztóját számolja ki
 * @param num1 Az egyik szám aminek meg akarjuk tundi az lko-t
 * @param num2 A másik szám aminek meg akarjuk tundi az lko-t
 * @return Visszaadja a két szám legnagyobb közös osztóját
 */
int get_gcd(int num1, int num2) {
    if (num2 == 0) {
        return num1;
    }
    return get_gcd(num2, num1 % num2);
}

