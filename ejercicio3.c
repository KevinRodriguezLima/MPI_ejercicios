#include <stdio.h>
#include <mpi.h>

int main(int argc, char* argv[]) {
    int world_size, my_id;
    int value, temp, step;
    int total = 0;

    MPI_Init(&argc, &argv);
    MPI_Comm_size(MPI_COMM_WORLD, &world_size);
    MPI_Comm_rank(MPI_COMM_WORLD, &my_id);

    double t_inicial = MPI_Wtime();

    value = my_id;

    int max_power = 1;
    while ((max_power << 1) <= world_size) {
        max_power <<= 1;
    }

    if (my_id >= max_power) {
        int destino = my_id - max_power;
        MPI_Send(&value, 1, MPI_INT, destino, 0, MPI_COMM_WORLD);
    } else if (my_id + max_power < world_size) {
        int origen = my_id + max_power;
        MPI_Recv(&temp, 1, MPI_INT, origen, 0, MPI_COMM_WORLD, MPI_STATUS_IGNORE);
        value += temp;
    }

    for (step = 1; step < max_power; step *= 2) {
        if (my_id % (2 * step) == 0) {
            MPI_Recv(&temp, 1, MPI_INT, my_id + step, 0, MPI_COMM_WORLD, MPI_STATUS_IGNORE);
            value += temp;
        } else if (my_id % step == 0) {
            MPI_Send(&value, 1, MPI_INT, my_id - step, 0, MPI_COMM_WORLD);
            break;
        }
    }

    double t_final = MPI_Wtime();

    if (my_id == 0) {
        total = value;
        printf("Resultado de la suma: %d\n", total);
        printf("Duración total: %.6f s\n", t_final - t_inicial);
    }

    MPI_Finalize();
    return 0;
}

