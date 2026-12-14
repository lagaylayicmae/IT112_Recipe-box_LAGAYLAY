
#include <stdio.h>
#include <string.h>
#include <ctype.h>

#define MAX 50
#define LEN 100

struct Recipe {
    char dish[LEN];
    char ingredients[LEN];
    char mainIngredient[LEN];
    int cookingTime;
};

void removeNewline(char str[]);
void formatText(char str[]);
int containsIgnoreCase(char text[], char search[]);
void displayRecipes(struct Recipe list[], int n);
void addRecipe(struct Recipe list[], int *n);
void updateRecipe(struct Recipe *p);
void deleteRecipe(struct Recipe list[], int *n);
void searchRecipe(struct Recipe list[], int n);
void searchIngredient(struct Recipe list[], int n);
void sortByDish(struct Recipe list[], int n);
void sortByTime(struct Recipe list[], int n);

void removeNewline(char str[]) {
    str[strcspn(str, "\n")] = '\0';
}

void formatText(char str[]) {
    int newWord = 1;

    for (int i = 0; str[i] != '\0'; i++) {
        if (isspace((unsigned char)str[i]))
            newWord = 1;
        else {
            str[i] = newWord ?
                toupper((unsigned char)str[i]) :
                tolower((unsigned char)str[i]);
            newWord = 0;
        }
    }
}

int containsIgnoreCase(char text[], char search[]) {
    char a[LEN], b[LEN];

    strcpy(a, text);
    strcpy(b, search);

    for (int i = 0; a[i]; i++)
        a[i] = tolower((unsigned char)a[i]);

    for (int i = 0; b[i]; i++)
        b[i] = tolower((unsigned char)b[i]);

    return strstr(a, b) != NULL;
}

void displayRecipes(struct Recipe list[], int n) {
    if (n == 0) {
        printf("\nNo recipes available.\n");
        return;
    }

    printf("\n%-5s %-20s %-20s %-20s %-10s\n",
           "No.", "Dish", "Ingredients",
           "Main Ingredient", "Time");

    for (int i = 0; i < n; i++) {
        printf("%-5d %-20s %-20s %-20s %-10d\n",
               i + 1, list[i].dish,
               list[i].ingredients,
               list[i].mainIngredient,
               list[i].cookingTime);
    }
}

void addRecipe(struct Recipe list[], int *n) {
    if (*n >= MAX) {
        printf("\nRecipe box is full!\n");
        return;
    }

    struct Recipe *p = &list[*n];

    printf("\nEnter Dish Name: ");
    fgets(p->dish, LEN, stdin);
    removeNewline(p->dish);
    formatText(p->dish);

    printf("Enter Ingredients: ");
    fgets(p->ingredients, LEN, stdin);
    removeNewline(p->ingredients);
    formatText(p->ingredients);

    printf("Enter Main Ingredient: ");
    fgets(p->mainIngredient, LEN, stdin);
    removeNewline(p->mainIngredient);
    formatText(p->mainIngredient);

    do {
        printf("Enter Cooking Time: ");

        if (scanf("%d", &p->cookingTime) != 1) {
            printf("Invalid input.\n");
            while (getchar() != '\n');
            p->cookingTime = -1;
        } else if (p->cookingTime < 0) {
            printf("Cooking time cannot be negative.\n");
        }
    } while (p->cookingTime < 0);

    while (getchar() != '\n');

    (*n)++;

    printf("\nRecipe added successfully!\n");
}

void updateRecipe(struct Recipe *p) {
    int choice;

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
            fgets(p->dish, LEN, stdin);
            removeNewline(p->dish);
            formatText(p->dish);
            break;

        case 2:
            printf("Enter new ingredients: ");
            fgets(p->ingredients, LEN, stdin);
            removeNewline(p->ingredients);
            formatText(p->ingredients);
            break;

        case 3:
            printf("Enter new main ingredient: ");
            fgets(p->mainIngredient, LEN, stdin);
            removeNewline(p->mainIngredient);
            formatText(p->mainIngredient);
            break;

        case 4:
            printf("Enter new cooking time: ");
            if (scanf("%d", &p->cookingTime) != 1 ||
                p->cookingTime < 0) {
                printf("Invalid cooking time.\n");
                p->cookingTime = 0;
            }
            while (getchar() != '\n');
            break;

        default:
            printf("Invalid field choice.\n");
            return;
    }

    printf("\nRecipe updated successfully!\n");
}

void deleteRecipe(struct Recipe list[], int *n) {
    int pos;

    if (*n == 0) {
        printf("\nNo recipes to delete.\n");
        return;
    }

    displayRecipes(list, *n);

    printf("\nEnter recipe number to delete: ");
    if (scanf("%d", &pos) != 1) {
        printf("Invalid input.\n");
        while (getchar() != '\n');
        return;
    }
    while (getchar() != '\n');

    if (pos < 1 || pos > *n) {
        printf("Invalid recipe number.\n");
        return;
    }

    for (int i = pos - 1; i < *n - 1; i++)
        list[i] = list[i + 1];

    (*n)--;

    printf("\nRecipe deleted successfully!\n");
}

void searchRecipe(struct Recipe list[], int n) {
    char search[LEN];
    int found = 0;

    printf("\nEnter dish name: ");
    fgets(search, LEN, stdin);
    removeNewline(search);

    for (int i = 0; i < n; i++) {
        if (containsIgnoreCase(list[i].dish, search)) {
            printf("\nDish: %s\n", list[i].dish);
            printf("Ingredients: %s\n", list[i].ingredients);
            printf("Main Ingredient: %s\n", list[i].mainIngredient);
            printf("Cooking Time: %d minutes\n", list[i].cookingTime);
            found = 1;
        }
    }

    if (!found)
        printf("\nNo matching recipe found.\n");
}

// Special feature: Searches by ingredient
void searchIngredient(struct Recipe list[], int n) {
    char search[LEN];
    int found = 0;

    printf("\nEnter ingredient: ");
    fgets(search, LEN, stdin);
    removeNewline(search);

    for (int i = 0; i < n; i++) {
        if (containsIgnoreCase(list[i].ingredients, search) ||
            containsIgnoreCase(list[i].mainIngredient, search)) {
            printf("\n%s - %s\n",
                   list[i].dish, list[i].ingredients);
            found = 1;
        }
    }

    if (!found)
        printf("\nNo recipe found.\n");
}

void sortByDish(struct Recipe list[], int n) {
    struct Recipe temp;

    for (int i = 0; i < n - 1; i++) {
        for (int j = i + 1; j < n; j++) {
            if (strcmp(list[i].dish, list[j].dish) > 0) {
                temp = list[i];
                list[i] = list[j];
                list[j] = temp;
            }
        }
    }

    printf("\nSorted alphabetically!\n");
}

void sortByTime(struct Recipe list[], int n) {
    struct Recipe temp;

    for (int i = 0; i < n - 1; i++) {
        for (int j = i + 1; j < n; j++) {
            if (list[i].cookingTime > list[j].cookingTime) {
                temp = list[i];
                list[i] = list[j];
                list[j] = temp;
            }
        }
    }

    printf("\nSorted by cooking time!\n");
}

int main() {
    struct Recipe recipes[MAX] = {
        {"Chicken Adobo", "Soy Sauce, Vinegar, Garlic", "Chicken", 45},
        {"Fried Rice", "Rice, Egg, Garlic", "Rice", 15},
        {"Pancakes", "Flour, Milk, Egg", "Flour", 20},
        {"Spaghetti", "Pasta, Tomato Sauce, Beef", "Pasta", 30},
        {"Vegetable Soup", "Carrot, Potato, Cabbage", "Vegetables", 25}
    };

    int n = 5;
    int choice, pos;

    do {
        printf("\n========== RECIPE BOX SYSTEM ==========\n");
        printf("1. Add Recipe\n");
        printf("2. Display All Recipes\n");
        printf("3. Update Recipe\n");
        printf("4. Delete Recipe\n");
        printf("5. Search Recipe by Dish\n");
        printf("6. Search Recipe by Ingredient\n");
        printf("7. Sort by Dish Name\n");
        printf("8. Sort by Cooking Time\n");
        printf("9. Exit\n");
        printf("Enter your choice: ");

        if (scanf("%d", &choice) != 1) {
            printf("Invalid choice.\n");
            while (getchar() != '\n');
            choice = 0;
            continue;
        }
        while (getchar() != '\n');

        switch (choice) {
            case 1:
                addRecipe(recipes, &n);
                break;

            case 2:
                displayRecipes(recipes, n);
                break;

            case 3:
                if (n == 0) {
                    printf("No recipes to update.\n");
                    break;
                }

                displayRecipes(recipes, n);
                printf("Enter recipe number: ");

                if (scanf("%d", &pos) != 1) {
                    printf("Invalid input.\n");
                    while (getchar() != '\n');
                    break;
                }
                while (getchar() != '\n');

                if (pos < 1 || pos > n) {
                    printf("Invalid recipe number.\n");
                    break;
                }

                updateRecipe(&recipes[pos - 1]);
                break;

            case 4:
                deleteRecipe(recipes, &n);
                break;

            case 5:
                searchRecipe(recipes, n);
                break;

            case 6:
                searchIngredient(recipes, n);
                break;

            case 7:
                sortByDish(recipes, n);
                break;

            case 8:
                sortByTime(recipes, n);
                break;

            case 9:
                printf("\nThank you for using Recipe Box!\n");
                break;

            default:
                printf("\nInvalid choice. Try again.\n");
        }

    } while (choice != 9);

    return 0;
}
