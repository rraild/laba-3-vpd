#include <stdio.h>
#include <stdlib.h>

enum { RANDOM_DIGITS = 100000 };

static void print_control(const char *name)
{
    for (size_t i = 0; name[i] != '\0'; ++i) {
        printf("%u", (unsigned int)(unsigned char)name[i]);
    }
}

static void print_digits(size_t count)
{
    for (size_t i = 0; i < count; ++i) {
        putchar('0' + rand() % 10);
    }
}

int main(void)
{
    const char name[] = "Vladimir Dmitriev Viktorovich";
    srand(304);
    print_control(name);
    print_digits(RANDOM_DIGITS / 2);
    print_control(name);
    print_digits(RANDOM_DIGITS / 2);
    print_control(name);
    return fflush(stdout) == EOF || ferror(stdout) ? EXIT_FAILURE : EXIT_SUCCESS;
}
