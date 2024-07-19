<a name="readme-top"></a>

# Program - Relations: Properties and Closures

For this exercise we will be examining the properties of relations and the operations we can perform on them using Boolean matrices.  You must read in two relations, listed as ordered pairs and compute the for meet, join, Boolean product of the two matrices.  Next we will use only the first matrix to determine the complement and transpose, then determine if the relation is reflexive, symmetric, antisymmetric, and transitive.  Finally, implement three functions to compute the reflexive, symmetric, and transitive closures for the relation.  This will all be turned in as a single source code file containing each test and computation as a separate functions.

References for the functions to be implemented can be found in the text on the following pages

    Meet (Rosen pp. 192, 196)
    Join (Rosen pp. 192, 196)
    Boolean product (Rosen pp. 192-3, 196, 236)
    Complement (Rosen p. 196)
    Transpose (Rosen pp 190-1, 196)
    The smallest reflexive relation on F containing A. (Rosen pp 628-9)
    The smallest symmetric relation on F containing A. (Rosen p. 629)
    The smallest transitive relation on F containing A. (Rosen, 628, 630-7)

Your main program MUST read each relation in as a list of ordered pairs. Each row represents an ordered pair of the relation and the input is terminated by the entry of “0 0”. The set for which the relation is defined will be determined by the maximum value entered in any of the ordered pairs.

Once the two relations are read in compute

    The meet of the two relations  (this is essentially a database operation)
    The join of the two relations (same as above)
    The Boolean product of the two relations (matrix multiply where the multiply operation is replaced with logical and and the addition with logical or)

Print out the results of each of these operations, make sure you label them.

The remaining functions should only operate on the first of the two relations and should perform the following, labeling and printing the results:

    Compute the complement of the relation (matrix)
    Compute the transpose of the relation (matrix)
    Print whether the relation is reflexive
    Print whether the relation is symmetric
    Print whether the relation is antisymmetric
    Print whether the relation is transitive
    Compute and print the reflexive closure
    Compute and print the symmetric closure
    Compute and print the transitive closure

Details

You must have the following functions:
Read in a relation, return the array and the size (

NOTE: Arrays are always pass-by-reference, so anything done to an array parameter is returned within the array that was the actual parameter, so pass the array and return the integer value using the return command):

    Initialize a 10x10 array to all zeros (may be done in the main function)
    Initialize two integers, x and y to non-zero values
    Initialize integer, size to 0
    While (x != 0 and y !=0)
        Read in two integers, x and y from a single line of text
        While (x < 0  or x > 10 or y < 0 or y > 10)
            Print error message
            Read in two integers, x and y from a single line of text
        if x>0 and y > 0, set the element [x,y] of the array to 1 (myarray[x-1][y-1] = 1)
            if size < x set size = x
            if size < y set size =y
    return array and size

Print an relation, pass in the array and the size:

    For i = 0, i < size, i++
        For j = 0, j < size, j++
            Print myarray[i][j] followed by a space
        Print a newline character

Meet, pass in two arrays, A and B, and the size, return array C:

    Initialize array C to all zeros
    For i = 0, i < size, i++
        For j = 0, j < size, j++
            if A[i][j] == 1 and B[i][j] == 1 set C[i][j] = 1

Join, pass in two arrays, A and B, and the size, return array C:

    Initialize array C to all zeros
    For i = 0, i < size, i++
        For j = 0, j < size, j++
            if A[i][j] == 1 or B[i][j] == 1 set C[i][j] = 1

Boolean Product, pass in arrays A and B, and size, return array C:

    Initialize array C to all zeros
    For i = 0, i < size, i++
        For j = 0, j < size, j++
            For k = 0, k < size, k++
                C[i][j] = C[i][j] or (A[i][k] and B[k][j])

Complement, pass in array A and size, return array C:

    Initialize array C to all zeros
    For i = 0, i < size, i++
        For j = 0, j < size, j++
            if A[i][j] == 0  set C[i][j] = 1

Transpose, pass in array A and size, return array C:

    Initialize array C to all zeros
    For i = 0, i < size, i++
        For j = 0, j < size, j++
            set C[j][i] = A[i][j]

Is reflexive, pass in array A and size, return Boolean

    Initialize isreflexive to true
    For i = 0, i < size, i++
        if A[i][i] == 0 set isreflexive to false
    return isreflexive

Is symmetric, pass in array A and size, return Boolean

    Initialize issymmetric to true
    For i = 0, i < size, i++
        For j = 0, j < size, j++
            if A[i][j] != A[j][i] set issymmetric to false
    return issymmetric

 Is antisymmetric, pass in array A and size, return a Boolean

    Initialize isantisymmetric to true
    For i = 0, i < size, i++
        For j = 0, j < size, j++
            if i != j and (A[i][j] == 1 and A[j][i] == 1) set isantisymmetric to false
    return isantisymmetric

Is transitive, pass in array A and size, return a Boolean

    Initialize istransitive to true
    For i = 0, i < size, i++
        For j = 0, j < size, j++
            if A[i][j] == 1
                For k = 0, k < size, k++
                    if A[j][k] == 1 and A[i][k] == 0 set istransitive to false
    return istransitive

Reflexive Closure, pass in array A and size, return array C:

    Initialize C to equal A
    For i = 0, i < size, i++
        Set C[i][i] = 1

Symmetric Closure, pass in array A and size, return array C:

    Initialize C to equal A
    For i = 0, i < size, i++
        For j=0, j < size, j++
            if C[i][j] == 1 set C[j][i] = 1

Transitive Closure, pass in array A and size, return array W:

    Initialize W to equal A
    For k = 0, k < size, k++
        For i = 0, i < size, i++
            For j = 0, j < size, j++
                 W[i][j] = W[i][j] or (W[i][k] and W[k][j])

 

Watch the overall size for the two relation matrices, it will be the maximum of the two values returned from your call to the function to read the two relations.
Here is  a sample of what your program input and output should look like:

You may have up to a 20x20 matrix, entered as a set of ordered pairs one
ordered pair per line. For example, 1 3 results in a 1 in row 1, column 3.
Please enter the matrix as ordered pairs x y (0 0 to end matrix input)
1 2
2 3
3 4
4 1
0 0

Array A =
 0 1 0 0
 0 0 1 0
 0 0 0 1
 1 0 0 0

You may have up to a 20x20 matrix, entered as a set of ordered pairs one
ordered pair per line. For example, 1 3 results in a 1 in row 1, column 3.
Please enter the matrix as ordered pairs x y (0 0 to end matrix input)
1 3
2 4
3 1
4 2
0 0

Array B =
 0 0 1 0
 0 0 0 1
 1 0 0 0
 0 1 0 0

The meet of A and B:
 0 0 0 0
 0 0 0 0
 0 0 0 0
 0 0 0 0

The join of A and B:
 0 1 1 0
 0 0 1 1
 1 0 0 1
 1 1 0 0

The Boolean product of A and B:
 0 0 0 1
 1 0 0 0
 0 1 0 0
 0 0 1 0

The complement of A:
 1 0 1 1
 1 1 0 1
 1 1 1 0
 0 1 1 1

The transpose of A:
 0 0 0 1
 1 0 0 0
 0 1 0 0
 0 0 1 0

Relation A is NOT reflexive

Relation A is NOT symmetric

Relation A is antisymmetric

Relation A is NOT transitive

The reflexive closure of A:
 1 1 0 0
 0 1 1 0
 0 0 1 1
 1 0 0 1

The symmetric closure of A:
 0 1 0 1
 1 0 1 0
 0 1 0 1
 1 0 1 0

The transitive closure of A:
 1 1 1 1
 1 1 1 1
 1 1 1 1
 1 1 1 1

Thank you.

 

Example program for Windows (note: this program can accept matrices of up to 20 rows and columns and will automatically adjust matrix size based on the input values, with all matrices being nxn):    relations.exe

Download relations.exe  
Turn-in

Be sure to include comments including your name, as indicated in the course syllabus and turn in your program for this assignment.
Properties of relations		
Properties of relations
Criteria	Ratings	Pts
Program compiles without errors
	
10 pts
Program compiles without errors
7 pts
No more than three minor errors to compile correctly
4 pts
Several severe errors to fix to compile
0 pts
No Marks
	
/ 10 pts
Program logic clear and concise
	
10 pts
Full Marks
7 pts
Overly complicated design or logically superfluous code in program
0 pts
No Marks
	
/ 10 pts
Program appropriately commented
	
15 pts
Header comments and inline comments are appropriate and comply with syllabus
12 pts
Header comments but limited or no inline commenting
6 pts
No header comments
0 pts
No comments at all
	
/ 15 pts
Accommodates appropriate range of inputs:
	
5 pts
Full Marks
0 pts
No Marks
	
/ 5 pts
Outputs are formatted and easy to read:
	
5 pts
Full Marks
1 pts
Program prints an array of a fixed size independent of the data entered
0 pts
No Marks
	
/ 5 pts
Program reads in two Boolean matrices:
	
4 pts
Full Marks
0 pts
No Marks
	
/ 4 pts
Meet binary operation implemented correctly:
	
4 pts
Full Marks
0 pts
No Marks
	
/ 4 pts
Join binary operation implemented correctly:
	
4 pts
Full Marks
0 pts
No Marks
	
/ 4 pts
Boolean product binary operation implemented correctly:
	
4 pts
Full Marks
0 pts
No Marks
	
/ 4 pts
Complement unary operation implemented correctly:
	
4 pts
Full Marks
0 pts
No Marks
	
/ 4 pts
Transpose unary operation implemented correctly:
	
4 pts
Full Marks
0 pts
No Marks
	
/ 4 pts
Reflexive closure implemented correctly:
	
4 pts
Full Marks
0 pts
No Marks
	
/ 4 pts
Symmetric closure implemented correctly:
	
4 pts
Full Marks
0 pts
No Marks
	
/ 4 pts
Transitive closure using Warshall's algorithm implemented correctly:
	
7 pts
Full Marks
0 pts
No Marks
	
/ 7 pts
Reflexive property correctly identifiied
	
4 pts
Full Marks
0 pts
No Marks
	
/ 4 pts
Symmetric property correctly identified
	
4 pts
Full Marks
0 pts
No Marks
	
/ 4 pts
Antisymmetric property correctly identifiied
	
4 pts
Full Marks
0 pts
No Marks
	
/ 4 pts
Transitive property correctly identified
	
4 pts
Full Marks
0 pts
No Marks
	
/ 4 pts
Total Points: 0

--------------------------------------------------------------------------------------------------------------------------
== We're Using GitHub Under Protest ==

This project is currently hosted on GitHub.  This is not ideal; GitHub is a
proprietary, trade-secret system that is not Free and Open Souce Software
(FOSS).  We are deeply concerned about using a proprietary system like GitHub
to develop our FOSS project. I have a [website](https://bellKevin.me) where the
project contributors are actively discussing how we can move away from GitHub
in the long term.  We urge you to read about the [Give up GitHub](https://GiveUpGitHub.org) campaign 
from [the Software Freedom Conservancy](https://sfconservancy.org) to understand some of the reasons why GitHub is not 
a good place to host FOSS projects.

If you are a contributor who personally has already quit using GitHub, please
email me at **bellKevin@pm.me** for how to send us contributions without
using GitHub directly.

Any use of this project's code by GitHub Copilot, past or present, is done
without our permission.  We do not consent to GitHub's use of this project's
code in Copilot.

![Logo of the GiveUpGitHub campaign](https://sfconservancy.org/img/GiveUpGitHub.png)

<p align="right">(<a href="#readme-top">back to top</a>)</p>
