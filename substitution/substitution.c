#include <cs50.h>
#include <ctype.h>
#include <stdio.h>
#include <string.h>

int len;

bool only_alphabetic_characters(string s);
bool repeated_characters(string s);
string encipher(string s, string key);

int main(int argc, string argv[]) // obtenir la clé via la ligne de commande
{
    // valider la clé
    if (argc != 2)
    {
        printf("Usage: ./substitution KEY\n");
        return 1;
    }
    else
    {
        // stocker dans la variable globale 'len', la longueur de la variable 'argv[1]'
        len = strlen(argv[1]);

        if (len != 26)
        {
            printf("Key must contain 26 characters.\n");
            return 1;
        }
        else if (!only_alphabetic_characters(argv[1]))
        {
            printf("Key must only contain alphabetic characters.\n");
            return 1;
        }
        else if (repeated_characters(argv[1]))
        {
            printf("Key must not contain repeated characters.\n");
            return 1;
        }
    }

    // obtenir le texte brut
    string plaintext = get_string("plaintext:  ");

    // chiffrement
    string ciphertext = encipher(plaintext, argv[1]);

    // affichage du texte chiffré
    printf("ciphertext: %s\n", ciphertext);

    return 0;
}

bool only_alphabetic_characters(string s)
{
    // vérifier si la clé ne contient que des charactères alphabétiques
    for (int i = 0; i < len; i++)
        if (!isalpha(s[i]))
            return false;
    return true;
}

bool repeated_characters(string s)
{
    // vérifier si les charactères contenus dans la clé se répètent
    for (int i = 0; i < len; i++)
    {
        int count = 0;
        for (int j = i; j < len; j++)
        {
            if (s[i] == s[j])
                count++;
            if (count != 1)
                return true;
        }
    }
    return false;
}

string encipher(string s, string key)
{
    for (int i = 0, length = strlen(s); i < length; i++)
    {
        int j;
        if (isupper(s[i]))
        {
            j = s[i] - 'A';
            key[j] = toupper(key[j]);
        }
        else if (islower(s[i]))
        {
            j = s[i] - 'a';
            key[j] = tolower(key[j]);
        }
        if (isalpha(s[i]))
            s[i] = key[j];
    }
    return s;
}
