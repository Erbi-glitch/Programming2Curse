#include <stdio.h>

int main() {
    double eps;
    scanf("%lf", &eps);

    double x;
    while (scanf("%lf", &x) == 1) {
        if (x == 0.0) {
            printf("%f\n", 0.0);
            printf("%g\n", 0.0);
            printf("%e\n", 0.0);
            printf("%.10g\n\n", 0.0);
            continue;
        }

        double current = 1.0;
        double next;
         
        do {
            next = (current + x / current) / 2.0;
            if (next == current)
                break;
            current = next;
        } while (current - (current + x / current) / 2.0 >= eps ||
                 (current + x / current) / 2.0 - current >= eps);

        printf("%f\n", next);
        printf("%g\n", next);
        printf("%e\n", next);
        printf("%.10g\n\n", next);
    }

    return 0;
}