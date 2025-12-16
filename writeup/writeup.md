# Writeup

## Question 2

(10%) Using detailed sentences or pseudocode, how are you breaking up this algorithm using a distributed memory (MPI) model? Why is this algorithm not embarrassingly parallel? Describe the initial distribution of the data/model, and what data need to be transferred between processes throughout. If it is helpful to introduce new notation, please do so, but be sure to define each index/variable specifically defined at its first use. You may include diagrams as needed.

We parallelize the red-black Gauss-Seidel algorithm as follows. First, we initialize the global $x$ guess vector as an array of all zeros, and the global RHS vector to the values of the forcing function on the right-hand side. We divide these vectors equally between processes, naming the local $x$ guess and RHS vectors `local_vec` and `rhs`, respectively, on each process. The `rhs` vector only distributed once, as it should not change throughout the algorithm. 

On each process, `local_vec` also receives a padded value, which will represent either the upper or lower padding for the local segment of the global data, depending on which iteration, red or black, will next be applied to the $x$ guess vector. This is possible because a red iteration requires only the lower padded value, and a black iteration requires only the upper padded value. With this approach we conserve memory and reduce unnecessary communicatons. So, for example, if the global $x$ guess vector is given by 

$x = [x_1, x_2, x_3, x_4, x_5, x_6, x_7, x_8]$

and we are running with four processes, then this vector is distributed as follows: 

$\text{local}_1 = [x_1, x_2]$\
$\text{local}_2 = [x_3, x_4]$\
$\text{local}_3 = [x_5, x_6]$\
$\text{local}_4 = [x_7, x_8]$

Before a red iteration, these vectors would be padded as 

$\text{padding}_1 = [x_3]$\
$\text{padding}_2 = [x_5]$\
$\text{padding}_3 = [x_7]$

with no padding given to the 4th process. Before a black iteration, these vectors would be padded as 

$\text{padding}_2 = [x_2]$\
$\text{padding}_3 = [x_4]$\
$\text{padding}_4 = [x_6]$

with no padding given to the 1st process. We accomplish this distribution by using `MPI_Scatter` for the `local_vec` arrays and `MPI_Send`/`MPI_Recv` for the pad values.

Each new red update uses the previous update black values and each black update uses the previous update of red values. Therefore, after every time we fully complete a red or black iteration, we need to update the global array and redistribute local arrays and padding values using the above model. This required synchronization makes our algorithm not embarassingly parallel. 

After either a red or black update, we use `MPI_Gather` to gather the local data back onto the global vector, and redistribute as above. 
