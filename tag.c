#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include "tag.h"

// ===== Tag List =====
char *tag_list[6] = {"TIT2", "TPE1", "TALB", "TYER", "TCON", "TCOM"};
char *desc[6]     = {"Title", "Artist", "Album", "Year", "Genre", "Composer"};

// ===== Synchsafe Size Conversion =====
unsigned int getSize(unsigned char *bytes) {
    return (bytes[0] << 21) | (bytes[1] << 14) | (bytes[2] << 7) | bytes[3];
}

unsigned int big_to_little(unsigned char *bytes) {
    return getSize(bytes);
}

void setSize(unsigned int size, unsigned char *bytes)
{
    bytes[0] = (size >> 21) & 0x7F;
    bytes[1] = (size >> 14) & 0x7F;
    bytes[2] = (size >> 7)  & 0x7F;
    bytes[3] = size & 0x7F;
}

// ===== View Tags =====
void view_tags(char *file_name)
{
    FILE *fp = fopen(file_name, "rb");
    if (!fp) {
        printf("Error: Cannot open file.\n");
        return;
    }

    printf("\n================ MP3 TAG DETAILS ================\n\n");

    fseek(fp, 10, SEEK_SET);

    while (1)
    {
        char tag[5] = {0};
        unsigned char sizeBytes[4];
        unsigned char flags[2];

        if (fread(tag, 1, 4, fp) != 4) break;
        if (tag[0] == 0) break; 

        fread(sizeBytes, 1, 4, fp);
        fread(flags, 1, 2, fp);

        unsigned int size = big_to_little(sizeBytes);
        if (size == 0) {
            fseek(fp, 2, SEEK_CUR);
            continue;
        }

        char *data = malloc(size + 1);
        fread(data, 1, size, fp);
        data[size] = '\0';

        for (int j = 0; j < 6; j++) {
            if (strcmp(tag, tag_list[j]) == 0) {
                printf("%s : %s\n", desc[j], data + 1);
            }
        }

        free(data);
    }

    printf("\n==================================================\n");
    fclose(fp);
}

// ===== Edit Tag =====
void edit_Tag(const char *file_name)
{
    char newfile[100];
    char newData[200];
    char tagToEdit[5];
    int choice;

    printf("\n----------- MP3 TAG EDITOR -----------\n");
    printf("1.Title\n2.Artist\n3.Album\n4.Year\n5.Genre\n");
    printf("Enter choice: ");
    scanf("%d", &choice);

    switch(choice)
    {
        case 1: strcpy(tagToEdit, "TIT2"); break;
        case 2: strcpy(tagToEdit, "TPE1"); break;
        case 3: strcpy(tagToEdit, "TALB"); break;
        case 4: strcpy(tagToEdit, "TYER"); break;
        case 5: strcpy(tagToEdit, "TCON"); break;
        default:
            printf("Invalid choice!\n");
            return;
    }

    printf("Enter new MP3 output filename: ");
    scanf("%s", newfile);

    while (strcmp(newfile + strlen(newfile) - 4, ".mp3") != 0) {
        printf("Must end with .mp3, enter again: ");
        scanf("%s", newfile);
    }

    printf("Enter new value: ");
    scanf(" %[^\n]", newData);

    FILE *in = fopen(file_name, "rb");
    if (!in) {
        printf("Error: Cannot open input file.\n");
        return;
    }

    FILE *out = fopen(newfile, "wb");
    if (!out) {
        printf("Error: Cannot create output file.\n");
        fclose(in);
        return;
    }

    unsigned char header[10];
    fread(header,1,10,in);
    fwrite(header,1,10,out);

    while (1)
    {
        unsigned char frameHeader[10];
        if (fread(frameHeader,1,10,in) != 10) break;
        if (frameHeader[0] == 0) break;

        char tagName[5];
        memcpy(tagName, frameHeader, 4);
        tagName[4] = '\0';

        unsigned int frameSize = getSize(frameHeader+4);
        unsigned char flags[2];
        memcpy(flags, frameHeader+8, 2);

        unsigned char *data = malloc(frameSize);
        fread(data, 1, frameSize, in);

        if (strcmp(tagName, tagToEdit) == 0)
        {
            printf("Editing: %s\n", tagName);

            fwrite(tagName, 1, 4, out);

            unsigned char sizeBytes[4];
            unsigned int newSize = strlen(newData) + 1;
            setSize(newSize, sizeBytes);
            fwrite(sizeBytes, 1, 4, out);

            fwrite(flags, 1, 2, out);

            fputc(0, out);
            fwrite(newData, 1, strlen(newData), out);
        }
        else
        {
            fwrite(frameHeader, 1, 10, out);
            fwrite(data, 1, frameSize, out);
        }
        free(data);
    }

    unsigned char buffer[1024];
    size_t bytes;
    while ((bytes = fread(buffer,1,1024,in)) > 0)
        fwrite(buffer,1,bytes,out);

    fclose(in);
    fclose(out);

    remove(file_name);
    rename(newfile, file_name);

    printf("\n✅ Tag updated successfully!\n");
}
