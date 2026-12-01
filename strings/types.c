#include <limits.h>
#include <stdint.h>
#include <stdio.h>
#include <wchar.h>

static void integer_arrays(void)
{
    char a[] = {'H', 'e', 'l', 'l', 'o'};
    short b[] = {'H', 'e', 'l', 'l', 'o'};
    int c[] = {'H', 'e', 'l', 'l', 'o'};
    unsigned long long d[] = {'H', 'e', 'l', 'l', 'o'};

    for (size_t i = 0; i < sizeof a / sizeof a[0]; ++i)
        putchar((unsigned char)a[i]);
    printf(" | char[]: %zu bytes\n", sizeof a);
    for (size_t i = 0; i < sizeof b / sizeof b[0]; ++i)
        putchar((unsigned char)b[i]);
    printf(" | short[]: %zu bytes\n", sizeof b);
    for (size_t i = 0; i < sizeof c / sizeof c[0]; ++i)
        putchar((unsigned char)c[i]);
    printf(" | int[]: %zu bytes\n", sizeof c);
    for (size_t i = 0; i < sizeof d / sizeof d[0]; ++i)
        putchar((unsigned char)d[i]);
    printf(" | unsigned long long[]: %zu bytes\n", sizeof d);
}

static void widths(void)
{
    printf("CHAR_BIT: %d\n", CHAR_BIT);
    printf("sizeof(int/long/long long): %zu/%zu/%zu bytes\n",
           sizeof(int), sizeof(long), sizeof(long long));
#ifdef UINT8_MAX
    printf("uint8_t: %zu bytes, %zu bits\n", sizeof(uint8_t), sizeof(uint8_t) * CHAR_BIT);
#endif
#ifdef UINT16_MAX
    printf("uint16_t: %zu bytes, %zu bits\n", sizeof(uint16_t), sizeof(uint16_t) * CHAR_BIT);
#endif
#ifdef UINT32_MAX
    printf("uint32_t: %zu bytes, %zu bits\n", sizeof(uint32_t), sizeof(uint32_t) * CHAR_BIT);
#endif
#ifdef UINT64_MAX
    printf("uint64_t: %zu bytes, %zu bits\n", sizeof(uint64_t), sizeof(uint64_t) * CHAR_BIT);
#endif
    printf("uint_least32_t: %zu bytes\n", sizeof(uint_least32_t));
    printf("uint_fast32_t: %zu bytes\n", sizeof(uint_fast32_t));
}

static void wide_strings(void)
{
    wchar_t hello[] = L"Hello";
    wchar_t privet[] = L"Привет";
    printf("sizeof(wchar_t): %zu\n", sizeof(wchar_t));
    printf("Hello | sizeof %zu | wcslen %zu\n", sizeof hello, wcslen(hello));
    printf("Привет | sizeof %zu | wcslen %zu\n", sizeof privet, wcslen(privet));
}

int main(void)
{
    integer_arrays();
    widths();
    wide_strings();
}
