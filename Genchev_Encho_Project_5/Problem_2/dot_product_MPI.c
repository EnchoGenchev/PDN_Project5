#define _POSIX_C_SOURCE 199309L
#include <stdio.h>
#include <stdlib.h> // for strtol
#include <string.h>
#include <time.h>
/* --- MPI ADDITION START --- */
#include <mpi.h>
/* --- MPI ADDITION END --- */

#define MAXCHAR 25
#define BILLION  1000000000.0

int main (int argc, char *argv[])
{
    /* --- MPI ADDITION START --- */
    int rank, size;
    MPI_Init(&argc, &argv);
    MPI_Comm_rank(MPI_COMM_WORLD, &rank);
    MPI_Comm_size(MPI_COMM_WORLD, &size);
    /* --- MPI ADDITION END --- */

    if( argc != 6)
    {
        /* --- MPI MODIFICATION: Only rank 0 prints usage --- */
        if (rank == 0) printf("USE LIKE THIS: dot_product_MPI n_items vec_1.csv vec_2.csv result_prob2_MPI.csv time_prob2_MPI.csv \n");
        MPI_Finalize();
        return EXIT_FAILURE;
    }

    // Size
    int vec_size = strtol(argv[1], NULL, 10);
    
    /* --- MPI ADDITION: Calculate local chunk size --- */
    int local_size = vec_size / size;

    // Input files
    // To read in
    double* vec_1 = NULL;
    double* vec_2 = NULL;
    FILE* outputFile = NULL;
    FILE* timeFile = NULL;

    /* --- MPI MODIFICATION: Only Process 0 handles I/O --- */
    if (rank == 0) {
        FILE* inputFile1 = fopen(argv[2], "r");
        FILE* inputFile2 = fopen(argv[3], "r");
        if (inputFile1 == NULL) printf("Could not open file %s\n", argv[2]);
        if (inputFile2 == NULL) printf("Could not open file %s\n", argv[3]);

        // Output files
        outputFile = fopen(argv[4], "w");
        timeFile = fopen(argv[5], "w");

        vec_1 = malloc(vec_size * sizeof(double));
        vec_2 = malloc(vec_size * sizeof(double));

        // Store values of vector
        int k = 0;
        char str[MAXCHAR];
        while (k < vec_size && fgets(str, MAXCHAR, inputFile1) != NULL)
        {
            sscanf( str, "%lf", &(vec_1[k]) );
            k++;
        }
        fclose(inputFile1); 

        // Store values of vector
        k = 0;
        while (k < vec_size && fgets(str, MAXCHAR, inputFile2) != NULL)
        {
            sscanf( str, "%lf", &(vec_2[k]) );
            k++;
        }
        fclose(inputFile2); 
    }

    /* --- MPI ADDITION: Allocate local buffers for all ranks --- */
    double* sub_vec1 = malloc(local_size * sizeof(double));
    double* sub_vec2 = malloc(local_size * sizeof(double));

    // info about timing in C -------------------------------------
    // https://www.techiedelight.com/find-execution-time-c-program/
    struct timespec start, end;
    
    /* --- MPI ADDITION: Synchronize processes before starting timer --- */
    MPI_Barrier(MPI_COMM_WORLD);

    // Get start time
    if (rank == 0) clock_gettime(CLOCK_REALTIME, &start);

    /* --- MPI ADDITION: Scatter the data from Rank 0 to others --- */
    MPI_Scatter(vec_1, local_size, MPI_DOUBLE, sub_vec1, local_size, MPI_DOUBLE, 0, MPI_COMM_WORLD);
    MPI_Scatter(vec_2, local_size, MPI_DOUBLE, sub_vec2, local_size, MPI_DOUBLE, 0, MPI_COMM_WORLD);

    // Get dot product
    /* --- MPI MODIFICATION: Compute local dot product --- */
    double local_dot_product = 0.0;
    for (int i = 0; i < local_size; i++)
        local_dot_product += sub_vec1[i] * sub_vec2[i];

    /* --- MPI ADDITION: Reduce all local products into Rank 0 --- */
    double global_dot_product = 0.0;
    MPI_Reduce(&local_dot_product, &global_dot_product, 1, MPI_DOUBLE, MPI_SUM, 0, MPI_COMM_WORLD);

    // Get finish time
    /* --- MPI MODIFICATION: Only rank 0 stops timer and writes to file --- */
    if (rank == 0) {
        clock_gettime(CLOCK_REALTIME, &end);
        double time_spent = (end.tv_sec - start.tv_sec) +
                            (end.tv_nsec - start.tv_nsec) / BILLION;

        printf("DP in MPI: %lf\n", global_dot_product);

        // Print to output
        fprintf(outputFile, "%lf", global_dot_product);
        fprintf(timeFile, "%.20f", time_spent);

        // Cleanup
        fclose (outputFile);
        fclose (timeFile);
        if (vec_1) free(vec_1);
        if (vec_2) free(vec_2);
    }

    // Cleanup
    free(sub_vec1);
    free(sub_vec2);

    /* --- MPI ADDITION: Finalize environment --- */
    MPI_Finalize();

    return 0;
}