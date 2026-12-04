#include <stdbool.h>
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#define TEST "test"
#define HORIZONTAL_LINE "hline"
#define VERTICAL_LINE "vline"
#define SQUARE "square"

/* Represents a bitmap image up to 600x600 pixels. */
typedef struct
{
    int line_count;
    int column_count;
    int elements[600][600];
} Image;

typedef struct
{
    int line;
    int column;
} Coords;

typedef struct
{
    Coords start;
    Coords end;
} Shape;

/* Return number of pixels covered by line. */
int get_line_length(Shape line)
{
    if (line.start.line == line.end.line) {
        return abs(line.start.column - line.end.column) + 1;
    } else {
        return abs(line.start.line - line.end.line) + 1;
    }
}

/* Print all the information contained in Image structure. */
void print_image(Image *image)
{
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
int read_image(Image *image, char filename[])
{
    FILE *file_pointer = fopen(filename, "r");
    if (file_pointer == NULL) {
        return 1;
    }

    if (fscanf(file_pointer, "%d", &image->line_count) == EOF ||
        fscanf(file_pointer, "%d", &image->column_count) == EOF) {
        return 1;
    }

    if (image->line_count < 0 || image->column_count < 0) {
        return 1;
    }

    for (int line_index = 0; line_index < image->line_count; line_index++) {
        for (int col_index = 0; col_index < image->column_count; col_index++) {
            fscanf(file_pointer, "%d", &image->elements[line_index][col_index]);
            if ((image->elements[line_index][col_index] != 0) && (image->elements[line_index][col_index] != 1)) {
                return 1;
            }
        }
    }
    return 0;
}

bool is_square(Shape shape, Image image)
{
    int height = shape.end.line - shape.start.line + 1;
    int width = shape.end.column - shape.start.column + 1;

    if (height != width || height <= 0 || width <= 0) { // Invalid shape
        return false;
    }

    if (shape.start.line < 0 || shape.start.column < 0 || shape.end.line >= image.line_count ||
        shape.end.column >= image.column_count) {
        return false;
    }

    for (int i = 0; i < width; i++) { // Check top and bottom sides
        if (image.elements[shape.start.line][shape.start.column + i] != 1 ||
            image.elements[shape.end.line][shape.start.column + i] != 1) {
            return false;
        }
    }

    for (int i = 0; i < height; i++) { // Check left and right sides
        if (image.elements[shape.start.line + i][shape.start.column] != 1 ||
            image.elements[shape.start.line + i][shape.end.column] != 1) {
            return false;
        }
    }
    return true;
}

Shape find_biggest_square(Image image)
{
    Shape max_square;
    max_square.start.line = -1;

    for (int line_index = 0; line_index < image.line_count; line_index++) {
        for (int col_index = 0; col_index < image.column_count; col_index++) {
            if (image.elements[line_index][col_index] == 1) {
                for (int square_size = 1; (line_index + square_size - 1 < image.line_count) &&
                                          (col_index + square_size - 1 < image.column_count);
                     square_size++) {

                    // bottom_right is 1 and square is bigger than max_square or has smaller line index
                    if ((image.elements[line_index + square_size - 1][col_index + square_size - 1] == 1) &&
                        (square_size > get_line_length(max_square) ||
                         (square_size == get_line_length(max_square) &&
                          (line_index < max_square.start.line ||
                           (line_index == max_square.start.line && col_index < max_square.start.column))))) {

                        Shape square;
                        square.start.line = line_index;
                        square.end.line = line_index + square_size - 1;
                        square.start.column = col_index;
                        square.end.column = col_index + square_size - 1;

                        if (is_square(square, image)) {
                            max_square = square;
                        }
                    }
                }
            }
        }
    }

    return max_square;
}

/* Return longest horizontal line of zeros.*/
Shape find_longest_horizontal_line(Image image)
{
    Shape max_line;
    max_line.start.line = -1;

    for (int line_index = 0; line_index < image.line_count; line_index++) {
        for (int col_index = 0; col_index < image.column_count; col_index++) {
            if (image.elements[line_index][col_index] == 0) { // empty pixel
                continue;
            }

            if (max_line.start.line == -1) {
                max_line.start.line = line_index;
                max_line.start.column = col_index;
                max_line.end.line = line_index;
                max_line.end.column = col_index;
            }

            int current_length = 0;
            for (; col_index + current_length < image.column_count; current_length++) {
                if (image.elements[line_index][col_index + current_length] == 0) {
                    break;
                }
            }
            if (get_line_length(max_line) < current_length) {
                max_line.start.line = line_index;
                max_line.start.column = col_index;
                max_line.end.line = line_index;
                max_line.end.column = col_index + current_length - 1;
                col_index += current_length - 1; // skips already checked pixels
            }
        }
    }
    return max_line;
}

/* Return longest vertical line of zeros.*/
Shape find_longest_vertical_line(Image image)
{
    Shape max_line;
    max_line.start.line = -1;

    for (int line_index = 0; line_index < image.line_count; line_index++) {
        for (int col_index = 0; col_index < image.column_count; col_index++) {
            if (image.elements[line_index][col_index] == 0) { // empty pixel
                continue;
            }

            if (max_line.start.line == -1) {
                max_line.start.line = line_index;
                max_line.start.column = col_index;
                max_line.end.line = line_index;
                max_line.end.column = col_index;
            }

            int current_length = 0;
            for (; line_index + current_length < image.line_count; current_length++) {
                if (image.elements[line_index + current_length][col_index] == 0) {
                    break;
                }
            }

            if (get_line_length(max_line) < current_length) {
                max_line.start.line = line_index;
                max_line.start.column = col_index;
                max_line.end.line = line_index + current_length - 1;
                max_line.end.column = col_index;
                line_index += current_length - 1; // skips already checked pixels
            }
        }
    }
    return max_line;
}

int main(int argc, char *argv[])
{
    // Image image;
    // read_image(&image, "obrazek.txt");
    // print_image(&image);
    // Shape l = find_longest_horizontal_line(image);
    // printf("S%d%d E%d%d", l.start.line, l.start.column, l.end.line, l.end.column);
    if (argc < 2) {
        return 0;
    }

    if (strcmp(argv[1], TEST) == 0) {
        Image image;
        if (read_image(&image, argv[2]) == 0) {
            fprintf(stdout, "Valid\n");
            return 0;
        } else {
            fprintf(stderr, "Invalid\n");
            return 1;
        }
    }

    Image image;
    if (read_image(&image, argv[2]) != 0) {
        fprintf(stderr, "Invalid\n");
        return 1;
    }

    if (strcmp(argv[1], HORIZONTAL_LINE) == 0 || strcmp(argv[1], VERTICAL_LINE) == 0) {
        Shape longest_line;
        if (strcmp(argv[1], HORIZONTAL_LINE) == 0) {
            longest_line = find_longest_horizontal_line(image);
        }
        if (strcmp(argv[1], VERTICAL_LINE) == 0) {
            longest_line = find_longest_vertical_line(image);
        }

        if (longest_line.start.line == -1) {
            printf("Not found\n");
            return 0;
        }
        printf("%d %d %d %d\n", longest_line.start.line, longest_line.start.column, longest_line.end.line,
               longest_line.end.column);
        return 0;
    }
    if (strcmp(argv[1], SQUARE) == 0) {
        Shape biggest_sqare;
        biggest_sqare = find_biggest_square(image);

        if (biggest_sqare.start.line == -1) {
            printf("Not found\n");
            return 0;
        }

        printf("%d %d %d %d\n", biggest_sqare.start.line, biggest_sqare.start.column, biggest_sqare.end.line,
               biggest_sqare.end.column);
        return 0;
    }

    fprintf(stderr, "Invalid of absent command.\n");
    return 1;
}
