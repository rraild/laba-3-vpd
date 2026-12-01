import base64

text = "大学"
utf8 = text.encode("utf-8")
encoded = base64.b64encode(utf8).decode("ascii")
decoded_bytes = base64.b64decode(encoded, validate=True)
decoded_text = decoded_bytes.decode("utf-8")
assert decoded_bytes == utf8 and decoded_text == text

print("Text:", text)
print(f"UTF-8 ({len(utf8)} bytes): {utf8.hex(' ')}")
print(f"Base64 ({len(encoded)} ASCII chars): {encoded}")
print("Decoded bytes:", decoded_bytes.hex(" "))
print("Decoded text:", decoded_text)

for data in (b"A", b"AB", b"ABC"):
    print(data, "->", base64.b64encode(data).decode("ascii"))

raw = bytes([251, 255, 239, 1, 2])
print("Standard:", base64.b64encode(raw).decode("ascii"))
print("URL-safe:", base64.urlsafe_b64encode(raw).decode("ascii"))
