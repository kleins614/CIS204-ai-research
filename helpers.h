#ifndef HELPERS_H
#define HELPERS_H

typedef struct
{
    char name[50];
    char className[30];
    int level;
    int hp;
} Character;

void displayMenu(void);
int loadCharacters(const char filename[], Character **characters, int *count, int *capacity);
int saveCharacters(const char filename[], Character *characters, int count);
int addCharacter(Character **characters, int *count, int *capacity, char name[], char className[], int level, int hp);
void displayCharacters(Character *characters, int count);
int searchCharacter(Character *characters, int count, char name[]);
void updateCharacter(Character *characters, int count, char name[], char className[], int level, int hp);
int growArray(Character **characters, int *capacity);

#endif
