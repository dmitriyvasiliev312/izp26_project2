#include <stdio.h>
#include <string.h>
#include <stdlib.h>

/* Represents a bitmap image up to 100x100 pixels. */
typedef struct
{
    int line_count;
    int column_count;
    int elements[100][100];
} Image;

typedef struct{
    int line;
    int column;
} Coords;

typedef struct{
    Coords start;
    Coords end;
} Line;

/* Return number of pixels covered by line. */
int get_line_length(Line line){
    if(line.start.line == line.end.line){
        return abs(line.start.column - line.end.column) + 1;
    } else {
        return abs(line.start.line - line.end.line) + 1;
    }
}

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

// Line find_longest_horizontal_line(Image image){
//     Line max_line;
//     Line current_line;
//     current_line.start.line = -1;
//     for (int line_index = 0; line_index < image.line_count; line_index++) {
//         for (int col_index = 0; col_index < image.column_count; col_index++) {

//             if(image.elements[line_index][col_index] == 1){ // empty(white) pixel
//                 current_line.start.line = -1; // current line has ended
//                 continue; // continue to next pixel
//             }

//             if (current_line.start.line != -1) { // start new current line
//                 current_line.start.line = line_index;
//                 current_line.start.column = col_index;

//             }

//             if(current_line.start.line != -1){ // current line continues
//                 current_line.end.line = line_index;
//                 current_line.end.column = col_index; // extend current line
//             }
//         }
//         current_line.start.line = -1; // line of image has ended
//         //cmp
//     }
// }

Line find_longest_horizontal_line(Image image){
    Line max_line;
    max_line.start.line = -1;

    for(int line_index = 0; line_index < image.line_count; line_index++){
        for(int col_index = 0; col_index < image.column_count; col_index++){
            if(c == 1){ // empty pixel
                continue;
            }

            int current_length = 0;
            for(int pixel_index = col_index; pixel_index < image.column_count; pixel_index++){
                if(image.elements[line_index][pixel_index] == 1){
                    break;
                }
                current_length++;
            }

            if (max_line.start.line == -1){
                
            }
        }
    }
}

int main(void)
{
    // Image image;
    // read_image(&image, "obrazek.txt");
    // print_image(&image);
    // Coords c1;
    // c1.column = 0;
    // c1.line = 0;
    // Coords c2;
    // c2.column = 2;
    // c2.line = 0;
    // Line l;
    // l.end = c2;
    // l.start = c1;
    // printf("Length: %d", get_line_length(l));
}
