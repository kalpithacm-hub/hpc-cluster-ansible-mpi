#include <mpi.h>
#include <stdio.h>
#include <stdlib.h>
#include <time.h>

int main(int argc, char** argv) {
    MPI_Init(&argc, &argv);
    int rank, size;
    MPI_Comm_rank(MPI_COMM_WORLD, &rank);
    MPI_Comm_size(MPI_COMM_WORLD, &size);

    long N = 200000000;
    long local_n = N / size;
    long start = rank * local_n;
    long end = start + local_n;

    double start_time = MPI_Wtime();
    double local_sum = 0;
    for (long i = start; i < end; i++) {
        local_sum += i;
    }
    double total_sum = 0;
    MPI_Reduce(&local_sum, &total_sum, 1, MPI_DOUBLE, MPI_SUM, 0, MPI_COMM_WORLD);
    double end_time = MPI_Wtime();

    if (rank == 0) {
        printf("Total Sum = %.0f\n", total_sum);
        printf("Parallel Time = %.2f sec with %d processes\n", end_time - start_time, size);
    }
    MPI_Finalize();
    return 0;
}
