#!/bin/bash
#SBATCH --partition=oucspdn_cpu
#SBATCH --nodes=1
#SBATCH --ntasks=2
#SBATCH --ntasks-per-node=2
#SBATCH --ntasks=2
#
#SBATCH --time=00:15:00
#
# --------------------- Change the items below here! ---------------------
#
#SBATCH --mail-user=encho.s.genchev-1@ou.edu
#SBATCH --mail-type=ALL
#
#SBATCH --job-name=hw5prob1_same
#
#SBATCH --chdir=/home/oucspdn019/Project_5/Genchev_Encho_Project_5/Problem_1
#SBATCH --output=/home/oucspdn019/Project_5/Genchev_Encho_Project_5/Problem_1/Problem_1_same/_P5-1_same_%J_stdout.txt
#SBATCH --error=/home/oucspdn019/Project_5/Genchev_Encho_Project_5/Problem_1/Problem_1_same/_P5-1_same_%J_stderr.txt
#
#################################################

echo "Working directory:"
pwd
echo ""

module load intel/2022.2
module load OpenMPI/4.1.4-GCC-11.3.0

make clean
make

mpirun -n 2 ./pingpong_MPI 1000000 time_1M_same.txt
# add for other sizes
mpirun -n 2 ./pingpong_MPI 2000000 time_2M_same.txt

mpirun -n 2 ./pingpong_MPI 4000000 time_4M_same.txt

mpirun -n 2 ./pingpong_MPI 8000000 time_8M_same.txt

