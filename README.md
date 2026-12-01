# ВПД · Лабораторная работа № 3

Строки, кодировки, Base64, регулярные выражения, валидация и URI.

Дмитриев Владимир Викторович, М3О-104БВ-26, № 8. В примерах проверки группы используется учебное значение М3О-304БВ-26 из методички.

## Рабочая папка и окружение

```bash
cd /home/raild/projects/vuz/vpd/laba-3
```

Текстовые файлы в UTF-8. Фактические версии инструментов и результаты консольных запусков находятся в [results/environment.txt](results/environment.txt) и [results/strings.txt](results/strings.txt).

## Часть I. Строки

```bash
mkdir -p build
for name in ascii utf8 types identifiers; do
    gcc -std=c17 -Wall -Wextra -Wpedantic -finput-charset=UTF-8 -fexec-charset=UTF-8 "strings/$name.c" -o "build/$name" || break
    "./build/$name" || break
done
python3 strings/encoding.py
python3 strings/base64_demo.py
```

Откройте [strings/entities.html](strings/entities.html) для сравнения буквы ё в трёх представлениях.

## Часть II. Регулярные выражения

```bash
gcc -std=c17 -Wall -Wextra -Wpedantic regex/generator.c -o build/generator
./build/generator > regex/VPD_Lab3.txt
python3 regex/regex.py
```

Генератор печатает 100 000 псевдослучайных цифр и три вставки десятичных ASCII-кодов имени. Фиксированный seed позволяет воспроизвести запуск на той же реализации C. Скрипт суммирует результаты 65 отдельных поисков и последовательно удаляет шаблоны от 2⁶⁴ к 2⁰. Таблица и размеры сохранены в [results/regex.txt](results/regex.txt).

## Части III–V. Форма, URI и имена

Откройте [web/index.html](web/index.html) в браузере. Кнопка «Проверить» запускает локальную проверку. Под формой показаны компоненты URI по двум методам и преобразование percent-encoding.

[HTML-шпаргалка](cheatsheet.html) содержит разбор кода всех частей, ответы на вопросы методички, обработанные результаты и исправленные имена.
