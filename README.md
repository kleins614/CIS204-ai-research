# CIS204-ai-research

1. Program Purpose
Identify a problem that will be solved by your program?

Many role-playing game (RPG) players create multiple characters and have trouble keeping track of their statistics, levels, classes, and health values. Managing character information on paper can become disorganized and difficult to update.

What will someone use your program to do?

Users will use the program to create, view, search, update, and save RPG character records.

How does your program solve this problem?

The program stores character information in a growing array and saves records to a file. Users can add new characters, edit existing characters, search for characters by name, view all characters, and reload saved information when the program starts.


2. Input, Output, and Memory Management
What input(s) will a user need to provide?
- Character Name
- Character Class
- Character Level
- Health Points (HP)
- Menu selections

What output is the program expected to generate?
- List of all characters
- Search results
- Confirmation messages when characters are added or updated
- Error messages for invalid input
- Loaded character information from saved files

What variables will your program need to define?

int characterCount;
int capacity;
int choice;
char filename[50] = "characters.txt";

The filename variable will be passed to the loadCharacters() and saveCharacters() functions so the program knows which file to read from and write to.

Variables inside each record:

char name[50];
char className[30];
int level;
int hp;

Identify which of your program's data will live on the stack and which data will live on the heap? Explain why.

Stack:

- Menu choices
- Loop counters
- Temporary variables
- Function parameters

Heap:

- Dynamic array of Character records

The array will be stored on the heap using malloc() and realloc() because the number of characters is unknown when the program starts and the array must be able to grow.

Estimate how many bytes your program will need to hold 10 records and 1,000 records. Show the arithmetic you used.

Character struct:

char name[50];
char className[30];
int level;
int hp;

Estimated size:

name = 50 bytes
className = 30 bytes
level = 4 bytes
hp = 4 bytes

Estimated Total = 88 bytes per record

For 10 records:
88 × 10 = 880 bytes

For 1,000 records:
88 × 1000 = 88,000 bytes

Approximately 88 KB


3. Functions Needed

Example:

int addNumbers(int a, int b);

List 5-8 functions your program will require.

void displayMenu();

int loadCharacters(const char filename[], Character **characters, int *count, int *capacity);

int saveCharacters(const char filename[], Character *characters, int count);

int addCharacter(Character **characters, int *count, int *capacity, char name[], char className[], int level, int hp);

void displayCharacters(Character *characters, int count);

int searchCharacter(Character *characters, int count, char name[]);

void updateCharacter(Character *characters, int count, char name[], char className[], int level, int hp);

int growArray(Character **characters, int *capacity);

Function that changes a value through a pointer:

int growArray(Character **characters, int *capacity);

This function changes the array pointer and capacity through pointer parameters and returns a status code indicating success or failure.

Function that searches records:

int searchCharacter(Character *characters, int count, char name[]);

This function returns the index of the character if found. If the character is not found, it returns -1.

Function that I will write myself without AI:

int searchCharacter(Character *characters, int count, char name[]);

I will write this function myself without AI assistance. The function will loop through all records and compare the entered name with the name stored in each character record.

4. Data Structures

Define a simple struct to use in your program

typedef struct
{
    char name[50];
    char className[30];
    int level;
    int hp;
} Character;

This structure stores information about an RPG character, including the character's name, class, level, and health points.

This struct should represent the “object” of your program

The struct represents an RPG character.

Why does a growing array fit your program better than a fixed-size array?

A growing array allows the user to continue adding new characters without knowing ahead of time how many will be needed. A fixed-size array could run out of space or waste memory.

When would a linked list be a better choice?

A linked list would be better if records were frequently inserted or removed in the middle of the collection because linked lists do not require shifting elements.


5. File Responsibilities
main.c

Contains the main menu, user interaction, program loop, and calls the helper functions.

helpers.h

Contains structure definitions and function prototypes used throughout the project.

helpers.c

Contains all helper function implementations such as adding, searching, saving, loading, and displaying character records.

Data File

File Name:
characters.txt

Example Record:

Aldric,Warrior,10,250

Format

Name,Class,Level,HP

Each record is stored on its own line and values are separated by commas.
Character names and class names cannot contain commas because commas are used as field separators. A comma inside a name or class would break the file format and make the record difficult to read correctly.

6. Test Plan

| Test Case | Input Typed | Expected Output | Why It Matters |
|-----------|-------------|----------------|----------------|
| Normal Input | 1, Aldric, Warrior, 10, 250 | Character added successfully. Name: Aldric Class: Warrior Level: 10 HP: 250 | Verifies normal program operation |
| Boundary Value | 1, Novice, Mage, 0, 50 | Character added successfully. Name: Novice Class: Mage Level: 0 HP: 50 | Tests a lower boundary value |
| Invalid Input | 1, Aldric, Warrior, abc, 250 | Error: Level must be a number. | Tests input validation |
| Empty Search | 3, Aldric | Character not found. | Tests searching when no records exist |
| Array Growth | Add enough characters to exceed capacity | Array expanded successfully. Character added successfully. | Tests dynamic memory allocation using realloc() |
| Save and Reload | Save records, quit, restart program | Records loaded successfully. Previously saved characters are displayed. | Tests file persistence |

7. Research Plan

Artificial Intelligence will be used as a coding assistant throughout the development process of this RPG Character Manager project. I will first create the design independently and then use AI to help generate portions of the C code. AI will be used to explain concepts such as dynamic memory allocation, file input/output, pointers, structures, and array resizing. I will compare the generated code with class materials to ensure I understand how the code works before using it.

When errors occur, I will provide AI with compiler messages and ask for explanations of the problems. AI will also assist with debugging memory issues involving malloc, realloc, and file operations. However, I will not simply copy code without understanding it. I will test all generated code myself and verify that it meets the project requirements.

To ensure proper documentation, I will save screenshots showing how I asked AI for assistance and how I used its responses. I will use AI to review functions, suggest improvements, and help identify bugs during testing. AI will also help explain why certain solutions work so I can improve my understanding of C programming concepts.

In addition, I will use AI to review my program structure and provide suggestions for improving efficiency, readability, and organization. If multiple solutions are available, I will ask AI to explain the advantages and disadvantages of each approach so I can make informed decisions during development. This will help me learn best programming practices while completing the project.

By using AI as a learning tool instead of a replacement for programming knowledge, I can accelerate development while still demonstrating my ability to design, code, test, and debug a complete C program.

Example AI Prompts:
"Write a C function that dynamically grows an array of structures using realloc."
"Explain how to save and load records from a text file in C."
"Help me debug a segmentation fault caused by dynamic memory allocation."
"Show an example of searching for a structure by name in C."
"Review my C code and identify possible memory leaks."

## Technical Decisions

I improved the program by checking the return value of every scanf() call before using the data entered by the user. This prevents invalid input from being processed as valid data and helps avoid unexpected behavior.

This solution is better because it improves input validation and makes the program more reliable. By checking user input, the program can detect errors and respond appropriately instead of using incorrect values.