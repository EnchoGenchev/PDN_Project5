#include <stdlib.h>
#include <string.h>
#include <stdio.h>
#include <time.h>
#include "mpi.h"

#define MAXLINE 25
#define DEBUG   0

// to read in file
float* read_input(FILE* inputFile, int n_items);
int cmpfloat(const void* a, const void* b); // Changed return type to int

/* Main Program -------------- */
int main (int argc, char *argv[])
{
    if( argc != 5)
    {
        printf("USE LIKE THIS: merge_sort_MPI n_items input.csv output.csv time.csv\n");
        return EXIT_FAILURE;
    }

    // input file and size
    FILE* inputFile = fopen(argv[2], "r");
    int  n_items = strtol(argv[1], NULL, 10);

    // Start MPI
    int my_rank, comm_size;
    MPI_Init(NULL, NULL);
    MPI_Comm_rank(MPI_COMM_WORLD, &my_rank);
    MPI_Comm_size(MPI_COMM_WORLD, &comm_size);

    // arrays to use
    // TODO: initialize your arrays here
    float* global_array = NULL;
    int local_n = n_items / comm_size;
    float* local_array = (float*)malloc(local_n * sizeof(float));

    if (my_rank == 0) {
        if (inputFile) {
            global_array = read_input(inputFile, n_items);
            fclose(inputFile);
        } else {
            fprintf(stderr, "Error opening input file\n");
            MPI_Abort(MPI_COMM_WORLD, 1);
        }
    }

    // get start time
    double local_start, local_finish, local_elapsed, elapsed;
    MPI_Barrier(MPI_COMM_WORLD);
    local_start = MPI_Wtime();

    // TODO: implement solution here
    // Step 2: Scatter the global array
    MPI_Scatter(global_array, local_n, MPI_FLOAT, local_array, local_n, MPI_FLOAT, 0, MPI_COMM_WORLD);

    // Step 3: Sort local arrays
    qsort(local_array, local_n, sizeof(float), cmpfloat);

    // Step 4: Tree Reduction Merge
    int current_size = local_n;
    for (int step = 1; step < comm_size; step *= 2) {
        if (my_rank % (2 * step) == 0) {
            if (my_rank + step < comm_size) {
                // Receiver
                float* neighbor_array = (float*)malloc(current_size * sizeof(float));
                MPI_Recv(neighbor_array, current_size, MPI_FLOAT, my_rank + step, 0, MPI_COMM_WORLD, MPI_STATUS_IGNORE);
                
                float* merged_array = (float*)malloc(2 * current_size * sizeof(float));
                
                // Merge two sorted lists
                int i = 0, j = 0, k = 0;
                while (i < current_size && j < current_size) {
                    if (local_array[i] <= neighbor_array[j]) merged_array[k++] = local_array[i++];
                    else merged_array[k++] = neighbor_array[j++];
                }
                while (i < current_size) merged_array[k++] = local_array[i++];
                while (j < current_size) merged_array[k++] = neighbor_array[j++];
                
                free(local_array);
                free(neighbor_array);
                local_array = merged_array;
                current_size *= 2;
            }
        } else {
            // Sender
            int target = my_rank - step;
            MPI_Send(local_array, current_size, MPI_FLOAT, target, 0, MPI_COMM_WORLD);
            break; // This process is done
        }
    }

    // get elapsed time
    local_finish  = MPI_Wtime();
    local_elapsed = local_finish-local_start;

    // send time to main process
    MPI_Reduce(
        &local_elapsed, 
        &elapsed, 
        1, 
        MPI_DOUBLE,
        MPI_MAX, 
        0, 
        MPI_COMM_WORLD
    );

    // Write output (Step 5)
    if (my_rank == 0) {
        FILE* outputFile = fopen(argv[3], "w");
        FILE* timeFile = fopen(argv[4], "w");

        // TODO: output
        if (outputFile && timeFile) {
            for (int i = 0; i < n_items; i++) {
                fprintf(outputFile, "%f\n", local_array[i]);
            }
            fprintf(timeFile, "%f\n", elapsed);
            fclose(outputFile);
            fclose(timeFile);
        }

        if (global_array) free(global_array);
    }

    free(local_array);
    MPI_Finalize();

    if(DEBUG) printf("Finished!\n");
    return 0;
} // End Main //

/* Read Input -------------------- */
float* read_input(FILE* inputFile, int n_items) {
    float* arr = (float*)malloc(n_items * sizeof(float));
    char line[MAXLINE] = {0};
    int i = 0;
    // Removed unused char* ptr;
    while (i < n_items && fgets(line, MAXLINE, inputFile)) {
        sscanf(line, "%f", &(arr[i]));
        ++i;
    }
    return arr;
} // Read Input //

/* Cmp Float ----------------------------- */
// Changed return type to int to satisfy qsort requirements
int cmpfloat(const void* a, const void* b) {
    float fa = *(const float*)a;
    float fb = *(const float*)b;
    return (fa > fb) - (fa < fb);
} // Cmp Float //