#include <stdio.h>
#include <string.h>

int login()
{
    FILE *fp = fopen("users.txt", "r");
    if (fp == NULL)
    {
        printf("Error: users.txt not found.\n");
        return 0;
    }

    char inputUser[20], inputPass[20];
    char fileUser[20], filePass[20];
    int success = 0;

    printf("Username: ");
    scanf("%s", inputUser);
    printf("Password: ");
    scanf("%s", inputPass);

    while (fscanf(fp, "%s %s", fileUser, filePass) != EOF)
    {
        if (strcmp(inputUser, fileUser) == 0 && strcmp(inputPass, filePass) == 0)
        {
            success = 1;
            break;
        }
    }

    fclose(fp);
    return success;
}

int main()
{
    if (!login())
    {
        printf("Login failed.\n");
        return 1;
    }

    float weight, height, bmi;
    printf("\nLogin successful!\n");
    printf("Enter weight kilogram: ");
    scanf("%f", &weight);
    printf("Enter height in meter: ");
    scanf("%f", &height);

    bmi = weight / (height * height);
    printf("Your BMI is: %.2f\n", bmi);

    if (bmi < 18.5)
        printf("Category: Underweight\n");
    else if (bmi < 25)
        printf("Category: Normal\n");
    else if (bmi < 30)
        printf("Category: Overweight\n");
    else
        printf("Category: Obese\n");

    FILE *fout = fopen("result.txt", "a");
    fprintf(fout, "Weight: %.1f, Height: %.2f, BMI: %.2f\n", weight, height, bmi);
    fclose(fout);

    return 0;
}
