from pathlib import Path
import re

directory = Path(__file__).resolve().parent
source = directory / "VPD_Lab3.txt"
target = directory / "VPD_Lab3_final.txt"
text = source.read_text(encoding="utf-8").strip()
powers = [str(2 ** n) for n in range(65)]
patterns = [re.escape(value) for value in powers]

total = 0
print("n\t2^n\tСовпадения")
for exponent, (value, pattern) in enumerate(zip(powers, patterns)):
    count = len(re.findall(pattern, text))
    total += count
    print(f"{exponent}\t{value}\t{count}")

result = text
for pattern in reversed(patterns):
    result = re.sub(pattern, "", result)
target.write_text(result, encoding="utf-8")

print(f"Исходный файл: {source.stat().st_size} байт")
print(f"Итоговый файл: {target.stat().st_size} байт")
print(f"Сумма совпадений по 65 независимым поискам: {total}")
