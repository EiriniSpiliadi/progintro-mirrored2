## PROJECT'S TITLE:
  HW2- Future (future.c)
## AUTHOR:
  Eirini Spiliadi
## TABLE OF CONTENTS:
  1. Overview
  2. Build
  3. Usage
  4. Demo
  5. Bibliography/References

### *1. OVERVIEW*
This program is an attempt to simulate the **Simple Moving Average**. More specifically, this algorithm is used to calculate and to analyze data points by creating a series of averages of different selections of numbers that are given from a certain file. In other words, this program calculates the average of the numbers that are selected, starting from the last and ending at the firsτ. For more information, you can visit: https://progintro.github.io/assets/pdf/hw2.pdf

### *2.BUILD*
This program, apart from the library stdio.h, uses also the library **stdlib.h**, which is used for the program to be able to use the command **atoll** and **malloc**. The command **atoll** is used to convert a string passed as an argument (which is given from the user) into a long long integer number. The command **malloc** is used for dynamic memory allocation. In addition, in order to pass command-line arguments, it is important to define the main function with two arguments: argc and argv. More specifically:

-argc is an integer variable that stores the number of command-line arguments passed by the user including the name of the program, and

-argv is an array of character pointers listing all the arguments given from the user.

Moreover, the functions that were used in order to built this program are:

-**insert_at_start**: With this (void) function, a list is created and the data (from the main function) are inserted in the beginning of the list.

-**moving_average**: This function is used in order for the user to be able to calculate the moving average, in other words a specific average based on the size of the window given from the user.

What is more, in this program, the following commands are also used: 

-**fopen**: The fopen() function is used to open a file in the specified mode.

-**fclose**: The fclose() function is used to close a file that was previously opened.

-**fscanf**: The fscanf() function is used to read the formatted input from the given file. 

-**feof**: The feof() function is the end-of-file indicator for the given file.

-**fseek**: The fseek() function is used to move the file pointer associated with a given file to a specific position.

Furthermore, in this program a **struct** is also used. A struct is a user-defined data type that can be used to group items of possibly different types into a single type. In this case, the struct is used for the definition of a list.  
Lastly, the command **typedef** is used to provide existing data types with a new name. In our case, it used in order to define a list.

### *3. USAGE*
Τhe following command compiles the program into code:
```
linux14:/home/users/sdi2400184/hw2-EiriniSpiliadi/future/src> gcc -Os -Wall -Wextra -Werror -pedantic -o future future.c
linux14:/home/users/sdi2400184/hw2-EiriniSpiliadi/future/src> ./future  
```
After using the second command, you need to also provide the program with a file or a file and a window size. Otherwise, the following message will be printed:
Usage: ./future <filename> [--window N (default: 50)]


### *4. DEMO*
After compiling the program, you can run it. 
```
linux14:/home/users/sdi2400184/hw2-EiriniSpiliadi/future/src>./future
Usage: ./future <filename> [--window N (default: 50)]
linux14:/home/users/sdi2400184/hw2-EiriniSpiliadi/future/src>cat values.txt
9 8 10 25 35
linux14:/home/users/sdi2400184/hw2-EiriniSpiliadi/future/src>./future values.txt --window 1
35.00
linux14:/home/users/sdi2400184/hw2-EiriniSpiliadi/future/src>echo $?
0
linux14:/home/users/sdi2400184/hw2-EiriniSpiliadi/future/src>/.future values.txt --window 2
30.00
linux14:/home/users/sdi2400184/hw2-EiriniSpiliadi/future/src>/.future values.txt --window 3
23.33
linux14:/home/users/sdi2400184/hw2-EiriniSpiliadi/future/src>/.future values.txt --window 4
19.50
linux14:/home/users/sdi2400184/hw2-EiriniSpiliadi/future/src>/.future values.txt --window 5
17.40
linux14:/home/users/sdi2400184/hw2-EiriniSpiliadi/future/src>/.future values.txt --window 0
Window is too small!
linux14:/home/users/sdi2400184/hw2-EiriniSpiliadi/future/src>echo $?
1
linux14:/home/users/sdi2400184/hw2-EiriniSpiliadi/future/src>/.future values.txt --window 10
Window is too large!
```

In addition, if you want to calculate the execution time of this program, you can do it by running the following command:
```
linux14:/home/users/sdi2400184/hw2-EiriniSpiliadi/future/src>time ./future values.txt --window 5
17.40
0.000u 0.002s 0:00.00 0.0%      0+0k 0+0io 0pf+0w
```


### *5. BIBLIOGRAPHY/REFERENCES*
- https://progintro.github.io/assets/pdf/hw2.pdf

- https://en.wikipedia.org/wiki/Moving_average

- https://www.geeksforgeeks.org/c-fopen-function-with-examples/

- https://www.geeksforgeeks.org/scanf-and-fscanf-in-c/

- https://www.geeksforgeeks.org/dynamic-memory-allocation-in-c-using-malloc-calloc-free-and-realloc/

- https://www.geeksforgeeks.org/structures-c/

- https://www.geeksforgeeks.org/typedef-in-c/

- https://www.tutorialspoint.com/c_standard_library/stdlib_h.htm

- https://www.geeksforgeeks.org/command-line-arguments-in-c-cpp/

-  https://www.geeksforgeeks.org/what-is-readme-md-file/?source=post_page-----8aad4e4e2a15--------------------------------#contents-of-readme-file

- https://www.geeksforgeeks.org/fseek-in-c-with-example/

- https://www.geeksforgeeks.org/fclose-function-in-c/

- https://www.tutorialspoint.com/c_standard_library/c_function_feof.htm

- https://www.geeksforgeeks.org/program-to-find-simple-moving-average-set-2/

- https://www.geeksforgeeks.org/fprintf-in-c/
