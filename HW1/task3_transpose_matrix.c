#include <stdio.h>
#include <stdlib.h>

int main(void)
{
    int n;
    int m;

    if (scanf("%d %d", &n, &m) != 2 || n < 0 || m < 0) {
        return 1;
    }

    size_t rows = (size_t)n;
    size_t cols = (size_t)m;
    size_t count = rows * cols;

    if (rows != 0 && cols != count / rows) {
        return 1;
    }

    int *matrix = malloc(count * sizeof(*matrix));
    int *transposed = malloc(count * sizeof(*transposed));
    if ((matrix == NULL || transposed == NULL) && count > 0) {
        free(matrix);
        free(transposed);
        return 1;
    }

    for (size_t i = 0; i < count; ++i) {
        if (scanf("%d", &matrix[i]) != 1) {
            free(matrix);
            free(transposed);
            return 1;
        }
    }

    for (size_t i = 0; i < rows; ++i) {
        for (size_t j = 0; j < cols; ++j) {
            transposed[j * rows + i] = matrix[i * cols + j];
        }
    }

    for (size_t i = 0; i < cols; ++i) {
        for (size_t j = 0; j < rows; ++j) {
            if (j > 0) {
                printf(" ");
            }
            printf("%d", transposed[i * rows + j]);
        }
        printf("\n");
    }

    free(matrix);
    free(transposed);
    return 0;
}
