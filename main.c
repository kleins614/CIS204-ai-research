#include "helpers.h"
#include <stdlib.h>
#include <stdio.h>
#include <string.h>

int readLine(char text[], int size)
{
    if (text == NULL || size <= 0 || fgets(text, size, stdin) == NULL) {
        return 0;
    }

    text[strcspn(text, "\n")] = '\0';
    return 1;
}

// WRITTEN WITHOUT AI
int main(void)
{
    Character *characters = NULL;
    int characterCount = 0;
    int capacity = 0;
    int choice;
    char filename[50] = "characters.txt";

    char name[50];
    char className[30];
    int level;
    int hp;
    int index;

    loadCharacters(filename, &characters, &characterCount, &capacity);

    printf("Size of one record: %zu bytes\n", sizeof(Character));
    printf("Address of a local variable: %p\n", (void *)&characterCount);
    printf("Address of record 0: %p\n", (void *)&characters[0]);

    do
    {
        displayMenu();

        if (scanf("%d", &choice) != 1)
        {
            printf("Invalid input.\n");
            choice = 0;
        }
        getchar();

        switch (choice)
        {
            case 1:
                printf("Enter character name: ");
                readLine(name, sizeof(name));

                printf("Enter character class: ");
                readLine(className, sizeof(className));

                printf("Enter level: ");
                if (scanf("%d", &level) != 1)
                {
                    printf("Invalid input.\n");
                    level = 0;
                }
                getchar();

                printf("Enter HP: ");
                if (scanf("%d", &hp) != 1)
                {
                    printf("Invalid input.\n");
                    hp = 0;
                }
                getchar();

                if (addCharacter(&characters, &characterCount, &capacity,
                                 name, className, level, hp))
                {
                    printf("Character added successfully.\n");
                }
                else
                {
                    printf("Failed to add character.\n");
                }
                break;

            case 2:
                displayCharacters(characters, characterCount);
                break;

            case 3:
                printf("Enter character name to search: ");
                readLine(name, sizeof(name));

                index = searchCharacter(characters, characterCount, name);

                if (index != -1)
                {
                    printf("Character found:\n");
                    printf("Name: %s\n", characters[index].name);
                    printf("Class: %s\n", characters[index].className);
                    printf("Level: %d\n", characters[index].level);
                    printf("HP: %d\n", characters[index].hp);
                }
                else
                {
                    printf("Character not found.\n");
                }
                break;

            case 4:
                printf("Enter character name to update: ");
                readLine(name, sizeof(name));

                printf("Enter new class: ");
                readLine(className, sizeof(className));

                printf("Enter new level: ");
                if (scanf("%d", &level) != 1)
                {
                    printf("Invalid input.\n");
                    level = 0;
                }
                getchar();

                printf("Enter new HP: ");
                if (scanf("%d", &hp) != 1)
                {
                    printf("Invalid input.\n");
                    hp = 0;
                }
                getchar();

                updateCharacter(characters, characterCount,
                                name, className, level, hp);
                break;

            case 5:
                if (saveCharacters(filename, characters, characterCount))
                {
                    printf("Characters saved successfully.\n");
                }
                else
                {
                    printf("Error saving characters.\n");
                }
                break;

            case 6:
                printf("Exiting program...\n");
                break;

            default:
                printf("Invalid menu choice.\n");
        }

    } while (choice != 6);

    saveCharacters(filename, characters, characterCount);

    free(characters);

    return 0;
}