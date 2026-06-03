#include <stdio.h>
#include <mpi.h>

int main(int argc, char *argv[]) {

    int rank;
    int size;
    int valor = 100;

    MPI_Status status;

    // Inicializar MPI
    MPI_Init(&argc, &argv);

    // Obtener identificador del proceso
    MPI_Comm_rank(MPI_COMM_WORLD, &rank);

    // Obtener cantidad total de procesos
    MPI_Comm_size(MPI_COMM_WORLD, &size);

    if(rank == 0) {

        MPI_Send(&valor,
                 1,
                 MPI_INT,
                 1,
                 0,
                 MPI_COMM_WORLD);

        printf("Proceso %d envio el valor %d\n",
               rank,
               valor);
    }

    else if(rank == 1) {

        MPI_Recv(&valor,
                 1,
                 MPI_INT,
                 0,
                 0,
                 MPI_COMM_WORLD,
                 &status);

        printf("Proceso %d recibio el valor %d desde el proceso %d\n",
               rank,
               valor,
               status.MPI_SOURCE);
    }

    MPI_Finalize();

    return 0;
}
