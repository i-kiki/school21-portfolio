#include <math.h>
#include <stdio.h>
#define PI 3.14159265358979323846

int main() {
    double step = (PI * 2) / 41.0;

    for (int i = 0; i <= 41; i++) {
        double x = -PI + i * step;

        double y1 = 1.0 / (1.0 + x * x);

        double inner_bernoulli = sqrt(1.0 + 4.0 * x * x) - x * x - 1.0;

        printf("%.7f | %.7f | ", x, y1);

        if (inner_bernoulli >= 0.0) {
            printf("%.7f | ", sqrt(inner_bernoulli));
        } else {
            printf("- | ");
        }

        if (x * x > 1e-10) {
            printf("%.7f\n", 1.0 / (x * x));
        } else {
            printf("-\n");
        }
    }

    return 0;
}
