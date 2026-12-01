#include <stdio.h>
#include <string.h>

int main(void)
{
    char text[] = "Hello";
    printf("Text: %s\nsizeof: %zu\nstrlen: %zu\n", text, sizeof text, strlen(text));
    for (size_t i = 0; i < sizeof text; ++i) {
        unsigned int byte = (unsigned char)text[i];
        if (byte == 0) {
            printf("[%zu] \\0 -> %u -> 0x%02X\n", i, byte, byte);
        } else {
            printf("[%zu] %c -> %u -> 0x%02X\n", i, (int)byte, byte, byte);
        }
    }
}
