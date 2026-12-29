#include <stdio.h>
int ostatok(int a, int b) {
    while (a >= b) {
        a = a - b;
    }
    return a;
}
int proverka_na_p(int chislo) {
    if (chislo <= 1) return 0;
    for (int i = 2; i < chislo; i++) {
        if (ostatok(chislo, i) == 0) {
            return 0;
        }
    }
    return 1;
}
int main() {
    int x;
    if (scanf("%d", &x) != 1) {
        printf("n/a");
        return 0;
    }
    if (x < 0) {
        x = -x;
    }
    int max_del = 0;
    for (int i = x; i >= 2; i--) {
        if (ostatok(x, i) == 0 && proverka_na_p(i) == 1) {
            max_del = i;
            break;
        }
    }
    if (max_del == 0) {
        printf("n/a");
    } else {
        printf("%d", max_del);
    }
    return 0;
}
