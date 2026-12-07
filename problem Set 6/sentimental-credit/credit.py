from cs50 import get_int

number = get_int("Number: ")
digits = str(number)
length = len(digits)

total = 0
for i, ch in enumerate(reversed(digits)):
    d = int(ch)
    if i % 2 == 1: # odd iterations
        d *= 2
        total += d // 10 + d % 10   # add the digits of the product
    else:
        total += d

start = int(digits[:2])

if total % 10 != 0:
    print("INVALID")
elif length == 15 and start in (34, 37):
    print("AMEX")
elif length == 16 and 51 <= start <= 55:
    print("MASTERCARD")
elif length in (13, 16) and digits[0] == "4":
    print("VISA")
else:
    print("INVALID")
