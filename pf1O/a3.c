#include <stdio.h>
#include <string.h>

int main() {
    FILE *fp;
    char city[15];
    float temp;

    fp = fopen("temperature.txt", "w");
    if (fp == NULL) {
        printf("Error opening file!\n");
        return 1;
    }

    for (int i = 0; i < 5; i++) {
        printf("Enter city %d name and temperature: ", i + 1);
        scanf("%s %f", city, &temp);
        fprintf(fp, "%-10s %5.1f\n", city, temp);
    }
    fclose(fp);

    fp = fopen("temperature.txt", "rb+");
    if (fp == NULL) {
        printf("Error opening file!\n");
        return 1;
    }

    int cityNo;
    printf("City number: ");
    scanf("%d", &cityNo);

    fseek(fp, (cityNo - 1) * 17, SEEK_SET);
    fscanf(fp, "%s %f", city, &temp);
    printf("%s %.1f\n", city, temp);

    float newTemp;
    printf("City number to correct: ");
    scanf("%d", &cityNo);
    printf("New temperature: ");
    scanf("%f", &newTemp);

    fseek(fp, (cityNo - 1) * 17, SEEK_SET);
    fscanf(fp, "%s %f", city, &temp);

    fseek(fp, (cityNo - 1) * 17, SEEK_SET);
    fprintf(fp, "%-10s %5.1f\n", city, newTemp);
    printf("%s updated to %.1f\n", city, newTemp);

    rewind(fp);

    char hottestCity[15];
    float maxTemp = -999.0;

    while (fscanf(fp, "%s %f", city, &temp) == 2) {
        if (temp > maxTemp) {
            maxTemp = temp;
            strcpy(hottestCity, city);
        }
    }

    printf("Hottest city: %s (%.1f)\n", hottestCity, maxTemp);

    fclose(fp);
    return 0;
}