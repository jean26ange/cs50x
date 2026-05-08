#include <cs50.h>
#include <ctype.h>
#include <stdio.h>
#include <string.h>

char POINTS[] = {1, 3, 3, 2, 1, 4, 2, 4, 1, 8, 5, 1, 3, 1, 1, 3, 10, 1, 1, 1, 1, 4, 4, 8, 4, 10};

int compute_score(string word);
int winner(int x, int y);

int main(void)
{
    // inviter l'utilisateur à entrer deux mots
    string word1 = get_string("Player 1: ");
    string word2 = get_string("Player 2: ");

    // calculer le score de chaque mot
    int score1 = compute_score(word1);
    int score2 = compute_score(word2);

    // afficher le gagnant
    int wins = winner(score1, score2);
    if (wins)
        printf("Player %d wins!\n", wins);
    else
        printf("Tie!\n");
}

int compute_score(string word)
{
    int score = 0;
    for (int i = 0, s = strlen(word); i < s; i++)
    {
        if (isupper(word[i]))
            score += POINTS[word[i] - 'A'];
        else if (islower(word[i]))
            score += POINTS[word[i] - 'a'];
    }
    return score;
}

int winner(int x, int y)
{
    if (x > y)
        return 1;
    else if (x < y)
        return 2;
    else
        return 0;
}
