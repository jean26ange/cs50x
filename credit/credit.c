#include <cs50.h>
#include <stdio.h>

int sumprod(long n);
int digit(int m);
bool checksum(int s);
int firstdigits(long numb);
int length(long nb);

int main(void)
{
    long number = get_long("Number: ");
    int sum = sumprod(number);

    if (!checksum(sum))
        printf("INVALID\n");
    else
    {
        int card = firstdigits(number);
        int size = length(number);
        bool isAMEX = size == 15 && (card == 34 || card == 37);
        bool isMASTERCARD =
            size == 16 && (card == 51 || card == 52 || card == 53 || card == 54 || card == 55);
        bool isVISA = (size == 13 || size == 16) && (card / 10) == 4;

        if (isAMEX)
            printf("AMEX\n");
        else if (isMASTERCARD)
            printf("MASTERCARD\n");
        else if (isVISA)
            printf("VISA\n");
        else
            printf("INVALID\n");
    }
}

int sumprod(long n)
{
    int rem;
    int ret = 0;
    int pos = 1;
    while (n != 0)
    {
        rem = n % 10;
        if (pos % 2 == 0)
        {
            rem *= 2;
            if (rem > 9)
                rem = digit(rem);
        }
        ret += rem;
        n /= 10;
        pos++;
    }
    return ret;
}

int digit(int m)
{
    int rem;
    int ret = 0;
    while (m != 0)
    {
        rem = m % 10;
        ret += rem;
        m /= 10;
    }
    return ret;
}

bool checksum(int s)
{
    if (s % 10 == 0)
        return true;
    return false;
}

int firstdigits(long numb)
{
    long x = 1;
    int y = length(numb) - 2;
    while (y > 0)
    {
        x *= 10;
        y--;
    }
    return numb / x;
}

int length(long nb)
{
    int rem;
    int count = 0;
    while (nb != 0)
    {
        rem = nb % 10;
        nb /= 10;
        count++;
    }
    return count;
}
