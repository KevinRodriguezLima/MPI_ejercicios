#include <stdio.h>
#include <stdlib.h>
#include <mpi.h>
#include <time.h>
#include <unistd.h>

int main(int argc, char* argv[]) {
    int my_rank, comm_sz;
    long long int number_of_tosses = 0, local_tosses;
    long long int number_in_circle = 0, local_in_circle = 0;
    double x, y, distance_squared, pi_estimate;
    char hostname[256];

    MPI_Init(&argc, &argv);
    MPI_Comm_rank(MPI_COMM_WORLD, &my_rank);
    MPI_Comm_size(MPI_COMM_WORLD, &comm_sz);
    gethostname(hostname, sizeof(hostname));

    if (my_rank == 0) {
        if (argc != 2) {
            printf("Uso: mpirun -np <procesos> ./pi <número_de_tiros>\n");
            MPI_Abort(MPI_COMM_WORLD, 1);
        }
        number_of_tosses = atoll(argv[1]);
    }

    MPI_Bcast(&number_of_tosses, 1, MPI_LONG_LONG_INT, 0, MPI_COMM_WORLD);
    local_tosses = number_of_tosses / comm_sz;

    MPI_Barrier(MPI_COMM_WORLD);
    printf("Proceso %d en %s hará %lld lanzamientos\n", my_rank, hostname, local_tosses);
    fflush(stdout);

    srand(time(NULL) + my_rank * 100);

    for (long long int toss = 0; toss < local_tosses; toss++) {
        x = (double)rand() / RAND_MAX * 2.0 - 1.0;
        y = (double)rand() / RAND_MAX * 2.0 - 1.0;
        distance_squared = x*x + y*y;
        if (distance_squared <= 1.0) {
            local_in_circle++;
        }
    }

    MPI_Reduce(&local_in_circle, &number_in_circle, 1, MPI_LONG_LONG_INT, MPI_SUM, 0, MPI_COMM_WORLD);

    if (my_rank == 0) {
        pi_estimate = 4.0 * (double) number_in_circle / ((double) number_of_tosses);
        printf("Estimación de π con %lld lanzamientos = %f\n", number_of_tosses, pi_estimate);
        fflush(stdout);
    }

    MPI_Finalize();
    return 0;
}

