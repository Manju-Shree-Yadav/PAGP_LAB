#include <stdio.h>
#include <stdlib.h>
#include <mpi.h>

#define SEED 3655942  
#define ROOT 0       

int main(int argc, char *argv[]){
    MPI_Init(&argc, &argv);

    int rank, size;
    
    MPI_Comm_rank(MPI_COMM_WORLD, &rank);
    
    MPI_Comm_size(MPI_COMM_WORLD, &size);

    int n = 100000; 

    double t;

    if (rank == ROOT)
    {
        t = MPI_Wtime();
    }

    int count = 0;     
    int red_count = 0; 

    srand(SEED + rank);

    for (int i = 0; i < n / size; i++)
    {
        double x = (double)rand() / RAND_MAX; 
        double y = (double)rand() / RAND_MAX; 
        double z = x * x + y * y;           

        if (z <= 1.0)
            count++;
    }

    MPI_Reduce(&count, &red_count, 1, MPI_INT, MPI_SUM, ROOT, MPI_COMM_WORLD);
    
    if (rank == ROOT)
    {
        t = MPI_Wtime() - t;

        double pi = (double)red_count / n * 4;

        printf("Time taken: %f seconds\n", t);
        printf("Number of MPI processes: %d\n", size);
        printf("Total number of trials: %d\n", n);
        printf("Estimated value of Pi: %f\n", pi);
    }

    MPI_Finalize();
    return 0;
}
