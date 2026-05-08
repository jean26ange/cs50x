#include <cs50.h>
#include <ctype.h>
#include <math.h>
#include <stdio.h>
#include <string.h>

// declarer une variable globale 'taille du text'
int length;

int count_letters(string text);
int count_words(string text);
int count_sentences(string text);
int grade_level(double l, double w, double s);

int main(void)
{
    // inviter l'utilisateur à saisir du texte
    string text = get_string("Text: ");

    // stocker la taille du texte dans notre variable globale
    length = strlen(text);

    // compter le nombre de lettres dans le texte
    int letters = count_letters(text);

    // compter le nombre de mots dans le texte
    int words = count_words(text);

    // compter le nombre de phrases dans le texte
    int sentences = count_sentences(text);

    // afficher le niveau de lecture
    int level = grade_level(letters, words, sentences);
    if (level < 1)
        printf("Before Grade 1\n");
    else if (level < 16)
        printf("Grade %d\n", level);
    else
        printf("Grade 16+\n");
}

int count_letters(string text)
{
    int count = 0;
    for (int i = 0; i < length; i++)
        if (isalpha(text[i]))
            count++;
    return count;
}

int count_words(string text)
{
    int count = 0;
    for (int j = 0; j < length; j++)
        if (isblank(text[j]))
            count++;
    return count + 1;
}

int count_sentences(string text)
{
    int count = 0;
    for (int k = 0; k < length; k++)
    {
        bool ispunct = (text[k] == '.' || text[k] == '!' || text[k] == '?');
        if (ispunct)
            count++;
    }
    return count;
}

int grade_level(double l, double w, double s)
{
    l = (l / w) * 100;
    s = (s / w) * 100;
    return round(0.0588 * l - 0.296 * s - 15.8);
}
