def compare_encodings():
    for text in ("Hello", "Привет", "ёж", "大学", "😳"):
        print(text)
        for codec in ("utf-8", "utf-32-le", "utf-32-be"):
            data = text.encode(codec)
            print(f"  {codec:9} | {len(data):2} bytes | {data.hex(' ')}")

    print("\n大学, BOM:")
    for codec in ("utf-32", "utf-32-le", "utf-32-be"):
        print(f"  {codec:9} | {'大学'.encode(codec).hex(' ')}")


def compare_byte():
    data = bytes([0xB8])
    print("\n0xB8 in cp1251:", data.decode("cp1251"))
    try:
        print(data.decode("utf-8"))
    except UnicodeDecodeError as error:
        print("UTF-8 error:", error)

    for codec in ("cp1251", "utf-8", "utf-32-le"):
        print(f"ё in {codec}: {'ё'.encode(codec).hex(' ')}")


def compare_identifiers():
    cyrillic = "М3О-304БВ-26"
    latin = "M3O-304БВ-26"
    print()
    for group in (cyrillic, latin):
        print(group, " ".join(f"U+{ord(ch):04X}" for ch in group[:3]))
    print("Equal:", cyrillic == latin)

    студент = 304
    学生 = 7
    print(f"Python: студент = {студент}, 学生 = {学生}")


if __name__ == "__main__":
    compare_encodings()
    compare_byte()
    compare_identifiers()
