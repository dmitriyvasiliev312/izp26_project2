#include <stdio.h>
#include <string.h>

/* Represents a bitmap image up to 100x100 pixels. */
typedef struct
{
    int line_count;
    int column_count;
    int elements[100][100];
} Image;

/* Reads one line from file to char line[]. Removes all whitespaces.*/
void read_line_without_whitespaces(FILE *file_pointer, char line[])
{
    int character;
    int character_count = 0;
    while ((character = fgetc(file_pointer)) != '\n' && character != EOF) {
        if (character == ' ') {
            continue;
        }
        line[character_count] = character;
        character_count++;
    }
    line[character_count] = '\0';
}

/* Read bitmap from file to Image structure */
void read_image(Image *image, char filename[])
{
    FILE *file_pointer = fopen(filename, "r");
    if (file_pointer == NULL) {
        return;
    }

    char file_info[3];
    read_line_without_whitespaces(file_pointer, file_info); //read line and column count of the image
    image->column_count = file_info[0];
    image->line_count = file_info[0];

    
}

int main(void)
{
    // FILE *f = fopen("obrazek.txt", "r");
    // char a[10];
    // read_line_without_whitespaces(f, a);
    // printf("string: %s", a);
    // return 0;
}
