#include <stdio.h>

int main() {
    FILE *fp;
    char cat[15];
    float amt;

    fp = fopen("expenses.txt", "w");
    if (fp == NULL) {
        printf("Error opening file!\n");
        return 1;
    }
    fprintf(fp, "%-12s %9.2f\n", "Food", 1200.00);
    fprintf(fp, "%-12s %9.2f\n", "Transport", 500.00);
    fprintf(fp, "%-12s %9.2f\n", "Books", 850.00);
    fprintf(fp, "%-12s %9.2f\n", "Mobile", 300.00);
    fclose(fp);

    printf("Category: ");
    scanf("%s", cat);
    printf("Amount: ");
    scanf("%f", &amt);

    fp = fopen("expenses.txt", "ab");
    if (fp == NULL) {
        printf("Error opening file!\n");
        return 1;
    }
    fprintf(fp, "%-12s %9.2f\n", cat, amt);
    fclose(fp);

    fp = fopen("expenses.txt", "rb+");
    if (fp == NULL) {
        printf("Error opening file!\n");
        return 1;
    }

    char c1[15], c2[15];
    float a1, a2;

    fseek(fp, -2 * 23, SEEK_END);
    fscanf(fp, "%s %f", c1, &a1);
    fscanf(fp, "%s %f", c2, &a2);
    printf("Latest two: %s %.2f, %s %.2f\n", c1, a1, c2, a2);

    int entryNo;
    float newAmt;
    printf("Entry to fix: ");
    scanf("%d", &entryNo);
    printf("Correct amount: ");
    scanf("%f", &newAmt);

    fseek(fp, (entryNo - 1) * 23, SEEK_SET);
    fscanf(fp, "%s %f", cat, &amt);

    fseek(fp, (entryNo - 1) * 23, SEEK_SET);
    fprintf(fp, "%-12s %9.2f\n", cat, newAmt);

    rewind(fp);

    float total = 0.0;
    while (fscanf(fp, "%s %f", cat, &amt) == 2) {
        printf("%s %.2f\n", cat, amt);
        total = total + amt;
    }

    printf("Total: %.2f\n", total);

    fclose(fp);
    return 0;
}