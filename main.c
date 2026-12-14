
#include <stdio.h>
#include <string.h>
#include <ctype.h>
#include <stdlib.h>

#define MAX 50
#define LEN 100


char dish[MAX][LEN];
char ingredient[MAX][LEN];
char mainIngredient[MAX][LEN];
int cookingTime[MAX];

int n = 5;

void removeNewline(char str[]);
void formatText(char str[]);
int containsIgnoreCase(char text[], char search[]);
void displayRecipes();
void addRecipe();
void updateRecipe();
void deleteRecipe();
void searchRecipe();
void searchIngredient();
void sortByDish();
void sortByTime();

void removeNewline(char str[]) {
    str[strcspn(str, "\n")] = '\0';
}

void formatText(char str[]) {
    int newWord = 1;

    for (int i = 0; str[i] != '\0'; i++) {
        if (isspace((unsigned char)str[i])) {
            newWord = 1;
        } else {
            if (newWord)
                str[i] = toupper((unsigned char)str[i]);
            else
                str[i] = tolower((unsigned char)str[i]);

            newWord = 0;
        }
    }
}

int containsIgnoreCase(char text[], char search[]) {
    char tempText[LEN];
    char tempSearch[LEN];

    strcpy(tempText, text);
    strcpy(tempSearch, search);

    for (int i = 0; tempText[i]; i++)
        tempText[i] = tolower((unsigned char)tempText[i]);

    for (int i = 0; tempSearch[i]; i++)
        tempSearch[i] = tolower((unsigned char)tempSearch[i]);

    return strstr(tempText, tempSearch) != NULL;
}

void displayRecipes() {
    if (n == 0) {
        printf("\nNo recipes available.\n");
        return;
    }

    printf("\n================ RECIPE BOX ================\n");
    printf("%-5s %-20s %-20s %-20s %-10s\n",
           "No.", "Dish", "Ingredients",
           "Main Ingredient", "Time");

    printf("--------------------------------------------------------------------------\n");

    for (int i = 0; i < n; i++) {
        printf("%-5d %-20s %-20s %-20s %-10d\n",
               i + 1, dish[i], ingredient[i],
               mainIngredient[i], cookingTime[i]);
    }
}

void addRecipe() {
    if (n >= MAX) {
        printf("\nRecipe box is full!\n");
        return;
    }

    printf("\nEnter Dish Name: ");
    fgets(dish[n], LEN, stdin);
    removeNewline(dish[n]);
    formatText(dish[n]);

    printf("Enter Ingredients: ");
    fgets(ingredient[n], LEN, stdin);
    removeNewline(ingredient[n]);
    formatText(ingredient[n]);

    printf("Enter Main Ingredient: ");
    fgets(mainIngredient[n], LEN, stdin);
    removeNewline(mainIngredient[n]);
    formatText(mainIngredient[n]);

    do {
        printf("Enter Cooking Time (minutes): ");

        if (scanf("%d", &cookingTime[n]) != 1) {
            printf("Invalid input. Enter a number.\n");
            while (getchar() != '\n');
            cookingTime[n] = -1;
        } else if (cookingTime[n] < 0) {
            printf("Cooking time cannot be negative.\n");
        }
    } while (cookingTime[n] < 0);

    while (getchar() != '\n');

    n++;
    printf("\nRecipe added successfully!\n");
}

void updateRecipe() {
    int pos, choice;

    if (n == 0) {
        printf("\nNo recipes to update.\n");
        return;
    }

    displayRecipes();

    printf("\nEnter recipe number to update: ");
    if (scanf("%d", &pos) != 1) {
        printf("Invalid input.\n");
        while (getchar() != '\n');
        return;
    }
    while (getchar() != '\n');

    if (pos < 1 || pos > n) {
        printf("Invalid recipe number.\n");
        return;
    }

    pos--;

    printf("\n1. Dish Name\n");
    printf("2. Ingredients\n");
    printf("3. Main Ingredient\n");
    printf("4. Cooking Time\n");
    printf("Choose field: ");

    if (scanf("%d", &choice) != 1) {
        printf("Invalid input.\n");
        while (getchar() != '\n');
        return;
    }
    while (getchar() != '\n');

    switch (choice) {
        case 1:
            printf("Enter new dish name: ");
            fgets(dish[pos], LEN, stdin);
            removeNewline(dish[pos]);
            formatText(dish[pos]);
            break;

        case 2:
            printf("Enter new ingredients: ");
            fgets(ingredient[pos], LEN, stdin);
            removeNewline(ingredient[pos]);
            formatText(ingredient[pos]);
            break;

        case 3:
            printf("Enter new main ingredient: ");
            fgets(mainIngredient[pos], LEN, stdin);
            removeNewline(mainIngredient[pos]);
            formatText(mainIngredient[pos]);
            break;

        case 4:
            printf("Enter new cooking time: ");
            if (scanf("%d", &cookingTime[pos]) != 1 ||
                cookingTime[pos] < 0) {
                printf("Invalid cooking time.\n");
                cookingTime[pos] = 0;
            }
            while (getchar() != '\n');
            break;

        default:
            printf("Invalid field choice.\n");
            return;
    }

    printf("\nRecipe updated successfully!\n");
}

void deleteRecipe() {
    int pos;

    if (n == 0) {
        printf("\nNo recipes to delete.\n");
        return;
    }

    displayRecipes();

    printf("\nEnter recipe number to delete: ");
    if (scanf("%d", &pos) != 1) {
        printf("Invalid input.\n");
        while (getchar() != '\n');
        return;
    }
    while (getchar() != '\n');

    if (pos < 1 || pos > n) {
        printf("Invalid recipe number.\n");
        return;
    }

    pos--;

    for (int i = pos; i < n - 1; i++) {
        strcpy(dish[i], dish[i + 1]);
        strcpy(ingredient[i], ingredient[i + 1]);
        strcpy(mainIngredient[i], mainIngredient[i + 1]);
        cookingTime[i] = cookingTime[i + 1];
    }

    n--;
    printf("\nRecipe deleted successfully!\n");
}

void searchRecipe() {
    char search[LEN];
    int found = 0;

    printf("\nEnter dish name to search: ");
    fgets(search, LEN, stdin);
    removeNewline(search);

    for (int i = 0; i < n; i++) {
        if (containsIgnoreCase(dish[i], search)) {
            printf("\nRecipe: %s\n", dish[i]);
            printf("Ingredients: %s\n", ingredient[i]);
            printf("Main Ingredient: %s\n", mainIngredient[i]);
            printf("Cooking Time: %d minutes\n", cookingTime[i]);
            found = 1;
        }
    }

    if (!found)
        printf("\nNo matching recipe found.\n");
}

void searchIngredient() {
    char search[LEN];
    int found = 0;

    printf("\nEnter ingredient to search: ");
    fgets(search, LEN, stdin);
    removeNewline(search);

    for (int i = 0; i < n; i++) {
        if (containsIgnoreCase(ingredient[i], search) ||
            containsIgnoreCase(mainIngredient[i], search)) {
            printf("\n%s - %s\n", dish[i], ingredient[i]);
            found = 1;
        }
    }

    if (!found)
        printf("\nNo recipe found using that ingredient.\n");
}

void sortByDish() {
    char temp[LEN];
    int tempTime;

    for (int i = 0; i < n - 1; i++) {
        for (int j = i + 1; j < n; j++) {
            if (strcmp(dish[i], dish[j]) > 0) {
                strcpy(temp, dish[i]);
                strcpy(dish[i], dish[j]);
                strcpy(dish[j], temp);

                strcpy(temp, ingredient[i]);
                strcpy(ingredient[i], ingredient[j]);
                strcpy(ingredient[j], temp);

                strcpy(temp, mainIngredient[i]);
                strcpy(mainIngredient[i], mainIngredient[j]);
                strcpy(mainIngredient[j], temp);

                tempTime = cookingTime[i];
                cookingTime[i] = cookingTime[j];
                cookingTime[j] = tempTime;
            }
        }
    }

    printf("\nRecipes sorted alphabetically!\n");
}

void sortByTime() {
    char temp[LEN];
    int tempTime;

    for (int i = 0; i < n - 1; i++) {
        for (int j = i + 1; j < n; j++) {
            if (cookingTime[i] > cookingTime[j]) {
                tempTime = cookingTime[i];
                cookingTime[i] = cookingTime[j];
                cookingTime[j] = tempTime;

                strcpy(temp, dish[i]);
                strcpy(dish[i], dish[j]);
                strcpy(dish[j], temp);

                strcpy(temp, ingredient[i]);
                strcpy(ingredient[i], ingredient[j]);
                strcpy(ingredient[j], temp);

                strcpy(temp, mainIngredient[i]);
                strcpy(mainIngredient[i], mainIngredient[j]);
                strcpy(mainIngredient[j], temp);
            }
        }
    }

    printf("\nRecipes sorted by cooking time!\n");
}

int main() {

    strcpy(dish[0], "Chicken Adobo");
    strcpy(ingredient[0], "Soy Sauce, Vinegar, Garlic");
    strcpy(mainIngredient[0], "Chicken");
    cookingTime[0] = 45;

    strcpy(dish[1], "Fried Rice");
    strcpy(ingredient[1], "Rice, Egg, Garlic");
    strcpy(mainIngredient[1], "Rice");
    cookingTime[1] = 15;

    strcpy(dish[2], "Pancakes");
    strcpy(ingredient[2], "Flour, Milk, Egg");
    strcpy(mainIngredient[2], "Flour");
    cookingTime[2] = 20;

    strcpy(dish[3], "Spaghetti");
    strcpy(ingredient[3], "Pasta, Tomato Sauce, Beef");
    strcpy(mainIngredient[3], "Pasta");
    cookingTime[3] = 30;

    strcpy(dish[4], "Vegetable Soup");
    strcpy(ingredient[4], "Carrot, Potato, Cabbage");
    strcpy(mainIngredient[4], "Vegetables");
    cookingTime[4] = 25;

    int choice;

    do {
        printf("\n========== RECIPE BOX SYSTEM ==========\n");
        printf("1. Add Recipe\n");
        printf("2. Display All Recipes\n");
        printf("3. Update Recipe\n");
        printf("4. Delete Recipe\n");
        printf("5. Search Recipe by Dish\n");
        printf("6. Search Recipe by Ingredient\n");
        printf("7. Sort by Dish Name (A-Z)\n");
        printf("8. Sort by Cooking Time\n");
        printf("9. Exit\n");
        printf("=======================================\n");
        printf("Enter your choice: ");

        if (scanf("%d", &choice) != 1) {
            printf("\nInvalid choice. Please enter a number.\n");
            while (getchar() != '\n');
            choice = 0;
            continue;
        }
        while (getchar() != '\n');

        switch (choice) {
            case 1: addRecipe(); break;
            case 2: displayRecipes(); break;
            case 3: updateRecipe(); break;
            case 4: deleteRecipe(); break;
            case 5: searchRecipe(); break;
            case 6: searchIngredient(); break;
            case 7: sortByDish(); break;
            case 8: sortByTime(); break;
            case 9: printf("\nThank you for using Recipe Box!\n"); break;
            default: printf("\nInvalid choice. Try again.\n");
        }

    } while (choice != 9);

    return 0;
}
