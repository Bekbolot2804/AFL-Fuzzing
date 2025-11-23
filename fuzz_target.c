#include <stdio.h>
#include <stdlib.h>
#include <string.h>

int main(int argc, char *argv[]) {
    FILE *input = stdin;
    if (argc > 1) {
        input = fopen(argv[1], "rb");
        if (!input) {
            fprintf(stderr, "Cannot open file: %s\n", argv[1]);
            return 1;
        }
    }

    char buffer[128];
    size_t len = fread(buffer, 1, sizeof(buffer), input);
    if (len < 1) return 0;

    if (len >= 4 && buffer[0] == 'F' && buffer[1] == 'U' 
               && buffer[2] == 'Z' && buffer[3] == 'Z') {
        fprintf(stderr, "Ошибка: обнаружена опасная комбинация!\n");
        abort();
    }

    printf("Обработка завершена, входные данные безопасны.\n");
    return 0;
}
