#include <omp.h>
#include <stdio.h>
#include <stdlib.h>

void matrix_multiply(int rows, int cols);

int main()
{
    int matrix_sizes[] = { 100, 400, 1600, 3200 };
    int num_sizes = sizeof(matrix_sizes) / sizeof(matrix_sizes[0]);
    printf("\n");
    printf("+------------+------------+------------+------------+------------+\n");
    printf("| %10s | %10s | %10s | %10s | %10s |\n","MatrixSize", "1 Thread", "2 Thread", "4 Thread", "8 Thread" );
    printf("+------------+------------+------------+------------+------------+\n");

    for (int i = 0; i < num_sizes; i++)
    {
        matrix_multiply(matrix_sizes[i], matrix_sizes[i]);
    }

    printf("+------------+------------+------------+------------+------------+\n");
    return 0;
}

void matrix_multiply(int rows, int cols)
{
    int i, j, k;
    
    int **matrix1 = (int **)malloc(rows * sizeof(int *));
    int **matrix2 = (int **)malloc(rows * sizeof(int *));
    int **result = (int **)malloc(rows * sizeof(int *));
    
    for (i = 0; i < rows; i++)
    {
        matrix1[i] = (int *)malloc(cols * sizeof(int));
        matrix2[i] = (int *)malloc(cols * sizeof(int));
        result[i] = (int *)malloc(cols * sizeof(int));
    }

    #pragma omp parallel for collapse(2)
    for (i = 0; i < rows; i++)
    {
        for (j = 0; j < cols; j++)
        {
            matrix1[i][j] = rand() % 100;  
            matrix2[i][j] = rand() % 100;
            result[i][j] = 0; 
        }
    }

    int num_threads[] = {1, 2, 4, 8};
    double times[4]; 

    for (int t = 0; t < 4; t++)
    {
        double start_time = omp_get_wtime();  
        omp_set_num_threads(num_threads[t]);  

        #pragma omp parallel for collapse(2) schedule(static)
        for (i = 0; i < rows; i++)
        {
            for (j = 0; j < cols; j++)
            {
                int sum = 0;
                #pragma omp simd reduction(+:sum)
                for (k = 0; k < cols; k++)
                {
                    sum += matrix1[i][k] * matrix2[k][j];
                }

                result[i][j] = sum; 
            }
        }

        double end_time = omp_get_wtime();
        times[t] = end_time - start_time; 
    }

    printf("| %10d | %10.6f | %10.6f | %10.6f | %10.6f |\n", 
            rows, times[0], times[1], times[2], times[3]);
}
