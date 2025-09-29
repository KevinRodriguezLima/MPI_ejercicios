#include <stdio.h>
#include <stdlib.h>
#include <mpi.h>

int get_bin(float x, float min_val, int bins, float width) {
    int pos = (int)((x - min_val) / width);
    if (pos >= bins) pos = bins - 1;
    return pos;
}

int main(int argc, char* argv[]) {
    int my_rank, comm_sz;
    int n = 20;
    float valores[20] = {1.3, 2.9, 0.4, 0.3, 1.3, 4.4, 1.7, 0.4, 3.2, 0.3,
                         4.9, 2.4, 3.1, 4.4, 3.9, 0.4, 4.2, 4.5, 4.9, 0.9};

    float minimo = 0.0, maximo = 5.0;
    int bins = 5;
    float ancho = (maximo - minimo) / bins;

    int* total_bins = NULL;
    int* local_bins = NULL;

    MPI_Init(&argc, &argv);
    MPI_Comm_rank(MPI_COMM_WORLD, &my_rank);
    MPI_Comm_size(MPI_COMM_WORLD, &comm_sz);

    double t0 = MPI_Wtime();

    MPI_Bcast(valores, n, MPI_FLOAT, 0, MPI_COMM_WORLD);

    int chunk = n / comm_sz;
    int ini = my_rank * chunk;
    int fin = (my_rank == comm_sz - 1) ? n : ini + chunk;

    local_bins = (int*)calloc(bins, sizeof(int));
    if (my_rank == 0) total_bins = (int*)calloc(bins, sizeof(int));

    for (int i = ini; i < fin; i++) {
        int b = get_bin(valores[i], minimo, bins, ancho);
        local_bins[b]++;
    }

    MPI_Reduce(local_bins, total_bins, bins, MPI_INT, MPI_SUM, 0, MPI_COMM_WORLD);

    double t1 = MPI_Wtime();

    if (my_rank == 0) {
        for (int j = 0; j < bins; j++) {
            printf("Bin %d: %d\n", j, total_bins[j]);
        }
        printf("Tiempo: %f s\n", t1 - t0);
        free(total_bins);
    }

    free(local_bins);
    MPI_Finalize();
    return 0;
}
