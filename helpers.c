#include "helpers.h"

#include <limits.h>
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

/* List the available character-management actions, then prompt the user to
   choose which action to perform. */
void displayMenu(void)
{
    printf("\nCharacter Manager\n");
    printf("1. Add character\n");
    printf("2. Display characters\n");
    printf("3. Search for a character\n");
    printf("4. Update a character\n");
    printf("5. Save characters\n");
    printf("6. Exit\n");
    printf("Choose an option: ");
}

/* Open the named file, read its comma-separated records one at a time, and
   ensure the array has room before storing each parsed Character. Update the
   count and capacity as records are added, then report whether loading succeeded. */
int loadCharacters(const char filename[], Character **characters, int *count, int *capacity)
{
    FILE *file;
    char line[128];
    int success = 1;

    if (filename == NULL || characters == NULL || count == NULL || capacity == NULL ||
        *capacity < 0 || (*capacity > 0 && *characters == NULL)) {
        return 0;
    }

    file = fopen(filename, "r");
    if (file == NULL) {
        return 0;
    }

    *count = 0;
    while (fgets(line, sizeof line, file) != NULL) {
        Character character;
        char extra;
        int fields;

        if (strchr(line, '\n') == NULL && !feof(file)) {
            int ch;

            while ((ch = fgetc(file)) != '\n' && ch != EOF) {
            }
            success = 0;
            break;
        }

        fields = sscanf(line, "%49[^,],%29[^,],%d,%d %c",
                        character.name, character.className,
                        &character.level, &character.hp, &extra);
        if (fields != 4) {
            success = 0;
            break;
        }

        if (*count == *capacity && !growArray(characters, capacity)) {
            success = 0;
            break;
        }

        (*characters)[*count] = character;
        ++*count;
    }

    if (ferror(file)) {
        success = 0;
    }
    if (fclose(file) != 0) {
        success = 0;
    }

    return success;
}

/* Open the named file for writing, write each Character as a comma-separated
   record on its own line, and report whether the save operation succeeded. */
int saveCharacters(const char filename[], Character *characters, int count)
{
    FILE *file;
    int success = 1;
    int i;

    if (filename == NULL || count < 0 || (count > 0 && characters == NULL)) {
        return 0;
    }

    file = fopen(filename, "w");
    if (file == NULL) {
        return 0;
    }

    for (i = 0; i < count; ++i) {
        if (strchr(characters[i].name, ',') != NULL ||
            strchr(characters[i].className, ',') != NULL ||
            fprintf(file, "%s,%s,%d,%d\n", characters[i].name,
                    characters[i].className, characters[i].level,
                    characters[i].hp) < 0) {
            success = 0;
            break;
        }
    }

    if (fclose(file) != 0) {
        success = 0;
    }

    return success;
}

/* Check whether the array has capacity for another Character and grow it if
   necessary. Copy the supplied values into the next slot and increment the count. */
int addCharacter(Character **characters, int *count, int *capacity, char name[], char className[], int level, int hp)
{
    size_t nameLength;
    size_t classLength;
    Character *newCharacter;

    if (characters == NULL || count == NULL || capacity == NULL ||
        name == NULL || className == NULL || *count < 0 || *capacity < 0 ||
        *count > *capacity || (*capacity > 0 && *characters == NULL)) {
        return 0;
    }

    nameLength = strlen(name);
    classLength = strlen(className);
    if (nameLength == 0 || nameLength >= sizeof (*characters)[0].name ||
        classLength == 0 || classLength >= sizeof (*characters)[0].className ||
        strchr(name, ',') != NULL || strchr(className, ',') != NULL) {
        return 0;
    }

    if (*count == *capacity && !growArray(characters, capacity)) {
        return 0;
    }

    newCharacter = &(*characters)[*count];
    memcpy(newCharacter->name, name, nameLength + 1);
    memcpy(newCharacter->className, className, classLength + 1);
    newCharacter->level = level;
    newCharacter->hp = hp;
    ++*count;

    return 1;
}

/* Iterate through the array and print each Character's name, class, level,
   and hit points in a readable format. */
void displayCharacters(Character *characters, int count)
{
    int i;

    if (count <= 0) {
        printf("No characters to display.\n");
        return;
    }
    if (characters == NULL) {
        fprintf(stderr, "Cannot display characters: the character array is unavailable.\n");
        return;
    }

    for (i = 0; i < count; ++i) {
        printf("Name: %s, Class: %s, Level: %d, HP: %d\n",
               characters[i].name, characters[i].className,
               characters[i].level, characters[i].hp);
    }
}

/* Examine each Character in order, compare its name with the requested name,
   and return the matching index; return -1 if the entire array has no match. */

   // WRITTEN WITHOUT AI
int searchCharacter(Character *characters, int count, char name[])
{
    int i;

    if (characters == NULL || name == NULL || count <= 0)
    {
        return -1;
    }

    for (i = 0; i < count; i++)
    {
        if (strcmp(characters[i].name, name) == 0)
        {
            return i;
        }
    }

    return -1;
}

/* Find the Character with the requested name and replace its class, level,
   and hit points with the supplied values. */
void updateCharacter(Character *characters, int count, char name[], char className[], int level, int hp)
{
    int i;
    size_t classLength;

    if (characters == NULL || name == NULL || className == NULL ||
        count <= 0 || (classLength = strlen(className)) == 0 ||
        classLength >= sizeof characters[0].className ||
        strchr(className, ',') != NULL) {
        fprintf(stderr, "Cannot update character: invalid input or empty character list.\n");
        return;
    }

    for (i = 0; i < count; ++i) {
        if (strcmp(characters[i].name, name) == 0) {
            memcpy(characters[i].className, className, classLength + 1);
            characters[i].level = level;
            characters[i].hp = hp;
            printf("Character updated successfully.\n");
            return;
        }
    }

    printf("Character not found.\n");
}

/* Determine a larger capacity, resize the array while preserving existing
   records, and update the pointer and capacity only when resizing succeeds. */
int growArray(Character **characters, int *capacity)
{
    int newCapacity;
    Character *resizedCharacters;

    if (characters == NULL || capacity == NULL || *capacity < 0) {
        return 0;
    }

    if (*capacity == 0) {
        newCapacity = 4;
    } else {
        if (*capacity > INT_MAX / 2) {
            return 0;
        }
        newCapacity = *capacity * 2;
    }

    if ((size_t)newCapacity > (size_t)-1 / sizeof **characters) {
        return 0;
    }

    resizedCharacters = realloc(*characters, (size_t)newCapacity * sizeof **characters);
    if (resizedCharacters == NULL) {
        return 0;
    }

    *characters = resizedCharacters;
    *capacity = newCapacity;
    return 1;
}
