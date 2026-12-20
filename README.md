# CS 300: Data Structures and Algorithms

**Southern New Hampshire University**  
**Dustin Molitor**

## About This Repository

This repository holds my portfolio artifacts for CS 300. Both projects were built around the ABCU Advising Assistance Program, a tool that helps academic advisors at ABC University look up Computer Science courses and their prerequisites.

## Artifacts

- **Project One: Pseudocode and Runtime Analysis** (`CS 300 Project One Pseudocode and Runtime Analysis.docx`): pseudocode for loading and searching the course data with a vector, a hash table, and a binary search tree, plus a line-by-line runtime analysis, a memory comparison, and my recommendation of which structure to use.
- **Project One Milestones** (`CS 300 Project One Milestone One Vector Pseudocode.docx`, `CS 300 Project One Milestone Two Hash Table Pseudocode.docx`, `CS 300 Project One Milestone Three Binary Search Tree Pseudocode.docx`): the pseudocode I wrote for each data structure before combining them into the final analysis.
- **Project Two: Advising Assistance Program** (`ProjectTwo.cpp`): working C++ code that loads the course file, validates every line, stores the courses in a hash table, prints the full course list in alphanumeric order, and looks up a single course with its prerequisites.
- **Course data file** (`CS 300 ABCU_Advising_Program_Input.csv`): the ABCU course data the program reads. Put it in the same folder as the compiled program and press Enter at the file name prompt to load it.

To build and run the program: `g++ -std=c++11 -o ProjectTwo ProjectTwo.cpp`, then `./ProjectTwo`.

## Reflection

### What was the problem you were solving in the projects for this course?

ABCU's advisors needed a quick way to see every Computer Science course in order and to look up any one course along with its prerequisites. The course data came in a plain text file, so the program had to read it, catch bad lines, store the courses in a data structure, and answer those two questions from a simple menu. Project One was about choosing the right data structure for that job, and Project Two was about building it.

### How did you approach the problem? Consider why data structures are important to understand.

I started by writing pseudocode for the same program three times, once each with a vector, a hash table, and a binary search tree. Then I worked out the runtime of each one line by line. That made the tradeoffs concrete. A vector is simple and small in memory, but finding a course means checking them one at a time. A tree keeps everything sorted, but its speed depends on how balanced it stays. A hash table finds a course in about constant time on average, and it only has to be sorted once when printing the full list. I also compared memory use. My hash table with 179 buckets used more memory than the vector for a small catalog, but it handled lookups best as the number of courses grew. I recommended the hash table and used it in Project Two with quicksort for the alphanumeric list. This showed me why data structures matter: the same program can be fast or slow depending on how the data is stored, and you can't make a good choice without knowing how each structure behaves.

### How did you overcome any roadblocks you encountered while going through the activities or project?

My first loader skipped malformed lines and empty prerequisite fields without saying anything. My instructor pointed out that those should count as validation failures, so I rewrote the checks to reject bad data and report it. Later, I noticed the official sample output listed CSCI301 before CSCI300, which isn't actually alphanumeric order. Instead of copying the sample, I kept the correct sort and documented the difference in my code comments so it wouldn't look like a mistake. I also tested boundary cases like forced hash collisions and sorting lists in many different starting orders, because my Project One feedback mentioned that as an area to improve. In Eclipse, a build kept failing because old copies of the program were still running and locking the file. Stopping those runs fixed it.

### How has your work on this project expanded your approach to designing software and developing programs?

I now plan before I code. Writing pseudocode and doing the runtime analysis first meant that by the time I wrote the C++ code, the hard decisions were already made, and Project Two mostly followed the design I had already worked out. I also think more about how a program will scale. A choice that seems fine for eight courses can fall apart at ten thousand, so I compare options with growth in mind instead of just picking whatever works first.

### How has your work on this project evolved the way you write programs that are maintainable, readable, and adaptable?

I keep each function focused on one job, like loading, validating, searching, or printing, and I named them to match my pseudocode so the design and the code line up. I put values like the bucket count in named constants instead of scattering numbers through the code. I validate input up front so bad data can't cause problems later, and I write comments that explain why something is done, not just what it does. Because the data structure sits behind a small set of functions, I could switch from a hash table to a tree later without rewriting the menu or the file loading.
