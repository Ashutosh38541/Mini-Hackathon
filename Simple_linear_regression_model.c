#include <stdio.h>

#define N 10

double predict(double w, double b, double x) 
{
    return w * x + b;
}

double cost(double pred[], double price[], int n) 
{
    double sum = 0;
    for (int i = 0; i < n; i++) 
    {
        double error = pred[i] - price[i];
        sum += error * error;
    }
    return sum / (2 * n);
}

void regression(double size[], double price[], int n, double *w, double *b, double alpha, int iterations) 
{
    double pred[N];

    for (int it = 0; it < iterations; it++) 
    {
        double dj_dw = 0;
        double dj_db = 0;

        for (int i = 0; i < n; i++) 
        {
            pred[i] = predict(*w, *b, size[i]);
            double error = pred[i] - price[i];
            dj_dw += error * size[i];
            dj_db += error;
        }

        dj_dw /= n;
        dj_db /= n;

        *w = *w - alpha * dj_dw;
        *b = *b - alpha * dj_db;

        if (it % 100 == 0) 
        {
            printf("Iteration %d  Cost: %f\n", it, cost(pred, price, n));
        }
    }
}

int main(void) 
{
    double size[N] = {650, 800, 950, 1100, 1250, 1400, 1600, 1800, 2000, 2200};
    double price[N] = {70, 85, 98, 115, 128, 142, 160, 178, 198, 215};

    double w = 0;
    double b = 0;

    regression(size, price, N, &w, &b, 0.0000001, 1000);

    printf("w: %f  b: %f\n", w, b);

    double new_size = 1500;
    printf("Predicted price for %f sq ft: %fk\n", new_size, predict(w, b, new_size));

    return 0;
}