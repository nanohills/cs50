-- Keep a log of any SQL queries you execute as you solve the mystery.

-- 1. Check  the crime scene report for the theft
SELECT description FROM crime_scene_reports
WHERE year = 2025 AND month = 7 AND day = 28 AND street = 'Humphrey Street';

-- 2. Read the witness interviews from that day.
SELECT name, transcript FROM interviews
WHERE year = 2025 AND month = 7 AND day = 28;

-- 3. Bakery exits within ten minutes of the 10:15am theft.
SELECT license_plate FROM bakery_security_logs
WHERE year = 2025 AND month = 7 AND day = 28
  AND hour = 10 AND minute BETWEEN 15 AND 25
  AND activity = 'exit';

-- 4. People who withdrew money at the Leggett Street ATM that morning.
SELECT p.id, p.name, p.phone_number, p.passport_number, p.license_plate
FROM people p
JOIN bank_accounts b ON b.person_id = p.id
JOIN atm_transactions a ON a.account_number = b.account_number
WHERE a.year = 2025 AND a.month = 7 AND a.day = 28
  AND a.atm_location = 'Leggett Street'
  AND a.transaction_type = 'withdraw';

-- 5. Calls under a minute on the day of the theft.
SELECT caller, receiver, duration FROM phone_calls
WHERE year = 2025 AND month = 7 AND day = 28 AND duration < 60;

-- 6. Earliest flight out of Fiftyville on July 29, 2025.
SELECT f.id, f.hour, f.minute, a.city AS destination
FROM flights f
JOIN airports o ON o.id = f.origin_airport_id
JOIN airports a ON a.id = f.destination_airport_id
WHERE o.city = 'Fiftyville' AND f.year = 2025 AND f.month = 7 AND f.day = 29
ORDER BY f.hour, f.minute
LIMIT 1;

-- 7. Passengers on that flight (flight 36).
SELECT p.id, p.name, p.phone_number, p.passport_number
FROM passengers pa
JOIN people p ON p.passport_number = pa.passport_number
WHERE pa.flight_id = 36;

-- 8. Intersect the clues: bakery exit, ATM withdrawal, short call, and on the flight.
SELECT p.name, p.phone_number
FROM people p
WHERE p.license_plate IN (
        SELECT license_plate FROM bakery_security_logs
        WHERE year = 2025 AND month = 7 AND day = 28
          AND hour = 10 AND minute BETWEEN 15 AND 25 AND activity = 'exit')
  AND p.id IN (
        SELECT b.person_id FROM bank_accounts b
        JOIN atm_transactions a ON a.account_number = b.account_number
        WHERE a.year = 2025 AND a.month = 7 AND a.day = 28
          AND a.atm_location = 'Leggett Street' AND a.transaction_type = 'withdraw')
  AND p.phone_number IN (
        SELECT caller FROM phone_calls
        WHERE year = 2025 AND month = 7 AND day = 28 AND duration < 60)
  AND p.passport_number IN (
        SELECT passport_number FROM passengers WHERE flight_id = 36);

-- 9. The thief's short call on the day of the theft: who was the receiver?
SELECT receiver FROM phone_calls
WHERE caller = '(367) 555-5533'
  AND year = 2025 AND month = 7 AND day = 28 AND duration < 60;

-- 10. Who is the accomplice (the owner of that receiving number)?
SELECT name, phone_number, passport_number FROM people
WHERE phone_number = '(375) 555-8161';

-- 11. Confirm the destination airport for flight 36.
SELECT city, full_name, abbreviation FROM airports
WHERE id = (SELECT destination_airport_id FROM flights WHERE id = 36);
