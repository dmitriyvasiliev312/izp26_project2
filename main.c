#include <stdio.h>
#include <string.h>

/* Represents a bitmap image up to 100x100 pixels. */
typedef struct
{
    int line_count;
    int column_count;
    int elements[100][100];
} Image;

/* Print all the information contained in Image structure. */
void print_image(Image *image){
    printf("lines: %d columns: %d", image->line_count, image->column_count);
    printf("\n");
    for (int line_index = 0; line_index < image->line_count; line_index++) {
        for (int col_index = 0; col_index < image->column_count; col_index++) {
            printf("%d ", image->elements[line_index][col_index]);
        }
        printf("\n");
    }
}

/* Read bitmap from file to Image structure */
void read_image(Image *image, char filename[])
{
    FILE *file_pointer = fopen(filename, "r");
    if (file_pointer == NULL) {
        return;
    }

    fscanf(file_pointer, "%d", &image->line_count);
    fscanf(file_pointer, "%d", &image->column_count);

    for (int line_index = 0; line_index < image->line_count; line_index++) {
        for (int col_index = 0; col_index < image->column_count; col_index++) {
            fscanf(file_pointer, "%d", &image->elements[line_index][col_index]);
        }
    }
}

int main(void)
{
    Image image;
    read_image(&image, "obrazek.txt");
    print_image(&image);
}
