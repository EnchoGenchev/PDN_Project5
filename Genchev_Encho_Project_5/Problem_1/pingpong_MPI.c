#include <stdlib.h>
#include <string.h>
#include <stdio.h>
#include <math.h>
#include <time.h>
#include "mpi.h"

int main(int argc, char* argv[]) {
    // Catch console errors
    if (argc != 3)
    {
        printf("USE LIKE THIS: pingpong_MPI n_items time_prob1_MPI.csv\n");
        return EXIT_FAILURE;
    }

    /* Read in command line items */
    int n_items = strtol(argv[1], NULL, 10);
    FILE* outputFile = fopen(argv[2], "w");

    /* Start up MPI */
    int my_rank;
    // TODO: finish setting up MPI
    int num_procs;
    MPI_Init(&argc, &argv);
    MPI_Comm_rank(MPI_COMM_WORLD, &my_rank);
    MPI_Comm_size(MPI_COMM_WORLD, &num_procs);

    // Start time
    double starttime;
    starttime = MPI_Wtime();




    // TODO: Create your MPI program.
    if (my_rank == 0) {
        int i;
        int *ping_array = (int *)malloc(n_items * sizeof(int));
        // Fill array with incremental values
        for (i = 0; i < n_items; i++)
            ping_array[i] = i;

        // TODO: if myrank is 0
        int j;
        for (j = 0; j < 1000; j++) {
            MPI_Send(ping_array, n_items, MPI_INT, 1, 0, MPI_COMM_WORLD);
            MPI_Recv(ping_array, n_items, MPI_INT, 1, 0, MPI_COMM_WORLD, MPI_STATUS_IGNORE);
        }


        // End time
        double endtime = MPI_Wtime();
        // TODO: output
        fprintf(outputFile, "%f\n", endtime - starttime);
        free(ping_array);


    }
    else {

        // TODO: if my rank not 0
        int *ping_array = (int *)malloc(n_items * sizeof(int));
        int j;
        for (j = 0; j < 1000; j++) {
            MPI_Recv(ping_array, n_items, MPI_INT, 0, 0, MPI_COMM_WORLD, MPI_STATUS_IGNORE);
            MPI_Send(ping_array, n_items, MPI_INT, 0, 0, MPI_COMM_WORLD);
        }
        free(ping_array);

    }

    MPI_Finalize();

    return 0;
} /* main */

