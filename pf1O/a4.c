#include <stdio.h>
#include <string.h>

int main() {
    FILE *fp;
    int room;
    char status;
    char guest[21];
    int nights;
    float rate = 8000.00;

    fp = fopen("hotel.txt", "w");
    if (fp == NULL) {
        printf("Error opening file!\n");
        return 1;
    }

    for (int i = 101; i <= 110; i++) {
        fprintf(fp, "%3d %c %-20s %2d %8.2f\n", i, 'F', "-", 0, rate);
    }
    fclose(fp);

    fp = fopen("hotel.txt", "rb+");
    if (fp == NULL) {
        printf("Error opening file!\n");
        return 1;
    }

    for (int t = 0; t < 2; t++) {
        printf("Check-in room: ");
        scanf("%d", &room);
        printf("Name: ");
        scanf("%s", guest);
        printf("Nights: ");
        scanf("%d", &nights);

        char newGuest[21];
        strcpy(newGuest, guest);
        int newNights = nights;

        fseek(fp, (room - 101) * 39, SEEK_SET);
        fscanf(fp, "%d %c %s %d %f", &room, &status, guest, &nights, &rate);

        if (status == 'F') {
            fseek(fp, (room - 101) * 39, SEEK_SET);
            fprintf(fp, "%3d %c %-20s %2d %8.2f\n", room, 'B', newGuest, newNights, rate);
            printf("Room %d booked\n", room);
        } else {
            printf("Room already booked\n");
        }
    }

    rewind(fp);

    char guests[10][21];
    int rooms[10];

    for (int i = 0; i < 10; i++) {
        fscanf(fp, "%d %c %s %d %f", &rooms[i], &status, guests[i], &nights, &rate);
    }

    char searchName[21];
    printf("Search name: ");
    scanf("%s", searchName);

    for (int i = 0; i < 10; i++) {
        if (strcmp(guests[i], searchName) == 0) {
            printf("%s is in room %d\n", searchName, rooms[i]);
            break;
        }
    }

    printf("Check-out room: ");
    scanf("%d", &room);

    fseek(fp, (room - 101) * 39, SEEK_SET);
    fscanf(fp, "%d %c %s %d %f", &room, &status, guest, &nights, &rate);

    float bill = nights * rate;
    printf("Bill: %d x %.2f = %.2f\n", nights, rate, bill);

    fseek(fp, (room - 101) * 39, SEEK_SET);
    fprintf(fp, "%3d %c %-20s %2d %8.2f\n", room, 'F', "-", 0, rate);

    fclose(fp);
    return 0;
}