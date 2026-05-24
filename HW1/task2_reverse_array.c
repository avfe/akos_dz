#include <stdio.h>
#include <stdlib.h>

int main(void)
{
    int n;

    if (scanf("%d", &n) != 1 || n < 0) {
        return 1;
    }

    int *array = malloc((size_t)n * sizeof(*array));
    if (array == NULL && n > 0) {
        return 1;
    }

    for (int i = 0; i < n; ++i) {
        if (scanf("%d", &array[i]) != 1) {
            free(array);
            return 1;
        }
    }

    for (int left = 0, right = n - 1; left < right; ++left, --right) {
        int temp = array[left];
        array[left] = array[right];
        array[right] = temp;
    }

    for (int i = 0; i < n; ++i) {
        if (i > 0) {
            printf(" ");
        }
        printf("%d", array[i]);
    }
    printf("\n");

    free(array);
    return 0;
}
