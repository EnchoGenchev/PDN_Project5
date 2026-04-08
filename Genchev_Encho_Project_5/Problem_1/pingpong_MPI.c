#include <stdlib.h>
#include <string.h>
#include <stdio.h>
#include <math.h>
#include <time.h>
#include "mpi.h"

int main(int argc, char* argv[]) {
    // Catch console errors
    if (argc != 10)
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
    MPI_Init(&argc, &argv);
    MPI_Comm_rank(MPI_COMM_WORLD, &my_rank);
    MPI_Comm_size(MPI_COMM_WORLD, &comm_sz);

    //memory for the array
    int* array = (int*)malloc(n_items * sizeof(int));
    int iterations = 1000;
    int i;

    // Start time
    double starttime;
    starttime = MPI_Wtime();




    // TODO: Create your MPI program.
    if (my_rank == 0) {
    
        // Fill array with incremental values
        for (i = 0; i < n_items; i++)
            array[i] = i;

        // TODO: if myrank is 0
        for (i = 0; i < iterations; i++) {
            MPI_Send(array, n_items, MPI_INT, 1, 0, MPI_COMM_WORLD);
            MPI_Recv(array, n_items, MPI_INT, 1, 0, MPI_COMM_WORLD, MPI_STATUS_IGNORE);
        }

        // End time
        double endtime = MPI_Wtime();
        // TODO: output
        double avg_time = (endtime - starttime) / (2.0 * iterations);
        FILE* outputFile = fopen(filename, "a"); // Append mode
        if (outputFile) {
            fprintf(outputFile, "%d, %f\n", n_items, avg_time);
            fclose(outputFile);
        }
        printf("Completed %d items. Avg one-way: %f s\n", n_items, avg_time);
    }
    else {

        // TODO: if my rank not 0
        for (i = 0; i < iterations; i++) {
            MPI_Recv(array, n_items, MPI_INT, 0, 0, MPI_COMM_WORLD, MPI_STATUS_IGNORE);
            MPI_Send(array, n_items, MPI_INT, 0, 0, MPI_COMM_WORLD);
        }

    }

    free(array);
    MPI_Finalize();
    return 0;
} /* main */

