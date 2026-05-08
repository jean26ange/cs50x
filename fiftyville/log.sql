-- Keep a log of any SQL queries you execute as you solve the mystery.

-- Find crime scene descript
SELECT description
FROM crime_scene_reports
WHERE year = 2024
AND month = 7
AND day = 28
AND street = 'Humphrey Street';

-- Find intervew transcript
SELECT transcript
FROM interviews
WHERE year = 2024
AND month = 7
AND day = 28
AND transcript LIKE '%bakery%';

-- Find the thief's name
SELECT name
FROM people
JOIN bakery_security_logs
ON people.license_plate = bakery_security_logs.license_plate
JOIN phone_calls
ON people.phone_number = phone_calls.caller
JOIN passengers
ON people.passport_number = passengers.passport_number
JOIN flights
ON passengers.flight_id = flights.id
JOIN airports
ON airports.id = flights.origin_airport_id
JOIN bank_accounts
ON people.id = bank_accounts.person_id
JOIN atm_transactions
ON bank_accounts.account_number = atm_transactions.account_number
WHERE bakery_security_logs.year = 2024
AND bakery_security_logs.month = 7
AND bakery_security_logs.day = 28
AND bakery_security_logs.hour = 10
AND bakery_security_logs.minute > 15
AND bakery_security_logs.minute < 25
AND bakery_security_logs.activity = 'exit'
AND phone_calls.year = 2024
AND phone_calls.month = 7
AND phone_calls.day = 28
AND phone_calls.duration < 60
AND atm_transactions.atm_location = 'Leggett Street'
AND atm_transactions.transaction_type = 'withdraw'
AND airports.full_name LIKE 'Fiftyville%'
AND flights.year = 2024
AND flights.month = 7
AND flights.day = 29
ORDER BY flights.hour
LIMIT 1;

-- Find the city the thief escaped to
SELECT city
FROM airports
JOIN flights
ON airports.id = flights.destination_airport_id
WHERE flights.id = 36;

-- Find the accomplice
SELECT name
FROM people
JOIN phone_calls
ON people.phone_number = phone_calls.receiver
WHERE phone_calls.year = 2024
AND phone_calls.month = 7
AND phone_calls.day = 28
AND phone_calls.duration < 60
AND phone_calls.caller =
(
    SELECT phone_number
    FROM people
    WHERE name = 'Bruce'
);
