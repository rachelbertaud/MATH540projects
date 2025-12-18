# Writeup
## Question 1
### (5%) Describe the serial algorithm that you are parallelizing. What problem is it aiming to address? Describe the algorithm with specific sentences or pseudocode. How many operations does the serial algorithm for a particular problem size?

Our serial program implements the Gauss-Siedel algorithm to solve the 1D Poisson problem. The Poisson problem is described as such:

$$ \nabla^2 u(x) = f(x), $$ 

where $\nabla^2$ is the Laplacian operator, $u(x)$ is the function of interest, and $f(x)$ is the resultant function. Note that this equation can be rewritten as:

$$ \frac{\partial^2}{\partial x^2} u(x) = Lx = b,$$

where $L$ is the matrix approximation of the second derivative, which we discretize using the second-order finite difference method with Dirichlet boundary conditions of $0$. $x$ is a vector of $u(x)$, and $b$ is a vector of $f(x)$. All of our solutions assume that $f(x) = 1 \ \forall \ x$, or that every entry of $b$ is equal to $1$. 

Poisson problems come up frequently across applied mathematics, such as in fluid dynamics. The issue with the application of problems is that we typically know $f(x)$, and want to find $u(x)$. This is the motivation for this repository and project. 

To find $u(x)$ given $f(x)$, we implement the well-studied and documented red-black Gauss-Seidel iterative method. We reference lecture materials from MIT as our source for the algorithm utilized and description that follows. This reference is listed in `writeup/references.md`.

The idea of the red-black Gauss-Seidel algorithm is to update the even unknowns of $x$ first, which is the "red" porition of the implementation, and then the odd unknowns of $x$ second, which is the "black" portion of the implementation. The trick is, the update of the black portion uses the already updated red portion for its approximation. This process can be defined mathematically as follows:


for iteration $k$, \
for all even entries of $x$, \
$x_i^{k+1} = \frac{1}{2}\left(x_{i+1}^k + x_{i-1}^k + \Delta x^2 b_i\right)$. \
for all odd entries of $x$, \
$x_i^{k+1} = \frac{1}{2}\left(x_{i+1}^{k+1} + x_{i-1}^{k+1} + \Delta x^2 b_i\right).$ 

Note that every implementation of the red-black Gauss-Seidel algorithm in this project initializes $x$ as a vector of zeros. Throughout this project, we refer to the "red" portion as the red algorithm and the "black" portion as the black algorithm. We assume in this project that we are only dealing with vectors $x$ of even size for simplicity. 

Thus, we can imagine, if we have $M$ equal to the length of $x$, each algorithm is implemented $M/2$ times, per iteration. We precompute $\Delta x^2$ before iterating, as this is constant. Therefore, each algorithm has 4 operations (two multiplications and two additions). Then, for a given $M$ and number of iterations, $I$,

$$ \text{number of operations} = \frac{M}{2}\times4\times2\times2\times I = M\times8\times I $$

Pulling an example from our weak scaling test, it took $2$ processors $388$ iterations ($I = 388$) to compute $x$ of size $16$ ($M = 16$). Thus, using our equation above, this took $49,664$ operations to complete.

## Question 2

### (10%) Using detailed sentences or pseudocode, how are you breaking up this algorithm using a distributed memory (MPI) model? Why is this algorithm not embarrassingly parallel? Describe the initial distribution of the data/model, and what data need to be transferred between processes throughout. If it is helpful to introduce new notation, please do so, but be sure to define each index/variable specifically defined at its first use. You may include diagrams as needed.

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

## Question 3

### (5%) Describe your test suite and use its results to make a case that your code is behaving as expected. How do you know your code is right? Are there any limitations to your test suite?

#### Unit tests

`test_apply_algorithm_red_parallel` -- Tests a single iteration of the parallel `apply_algorithm_red` function to verify that the results match our manual computation. `dx` is initialized to $1.0$, `localVec.data` is initialized to $[0, 0, 0, 0]$, `rhs` is initialized to $[1.0, 1.0, 1.0, 1.0]$, `localVec.pad_data` is initialized to $3.0$, and we assume that we are applying the algorithm for a rank that is not the last rank (so it should use the padding in its computation). The new values should be given by: 

$x_1 = -0.5\times(1.0\times1.0 - 3.0) = 1.0$\
$x_2 = 0$\
$x_3 = -0.5\times(1.0\times1.0 - 0) = -0.5$\
$x_4 = 0$

This test helps us to know that our code is right because the red update should apply the Gauss-Seidel algorithm to the red values, but leave the black values unchanged if our parallelized scheme is to be successful. Verifying this for a small, controlled case gives us confidence that the code works correctly for other cases. 

`test_apply_algorithm_black_parallel` -- Tests a single iteration of the parallel `apply_algorithm_black` function to verify that the results match our manual computation. `dx` is initialized to $1.0$, `localVec.data` is initialized to $[0, 0, 0, 0]$, `rhs` is initialized to $[1.0, 1.0, 1.0, 1.0]$, `localVec.pad_data` is initialized to $3.0$, and we assume that we are applying the algorithm for a rank that is not the last rank (so it should use the padding in its computation). The new values should be given by: 

$x_1 = 0$\
$x_2 = -0.5\times(1.0\times1.0 - 0) = -0.5$\
$x_3 = 0$\
$x_4 = -0.5\times(1.0\times1.0 - 3.0) = 1.0$

This test helps us to know that our code is right because the black update should apply the Gauss-Seidel algorithm to the black values, but leave the red values unchanged if our parallelized scheme is to be successful. Verifying this for a small, controlled case gives us confidence that the code works correctly for other cases. 

`test_matrix_multiply` -- Tests that the `matrix_multiply` function works correctly by passing in an arbitrary vector and an identity matrix of the appropriate dimensions and verifying that the resulting output vector is equivalent to the original vector. This test helps us to know that our code is right because we use the matrix multiply function to verify that the algorithm has completed and the matrix has been solved. A bug in the `matrix_multiply` function would mean that we couldn't trust our solution vector. 

`test_apply_algorithm_serial` -- Tests that applying a single iteration of the algorithm in serial for manufactured values yields the expected updates. This test helps us to know that our code is right because we verify the serial results against the parallel results in an integration test, and independently checking the accuracy of the serial results helps us to trust that this integration test is a good evaluation of our code's correctness. 

`test_allocate_vecP` -- Tests that the `allocate_vectorP` function behaves as we would expected it to. The working aspects of that function compute height_local, which we expect to be $M$/size. Thus, by initialiing a random rank and given $M$ and size, we can confirm with this test that height_local is what we expect. This test helps us know our code is right because it verifies that all of our local vectors are the size we want them to be, confirming that there is no overlap in data between the processors. There are no major limitations to this test.

`test_initVecP` -- Tests that the `initialize_vectorP` function behaves as we would expect. That function pulls out height_local and initializes the memory of 'vectorP.data'  using memset. This unit test confirms that height_local is set to what we expect it to be and that memset is setting the data to the values we expect. This test helps us know our code is right by confirming that when we initialize a vectorP structure, it is the size we expect and the local data is initialized to the values we expect. This confirms that each processor is getting data of the size we want and does not contain any garbage values to begin. There are no major limitations to this test.

`test_deallocate` -- Tests that the `deallocate_vectorP` function behaves as we expect. Our unit test calls that function on a vectorP struct, then confirms that everything that function should do is done properly. This helps us confirm that our code is correct by ensuring that we are properly cleaning our structures and memory after usage, which is a critial part of parallel computing. There are no major limitations to this test.

`test_error` -- Tests that the `check_error` function behaves as expected. Our unit test creates two float pointers of size 5 filled with the same values, then computes the norm2 error between them using the `check_error` function. This error should be zero within floating-point precision, as the two inputs are identical. This unit test confirms our expectations. This test helps us know our code is right because it confirms that our error checking is done properly, which is a critical part of our visual results and integration tests. There are no major limitations to this test.

### Integration tests

`test_compare_gauss_seidel_serial_parallel` -- Runs the full parallelized Gauss-Seidel algorithm and the full serial Gauss-Seidel algorithm and compares the results. Succeeds if the results match to a prescribed tolerance, and fails if they do not. This test helps us to know that our code is right by ensuring that parallelizing our serial implementation did not change the output. 

`test_gauss_seidel_serial` -- Runs the full serial Gauss-Seidel algorithm for a fixed (high) number of iterations and ensures that the results match the expected value for solving the Poisson problem by hand. This test helps us to know that our code is right because we verify the serial results against the parallel results in another integration test, and independently checking the accuracy of the serial results helps us to trust that this integration test is a good evaluation of our code's correctness. 

`test_convergence_of_parallel` -- Runs the full parallelized Gauss-Seidel algorithm and confirms that the algorithm converges to a value. This test helps us confirm that our code is right because if our answers for $x$ did not converge, we could not be confident in the solution, let alone the algorithm. One limitation of this test is that it only checks the norm2 difference between the current iteration and the last. Thus, it would be impossible to know, using this test, if the solution diverges for later iterations or somewhere between the beginning and end. However, the latter of those concerns can be alleviated by referring to the plot of error vs. iteration in `write/images/error.png`.

`test_error_output` -- Runs the full parallelized Gauss-Seidel algorithm and writes the error of each iteration to `results/error.txt`. The error is computed using the `matrix_multiply_P` function and multiplying our Laplacian by the current iteration's approximation of $x$ to obtain an approximation of $b$. Then, we calculate the norm2 error of that approximation of $b$ with the real $b$. Through this, we can confirm that the error of our approximation of $x$ converges to zero, implying that we are reaching the solution of interest and that it is correct. The only major limitation of this test is that the Laplacian and the function used to multiply the Laplacian and the $x$ approximation could be incorrect, but both are tested. 

## Question 4

### (6%) Describe the aspect of your code you chose to visualize to understand (and quickly check) whether the code is be behaving as expected. What did you visualize? How did you do this? How do you know it should look like this? Include some of the figures you produced

#### Error Plot of Approximation 
The first aspect of our code we chose to visualize was the error of our approximation of $x$ as the number of iterations increased. We computed this error as follows. 

We know what $b$ is (a vector of ones), we know what $L$ is (finite difference matrix for the second derivative, as described in question one), and we are approximating $b$. Thus, we can check how close our approximation of $x$ is by computing $b_{\text{approx}}$ as:

$$ Lx_{\text{approx}} = b_{\text{approx}}. $$

Then, we can compute the norm2 error of $b_{approx}$ for each iteration as

$$ \text{norm2} = \frac{||b_{\text{approx}} - b||_2}{||b||_2}. $$

Then, we can plot the error vs. iteration number. We utilize our integration test that calculates these values, which writes the computed norm2 error per iteration to ```results/error.txt```. Using ```code/scriptsForVisualization/plotError.py ```, we read the error text file and plot the norm2 values using matplotlib's $\text{semilog-}y$ plot. We expect that this plot should approach zero as the algorithm should converge to the correct solution. The gauss-Seidel method converges linearly, so we can expect a linear curve on a $\text{semilog-}y$ plot. Our results are as follows, and are as expected.

 ![Gauss Seidel Error Plot](images/error.png)

 #### Visualization of the red-black Gauss Seidel Method
This visualization is actually a movie in ```.avi``` format. Please download ```writeup/images/gaussSeidelVis.avi``` (or ```writeup/images/gaussSeidelVis.mp4```) from this Github repo to view the movie. Note the video uses the verbage "globalData" which is the structure name we used for $x$ in our parallel algorithm. The movie was made as follows. 

Using ```code/scriptsForVisualization/visGSP.c```, we ran our parallel algorithm for five iterations and wrote out $x$ at the beginning of each iteration, after the red algorithm, and after the black algorithm to ```results/change_over_iterations.txt``` and ```results/COIMatrix.txt```. The first file includes words that state where the data is coming from (iteration count, beginning/red/black step) and the second file includes the same data without words. This was done so that we could feed ```COIMatrix.txt``` into ```code/scriptsForVisualization/project2Vis.m``` with ease. Within ```code/scriptsForVisualization/project2Vis.m```, the following occurs. 

First, we read our data from ```results/COIMatrix.txt``` and save it. Then, we replicate the data into another variable we call ```data_clean```, where we go through and set each entry of the matrix to $0$ if there is no difference between it and the entry in the row directly above it. We do this as we utilize spy plots to plot our data changing, and if the data has an entry of zero, then it won't plot a point. Note that using spy on `data_clean` will only plot points that have been updated since the last step (beginning/red/black). We make a base set of data called ```spy_mat``` to plot at the beginning of each plot step, since some of the data entires have values of zero naturally and thus won't show on the spy plot. 

After a lot of formatting and prepping for video writing, we loop through each row of our original data and our "cleaned" data. Since we know which rows account for $x$ after each update\step by design (beginning, red, black, beginning, red, black, ...), we can use if statements to help plot the data changing using spy plots. 

For each $i$, we start by plotting ```spy_mat``` in the color cyan, which represents each entry of $x$. Then, we use more conditionals. If we are on a row indexed by $i$ that was written after a black update, we spy plot that row of ``` data_clean``` in the color black. If the red entries of this row are the same as the red entires of the row above, they will not be plotted since we are using ```data_clean```. Similarly, if we are on a row indexed by $i$ that was written after a red update, we spy plot that row of ``` data_clean``` in the color red. In both cases, we use the original data to plot the value of that entry directly above the plot point. We format the text using color to exemplify the changing of values. Note that although these text entries are different colors, they come from the original data, not the cleaned data. Finally, if we are on a row indexed by $i$ that was written at the beginning of the iteration, we stay with simply plotting ```spy_mat``` as nothing is expected to be updated. We write all the text from the original data in the color cyan, as this should be a step that nothing has changed after the last black update.

We expect it iterate as follows. The even entries should turn from cyan to red and their values should change. The odd entries should stay cyan and not change value. Then, the odd entries should change from cyan to black and their values should change. The even entries should stay cyan and not change value. We expect this as it is how our code *should* be updating $x$. If this visualization showed us something different, we would know quickly that there is a bug in our code. After a quick visual scan of the original data, we can confirm that our code works as expected, but the movie is a nice way to see it. One can see upon download that the movie behaves as we expect!


## Question 5

### (7%) Describe how you designed your strong and weak scalability tests (dimensions and number of processes). Fill out two tables with the headers (number of procs, weak test time, weak test efficiency) and (number of procs, strong test time, strong test efficiency). Comment on whether your efficiency changes, and make a case for what the biggest contributing factors may be to any slowdowns.

#### Weak Scalability 
To implement our weak scalability test, we designed ``` code/weak_scaling.sh```.  This code makes our Gauss-Seidel executable and then runs the code with $1, 2, 4, 8, 16,$ and $32$ threads with vectors of length $8, 16, 32, 64, 128$ and $256$, respectively. Note that this trend helps us judge how our code performs as we increase the number of compute resources avaliable to solve a growing problem size. Also note that the length of vectors is determined by taking the current number of threads and multiplying that number by $8$ ($ M = nthr * 8 $). Our number of threads is increased by a factor of two each step. By doing this, we can confirm that we are investigating how our code tackles a growing problem size with a growing number of threads in a linear fashion. These are the results for the weak scaling. 

|    Number of Threads ($P$)  |   Size of Problem      |    $T_p$     |   $E_p$     | Number of Iterations ($I$)|
|:----------------------------:|:----------------------:|:------------:|:----------:|:-------------------------:|
|              1               |          8             |    0.079152  |      1     | 117                       |    
|              2               |          16            |    0.082889  | 0.9549     | 388                       |     
|              4               |          32            |    0.084643  | 0.9351     | 930                       |   
|              8               |          64            |    0.094880  | 0.8342     | 989                       |      
|              16              |          128           |    0.085676  | 0.9239    | 1184                       |  
|              32              |          256           |    0.096074  | 0.8239    | 1129                       | 

Overall, our program perform rather well with an effciency of $\approx 1$ for three out of five and  an effciency $\approx 0.8$ for two out of five. Our efficiency steadily drops except at $P = 16$, which performs rather well compared to the tests above and below it. 

The most likely cause for a change in efficency is the reliance of this method on communication. There are 6 points of communication *per iteration* for all ranks except rank 0 and rank $(P - 1)$. Rank $(P - 1)$ has 5 points of communication per iteration, as it does not participate in the send after the red algorithm. For rank 0, there at $(P-1)*4$ communications *per iteration*, due to 2 scatter/gathers to and from rank 0 and $(P - 1) + (P - 2)$ sends for each for loop before and after red/black implementation. This sums to a total of $(P-1)*4 + (2P - 3)$ communication points *per iteration* on rank 0. Therefore, for $P = 32$, rank 0 has $206,607$ points of communication overall. This is a much larger number than for $P = 2$, where rank 0 has $1,940$ points of communication. One will note too that the recieves for all ranks but 0 (2 per iteration) would hold up some of the threads as they wait for the send. This would result in a lot of idle time for threads that are lower in the list of sending order. 

Another point of contention might be the writing of ```globalData_last``` at the beginning of each iteration, which is needed to confirm convergence and break the program before it reaches the maximum iterations. As the size of the problem gets larger, the more writes are necessary. 

One point of interest is that $P = 2$ is the most efficent by this standard. One possible explanation is that the size is ideal such that there is not much idle time between recieves and sends and not much contributions to time in terms of writes.

#### Strong Scalability 
To implement our strong scalability test, we designed ``` code/strong-scaling.sh```.  This code makes our Gauss Seidel executable, and then runs the code with $1, 2, 4, 8, 16,$ and $32$ threads with a vector of fixed length $512$. Note that this trend helps us judge how our code performs as we increase the number of compute resources avaliable to solve a fixed problem size. The results for the strong scaling are as follows: 

|    Number of Threads ($P$)  |   Size of Problem      |    $T_p$     |   $E_p$     | Number of Iterations ($I$)|
|:----------------------------:|:----------------------:|:------------:|:----------:|:-------------------------:|
|              1               |          512             |    0.545152  |      1     | 179411                       |    
|              2               |          512            |    0.768271  | 0.35477     | 179413                       |     
|              4               |          512            |    0.636931  | 0.21396     | 106987                       |   
|              8               |          512            |    0.246703  | 0.27620    | 32492                       |      
|              16              |          512           |    0.105044  | 0.32434    | 10799                       |  
|              32              |          512           |    0.065860  | 0.25865   | 4803                       | 

Strong scaling efficiency is computed as follows: first, the serial time $T_s$ and each parallel time $T_p$ are recorded. Then, speedup for a given number of processes $S_p$ is given by $S_p = T_s / T_p$. Finally, strong efficiency is given by $S_p / P$, the ratio between the speedup and the number of processes. 

The processors are doing the least amount of "useful work" for $P = 4$ processes. The overhead of coordinating between four processes is not offset by the benefits of applying red and black updates in parallel. $P = 2$ and $P = 16$ processes yield the best efficiency, similarly to the weak scaling test. For $P = 2$ processes coordinating between different processes does not require substantial extra overhead, and it's likely that $P = 16$ processes is where we hit the ideal ratio between the distribution of the algorithm work and the coordination work. Consistently, we see lower overall execution times with more processes. 

