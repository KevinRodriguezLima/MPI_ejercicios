#include <stdio.h>
#include <stdlib.h>
#include <mpi.h>
#include <time.h>

int main(int argc, char* argv[]) {
    int my_rank, comm_sz;
    int partner, msg = 1;
    int reps = 10000; // número de repeticiones del ping-pong
    clock_t start, end;
    double cpu_time_used;

    MPI_Init(&argc, &argv);
    MPI_Comm_rank(MPI_COMM_WORLD, &my_rank);
    MPI_Comm_size(MPI_COMM_WORLD, &comm_sz);

    if (comm_sz != 2) {
        if (my_rank == 0) {
            printf("Este programa necesita exactamente 2 procesos.\n");
        }
        MPI_Finalize();
        return 0;
    }

    if (my_rank == 0) {
        start = clock();
        for (int i = 0; i < reps; i++) {
            MPI_Send(&msg, 1, MPI_INT, 1, 0, MPI_COMM_WORLD); // ping
            MPI_Recv(&msg, 1, MPI_INT, 1, 0, MPI_COMM_WORLD, MPI_STATUS_IGNORE); // pong
        }
        end = clock();
        cpu_time_used = ((double)(end - start)) / CLOCKS_PER_SEC;
        printf("Tiempo total ping-pong con %d repeticiones: %f segundos\n", reps, cpu_time_used);
        printf("Tiempo promedio por ping-pong: %e segundos\n", cpu_time_used / reps);
    } else {
        for (int i = 0; i < reps; i++) {
            MPI_Recv(&msg, 1, MPI_INT, 0, 0, MPI_COMM_WORLD, MPI_STATUS_IGNORE); // recibe ping
            MPI_Send(&msg, 1, MPI_INT, 0, 0, MPI_COMM_WORLD); // responde pong
        }
    }

    MPI_Finalize();
    return 0;
}
