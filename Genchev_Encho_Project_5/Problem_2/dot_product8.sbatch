#!/bin/bash
#SBATCH --partition=oucspdn_cpu
#SBATCH --ntasks-per-node=8
#SBATCH --ntasks=8
#
#SBATCH --time=00:15:00
#
# --------------------- Change the items below here! ---------------------
#
#SBATCH --mail-user=encho.s.genchev-1@ou.edu
#SBATCH --mail-type=ALL
#
#SBATCH --job-name=hw5prob2
#
#SBATCH --chdir=/home/oucspdn019/Project_5/Genchev_Encho_Project_5/Problem_2
#SBATCH --output=/home/oucspdn019/Project_5/Genchev_Encho_Project_5/Problem_2/_P5-2_%J_stdout.txt
#SBATCH --error=/home/oucspdn019/Project_5/Genchev_Encho_Project_5/Problem_2/_P5-2_%J_stderr.txt
#
#################################################

echo "Working directory:"
pwd
echo ""

module load intel/2022.2
module load OpenMPI/4.1.4-GCC-11.3.0

make clean
make

mpirun -n 8 ./dot_product_MPI 262144 ../../test_data/Vectors/vec1_2^18.csv ../../test_data/Vectors/vec2_2^18.csv result8_2_18.csv time8_2_18.csv

mpirun -n 8 ./dot_product_MPI 524288 ../../test_data/Vectors/vec1_2^19.csv ../../test_data/Vectors/vec2_2^19.csv result8_2_19.csv time8_2_19.csv

mpirun -n 8 ./dot_product_MPI 1048576 ../../test_data/Vectors/vec1_2^20.csv ../../test_data/Vectors/vec2_2^20.csv result8_2_20.csv time8_2_20.csv