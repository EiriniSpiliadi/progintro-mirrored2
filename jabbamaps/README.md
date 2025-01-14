## PROJECT'S TITLE:
   HW2- Jabbamaps (jabbamaps.c)   
## AUTHOR:
   Eirini Spiliadi   
## TABLE OF CONTENTS
1. Overview
2. Build
3. Usage
4. Demo
5. Bibliography/References

### 1. OVERVIEW:
This program is an attempt to simulate the **Travelling Salesman Problem**. More specifically, this algorithm is used to find which is the best route that someone should follow in order to visit every single city that is mentioned in a certain file (format: city1-city2: distance), but with the minimum kilometric cost possible. For more information, you can visit: https://progintro.github.io/assets/pdf/hw2.pdf

### *2.BUILD*
This program, apart from the library stdio.h, uses also the library **string.h**, which is used for the program to be able to use the command **strcmp** and **strcpy**. This is a built-in library function that is used for string comparison and string copy, respectively. In addition, in order to pass command-line arguments, it is important to define the main function with two arguments: argc and argv. More specifically:

-argc is an integer variable that stores the number of command-line arguments passed by the user including the name of the program, and

-argv is an array of character pointers listing all the arguments given from the user.

Moreover, the functions that were used in order to built this program are:

-**TSP**: This function is used to check if a city has been visited, in order not to calculate the same city twice or more.

-**printPath**: With this (void) function, we can print the best route that we should follow. 

What is more, in this program, the following commands are also used: 

-**fopen**: The fopen() function is used to open a file in the specified mode.

-**fclose**: The fclose() function is used to close a file that was previously opened.

-**fscanf**: The fscanf() function is used to read the formatted input from the given file. 

-**feof**: The feof() function is the end-of-file indicator for the given file.

-**fseek**: The fseek() function is used to move the file pointer associated with a given file to a specific position.

-**fgets**: The fgets() function is used to read the given number of characters of a line from input stream and stores it into the specified string.

### *3. USAGE*
Τhe following command compiles the program into code:
```
linux28:/home/users/sdi2400184/hw2-EiriniSpiliadi/jabbamaps/src> gcc -m32 -Ofast -Wall -Wextra -Werror -pedantic -o jabbamaps jabbamaps.c
linux28:/home/users/sdi2400184/hw2-EiriniSpiliadi/jabbamaps/src> ./jabbamaps 
```
After using the second command, you need to also provide the program with a file. Otherwise, the following message will be printed:
Usage: ./jabbamaps <filename> 

### *4. DEMO*
After compiling the program, you can run it. 
```
linux28:/home/users/sdi2400184/hw2-EiriniSpiliadi/jabbamaps/src> ./jabbamaps 
Usage: ./jabbamaps <filename>
linux28:/home/users/sdi2400184/hw2-EiriniSpiliadi/jabbamaps/src> echo $?
1
linux28:/home/users/sdi2400184/hw2-EiriniSpiliadi/jabbamaps/src> cat map.txt
Athens-Kastoria: 467
Athens-Alexandroupoli: 800
Athens-Corinth: 82
Athens-Grevena: 403
Kastoria-Grevena: 76
Kastoria-Corinth: 487
Kastoria-Alexandroupoli: 488
Grevena-Alexandroupoli: 463
Grevena-Corinth: 418
Alexandroupoli-Corinth: 830
linux28:/home/users/sdi2400184/hw2-EiriniSpiliadi/jabbamaps/src>./jabbamaps map.txt
We will visit the cities in the following order:
Athens -(82)-> Corinth -(418)-> Grevena -(76)-> Kastoria -(488)-> Alexandroupoli
Total cost: 1064
linux28:/home/users/sdi2400184/hw2-EiriniSpiliadi/jabbamaps/src> echo $?
0
```

In addition, if you want to calculate the execution time of this program, you can do it by running the following command:
```
linux28:/home/users/sdi2400184/hw2-EiriniSpiliadi/jabbamaps/src> time ./jabbamaps map.txt
We will visit the cities in the following order:
Athens -(82)-> Corinth -(418)-> Grevena -(76)-> Kastoria -(488)-> Alexandroupoli
Total cost: 1064
0.000u 0.003s 0:00.00 0.0%      0+0k 0+0io 0pf+0w
```

### *5. BIBLIOGRAPHY/REFERENCES*

- https://progintro.github.io/assets/pdf/hw2.pdf

- https://www.geeksforgeeks.org/c-fopen-function-with-examples/

- https://www.geeksforgeeks.org/scanf-and-fscanf-in-c/

- https://www.geeksforgeeks.org/command-line-arguments-in-c-cpp/

-  https://www.geeksforgeeks.org/what-is-readme-md-file/?source=post_page-----8aad4e4e2a15--------------------------------#contents-of-readme-file

- https://www.geeksforgeeks.org/fseek-in-c-with-example/

- https://www.geeksforgeeks.org/fclose-function-in-c/

- https://www.tutorialspoint.com/c_standard_library/c_function_feof.htm

- https://www.geeksforgeeks.org/c-program-to-sort-an-array-in-ascending-order/

- https://www.geeksforgeeks.org/fprintf-in-c/

- https://github.com/progintro/data/blob/main/text/tatooine.txt
  
- https://sahebg.github.io/computersceince/travelling-salesman-problem-c-program/

- https://www.geeksforgeeks.org/shortest-path-algorithm-in-c

- https://www.geeksforgeeks.org/fgets-function-in-c/

- https://www.geeksforgeeks.org/travelling-salesman-problem-implementation-using-backtracking/

- https://www.geeksforgeeks.org/traveling-salesman-problem-tsp-implementation/

- https://www.w3schools.com/c/ref_stdio_sscanf.php

- https://www.geeksforgeeks.org/multidimensional-arrays-in-c/
