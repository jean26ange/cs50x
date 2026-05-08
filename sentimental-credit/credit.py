from cs50 import get_int
from re import fullmatch


def main():
    # Prompt the user for a credit card number
    number = str(get_int("Number: "))

    # Report whether valid card or not
    if checksum(number) != 0:
        print("INVALID")
    else:
        isAMEX = bool(fullmatch(r"(34|37)\d{13}", number))
        isMASTERCARD = bool(fullmatch(r"(5[1-5])\d{14}", number))
        isVISA = bool(fullmatch(r"4\d{12}(\d{3})?", number))

        if isAMEX:
            print("AMEX")
        elif isMASTERCARD:
            print("MASTERCARD")
        elif isVISA:
            print("VISA")
        else:
            print("INVALID")


def checksum(s_number):
    sum = 0
    for j in range(len(s_number) - 2, -1, -2):
        i_number = int(s_number[j]) * 2
        if i_number % 10 == i_number:
            sum += i_number
        else:
            sum += i_number // 10
            sum += i_number % 10

    for k in range(len(s_number) - 1, -1, -2):
        sum += int(s_number[k])

    return sum % 10


main()
