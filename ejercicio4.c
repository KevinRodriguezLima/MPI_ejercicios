#include <stdio.h>
#include <mpi.h>

int main(int argc, char** argv) {
    int world_size, my_rank;
    int valor, recibido;
    int mask, partner;
    int max_pow2 = 1;

    MPI_Init(&argc, &argv);
    MPI_Comm_size(MPI_COMM_WORLD, &world_size);
    MPI_Comm_rank(MPI_COMM_WORLD, &my_rank);

    valor = my_rank;

    while ((max_pow2 << 1) <= world_size) {
        max_pow2 <<= 1;
    }

    if (my_rank >= max_pow2) {
        int destino = my_rank - max_pow2;
        MPI_Send(&valor, 1, MPI_INT, destino, 0, MPI_COMM_WORLD);
    } else {
        if (my_rank + max_pow2 < world_size) {
            MPI_Recv(&recibido, 1, MPI_INT, my_rank + max_pow2, 0,
                     MPI_COMM_WORLD, MPI_STATUS_IGNORE);
            valor += recibido;
        }

        for (mask = 1; mask < max_pow2; mask <<= 1) {
            partner = my_rank ^ mask;
            MPI_Send(&valor, 1, MPI_INT, partner, 0, MPI_COMM_WORLD);
            MPI_Recv(&recibido, 1, MPI_INT, partner, 0,
                     MPI_COMM_WORLD, MPI_STATUS_IGNORE);
            valor += recibido;
        }

        if (my_rank == 0) {
            printf("Suma global con %d procesos: %d\n", world_size, valor);
        }
    }

    MPI_Finalize();
    return 0;
}
