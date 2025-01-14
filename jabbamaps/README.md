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








https://progintro.github.io/assets/pdf/hw2.pdf
https://www.geeksforgeeks.org/c-program-to-sort-an-array-in-ascending-order/
https://www.geeksforgeeks.org/fprintf-in-c/
https://www.geeksforgeeks.org/scanf-and-fscanf-in-c/
https://www.geeksforgeeks.org/c-fopen-function-with-examples/
https://github.com/progintro/data/blob/main/text/tatooine.txt
https://sahebg.github.io/computersceince/travelling-salesman-problem-c-program/



GIA TO FUTURE: https://www.geeksforgeeks.org/program-to-find-simple-moving-average-set-2/


https://www.geeksforgeeks.org/shortest-path-algorithm-in-c/
