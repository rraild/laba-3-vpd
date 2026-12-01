#include <stdio.h>
#include <string.h>

static void dump_bytes(const char *text, size_t array_size)
{
    size_t length = strlen(text);
    printf("%s | strlen %zu | sizeof %zu |", text, length, array_size);
    for (size_t i = 0; i < length; ++i) {
        printf(" %02X", (unsigned int)(unsigned char)text[i]);
    }
    putchar('\n');
}

int main(void)
{
    char hello[] = "Hello";
    char privet[] = "Привет";
    char hedgehog[] = "ёж";
    char university[] = "大学";
    char emoji[] = "😳";
    dump_bytes(hello, sizeof hello);
    dump_bytes(privet, sizeof privet);
    dump_bytes(hedgehog, sizeof hedgehog);
    dump_bytes(university, sizeof university);
    dump_bytes(emoji, sizeof emoji);
}
