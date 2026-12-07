from cs50 import get_float

while True:
    dollars = get_float("Change owed: ")
    if dollars >= 0:
        break

cents = round(dollars * 100)

coins = 0
for coin in (25, 10, 5, 1):
    coins += cents // coin
    cents %= coin

print(coins)
