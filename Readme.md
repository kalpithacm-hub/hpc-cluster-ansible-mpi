# HPC Cluster using Ansible + MPI on AWS

Built a 3-node HPC cluster on AWS EC2 (1 Master + 2 Workers) using Ansible for automation and MPI for parallel computing.

## Architecture
- Master Node: Controls cluster, runs Ansible
- Worker1, Worker2: Compute nodes
- All nodes: Ubuntu, connected via Private Network

## What I Did
1. Launched 3 EC2 instances
2. Setup SSH key-based login (passwordless)
3. Wrote Ansible inventory + playbook to install OpenMPI, GCC on all nodes
4. Verified with ansible ping
5. Ran MPI Hello World on 12 processes across 3 nodes
6. Ran Parallel Sum: Serial 2.07s vs Parallel 0.03s

## Results
- Serial Sum: 2.07 sec
- Parallel Sum (12 processes): 0.03 sec
- Speedup: ~69x faster

## Proof Screenshots
- Ansible Ping: ansible.png
- MPI Hello World: hello.png
- Parallel Sum Speedup: speedup.png

## How to Run
ansible-playbook -i inventory.ini setup.yml
mpirun -np 12 --hostfile hosts ./hello
