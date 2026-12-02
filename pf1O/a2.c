#include <stdio.h>

int main() {
    FILE *fp;
    int rolls[5] = {1, 2, 3, 4, 5};
    char names[5][16] = {"Ayesha", "Bilal", "Hamza", "Sana", "Zainab"};
    int lectures[5] = {18, 14, 20, 12, 16};

    fp = fopen("attendance.txt", "w");
    if (fp == NULL) {
        printf("Error opening file!\n");
        return 1;
    }

    for (int i = 0; i < 5; i++) {
        fprintf(fp, "%-3d %-15s %3d\n", rolls[i], names[i], lectures[i]);
    }
    fclose(fp);

    fp = fopen("attendance.txt", "rb+");
    if (fp == NULL) {
        printf("Error opening file!\n");
        return 1;
    }

    int r;
    char name[20];
    int attended;

    printf("Roll number: ");
    scanf("%d", &r);

    fseek(fp, (r - 1) * 24, SEEK_SET);
    fscanf(fp, "%d %s %d", &r, name, &attended);

    float percent = (attended / 20.0) * 100;
    printf("%s: %d / 20 (%.1f%%)", name, attended, percent);
    if (percent < 75.0) {
        printf(" Short attendance");
    }
    printf("\n");

    int leave;
    printf("Roll number for leave: ");
    scanf("%d", &r);
    printf("Lectures: ");
    scanf("%d", &leave);

    fseek(fp, (r - 1) * 24, SEEK_SET);
    fscanf(fp, "%d %s %d", &r, name, &attended);

    attended = attended + leave;
    percent = (attended / 20.0) * 100;

    fseek(fp, (r - 1) * 24, SEEK_SET);
    fprintf(fp, "%-3d %-15s %3d\n", r, name, attended);
    printf("%s: now %d / 20 (%.1f%%)\n", name, attended, percent);

    fseek(fp, -24, SEEK_END);
    fscanf(fp, "%d %s %d", &r, name, &attended);
    printf("Last record: %d %s %d\n", r, name, attended);

    fclose(fp);
    return 0;
}