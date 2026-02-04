#include <mpi.h>
#include <stdio.h>
#include <stdlib.h>

int main(int argc, char* argv[]) {
    int numtasks, rank, portion, i;
    int n = 10;  // Tamaño del vector

    int vectorA[10], vectorB[10];
    int local_sum[10], global_sum[10];

    MPI_Init(&argc, &argv);
    MPI_Comm_size(MPI_COMM_WORLD, &numtasks); // Número de procesos
    MPI_Comm_rank(MPI_COMM_WORLD, &rank);     // Rank del proceso

    // Inicialización de los vectores en el proceso maestro (rank 0)
    if (rank == 0) {
        for (i = 0; i < n; i++) {
            vectorA[i] = i + 1;
            vectorB[i] = i + 1;
        }

        printf("Vector A: ");
        for (i = 0; i < n; i++)
            printf("%d ", vectorA[i]);

        printf("\nVector B: ");
        for (i = 0; i < n; i++)
            printf("%d ", vectorB[i]);

        printf("\n");
    }

    // Determinamos la porción de datos que recibirá cada proceso
    portion = n / numtasks;
    int remainder = n % numtasks;  // Elementos restantes

    // Vectores locales
    int localA[portion], localB[portion];

    // Dividimos los vectores entre los procesos
    MPI_Scatter(vectorA, portion, MPI_INT,
                localA, portion, MPI_INT,
                0, MPI_COMM_WORLD);

    MPI_Scatter(vectorB, portion, MPI_INT,
                localB, portion, MPI_INT,
                0, MPI_COMM_WORLD);

    // Cada proceso realiza la suma local
    for (i = 0; i < portion; i++) {
        local_sum[i] = localA[i] + localB[i];
    }

    // Recolectamos los resultados locales en el proceso maestro
    MPI_Gather(local_sum, portion, MPI_INT,
               global_sum, portion, MPI_INT,
               0, MPI_COMM_WORLD);

    // El proceso maestro imprime el resultado final
    if (rank == 0) {
        // Sumamos los elementos restantes que no se distribuyeron
        for (i = numtasks * portion; i < n; i++) {
            global_sum[i] = vectorA[i] + vectorB[i];
        }

        printf("Suma final de los vectores: ");
        for (i = 0; i < n; i++) {
            printf("%d ", global_sum[i]);
        }
        printf("\n");
    }

    MPI_Finalize();
    return 0;
}
