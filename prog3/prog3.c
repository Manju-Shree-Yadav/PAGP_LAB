#include <stdio.h>
#include <stdlib.h>
#include <math.h>
#include <stdbool.h>
#include <omp.h>

/* --------------------------------------------------
   1. BASIC (CACHE UNFRIENDLY) SIEVE
-------------------------------------------------- */
long basic_sieve(long n)
{
    bool *is_composite = calloc(n + 1, sizeof(bool));
    long count = 0;
    long limit = sqrt(n);

    for (long i = 2; i <= limit; i++)
    {
        if (!is_composite[i])
        {
            for (long j = i * i; j <= n; j += i)
                is_composite[j] = true;
        }
    }

    for (long i = 2; i <= n; i++)
        if (!is_composite[i])
            count++;

    free(is_composite);
    return count;
}

/* --------------------------------------------------
   2. CACHE FRIENDLY (SEGMENTED) SIEVE
-------------------------------------------------- */
long segmented_sieve(long n)
{
    long limit = sqrt(n);
    bool *small = calloc(limit + 1, sizeof(bool));
    long *primes = malloc(limit * sizeof(long));
    long prime_count = 0;
    long count = 0;

    // Small sieve
    for (long i = 2; i <= limit; i++)
    {
        if (!small[i])
        {
            primes[prime_count++] = i;
            for (long j = i * i; j <= limit; j += i)
                small[j] = true;
        }
    }
    count = prime_count;

    // Segments
    for (long start = limit + 1; start <= n; start += limit)
    {
        long end = start + limit - 1;
        if (end > n) end = n;

        bool *segment = calloc(end - start + 1, sizeof(bool));

        for (long i = 0; i < prime_count; i++)
        {
            long p = primes[i];
            long first = ((start + p - 1) / p) * p;

            for (long j = first; j <= end; j += p)
                segment[j - start] = true;
        }

        for (long i = 0; i <= end - start; i++)
            if (!segment[i])
                count++;

        free(segment);
    }

    free(small);
    free(primes);
    return count;
}

/* --------------------------------------------------
   3. PARALLEL SIEVE (OPENMP)
-------------------------------------------------- */
long parallel_sieve(long n)
{
    long limit = sqrt(n);
    bool *small = calloc(limit + 1, sizeof(bool));
    long *primes = malloc(limit * sizeof(long));
    long prime_count = 0;
    long count = 0;

    // Small sieve (sequential)
    for (long i = 2; i <= limit; i++)
    {
        if (!small[i])
        {
            primes[prime_count++] = i;
            for (long j = i * i; j <= limit; j += i)
                small[j] = true;
        }
    }
    count = prime_count;

	#pragma omp parallel for reduction(+ : count)
    for (long start = limit + 1; start <= n; start += limit)
    {
        long end = start + limit - 1;
        if (end > n) end = n;

        bool *segment = calloc(end - start + 1, sizeof(bool));

        for (long i = 0; i < prime_count; i++)
        {
            long p = primes[i];
            long first = ((start + p - 1) / p) * p;

            for (long j = first; j <= end; j += p)
                segment[j - start] = true;
        }

        for (long i = 0; i <= end - start; i++)
            if (!segment[i])
                count++;

        free(segment);
    }

    free(small);
    free(primes);
    return count;
}

/* --------------------------------------------------
   MAIN
-------------------------------------------------- */
int main()
{
    long input[] = {1000000, 10000000, 100000000};

    printf("\nSieve of Eratosthenes – Prime Count\n");
    printf("=================================\n\n");

    printf("+------------+----------------+----------------+----------------+\n");
    printf("|   N (M)    |   Basic (s)    |  Segmented(s) | Parallel (s)  |\n");
    printf("+------------+----------------+----------------+----------------+\n");

    for (int i = 0; i < 3; i++)
    {
        long n = input[i];
        double t1, t2, t3;
        double start, end;

        start = omp_get_wtime();
        long r1 = basic_sieve(n);
        end = omp_get_wtime();
        t1 = end - start;

        start = omp_get_wtime();
        long r2 = segmented_sieve(n);
        end = omp_get_wtime();
        t2 = end - start;

        start = omp_get_wtime();
        long r3 = parallel_sieve(n);
        end = omp_get_wtime();
        t3 = end - start;

        printf("%8ld | %8ld | %8.5f | %8.5f | %8.5f |\n",
               n / 1000000, r1,t1, t2, t3);
    }

    printf("+------------+----------------+----------------+----------------+\n");
    return 0;
}

