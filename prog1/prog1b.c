#include <omp.h>
#include <stdio.h>
#include <stdlib.h>

#define SEED 35791246  

void calculate_pi(int n, int num_threads[], int num_threads_size, int result);

int main()
{
    int niter[] = {10000, 100000, 1000000, 10000000};

    int num_threads[] = {1, 2, 4, 8};
    
    int num_threads_size = sizeof(num_threads) / sizeof(num_threads[0]);

    int result = 0;  

    printf("\n+--------------+------------+------------+------------+------------+\n");
    printf("|  Input Size  | Thread 1   | Thread 2   | Thread 4   | Thread 8   |\n");
    printf("+--------------+------------+------------+------------+------------+\n");

    for (int iter = 0; iter < sizeof(niter) / sizeof(niter[0]); iter++)
        calculate_pi(niter[iter], num_threads, num_threads_size, result);

    printf("+--------------+------------+------------+------------+------------+\n");

    return 0;
}

void calculate_pi(int n, int num_threads[], int num_threads_size, int result)
{
    double pi_values[num_threads_size]; 
    double times[num_threads_size];  

    for (int j = 0; j < num_threads_size; j++)
    {
        int count = 0; 

        omp_set_num_threads(num_threads[j]);

        double start_time = omp_get_wtime();

        #pragma omp parallel
        {
            int local_count = 0;  

        #pragma omp for
            for (int i = 0; i < n; i++)
            {
                double x = (double)rand() / RAND_MAX;
                double y = (double)rand() / RAND_MAX;

                if (x * x + y * y <= 1)
                    local_count++;
            }

        #pragma omp atomic
            count += local_count;
        }

        pi_values[j] = (double)count / n * 4;

        times[j] = omp_get_wtime() - start_time;
    }

    printf("| %-12d", n);
    for (int j = 0; j < num_threads_size; j++)
    {
            printf(" | %-9.6fs", times[j]);  
            printf(" | %-10.6f", pi_values[j]);   
    } 
    printf(" |\n");
}
