

#include <stdio.h>
#include <string.h>
#include <stdlib.h>
#include "tag.h"

int main() {
    char filename[50];
    int choice;

    do {
        // Ask MP3 file name
        while (1) {
            printf("Enter the file name: ");
            scanf("%s", filename);

            if (strstr(filename, ".mp3") == NULL) {
                printf("Error: File must have .mp3 extension.\n\n");
            } else {
                printf("Valid MP3 file: %s\n", filename);
                break;
            }
        }

        do {
            printf("\n============> MP3 details <===========\n");
            printf("1. View\n");
            printf("2. Edit\n");
            printf("3. Exit\n");
            printf("Enter your Choice: ");
            
            // Clear leftover newline
            while (getchar() != '\n');

            scanf("%d", &choice);

            switch(choice)
            {
                case 1:
                    view_tags(filename);
                    break;

                case 2:
                    edit_Tag(filename);
                    break;

                case 3:
                    printf("Exit.....\n");
                    break;

                default:
                    printf("Invalid choice\n");
            }

        } while (choice != 3);

    } while (choice != 3);

    return 0;
}
