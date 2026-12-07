#include <stdio.h>
#include <string.h>
#include <ctype.h>

//functie care verifica daca un sir contine doar litere
int doarLitere(char sir[]);

//functie care genereaza alfabetul nostru extins
void alfabetExtins(char alfabet[]);

//functie care extinde cheia prin repetare pana la lungimea textului
void extindereCheie(char cheie[], char text[]);

//functie care calculeaza distanta de la <litera> la a in alfabetul extins
int distanta(char litera);

//functie pentru transformarea textului clar dupa regula
void criptare(char cheie[], char text[], char alfabet[]);

int main()
{
    char cheie[140000], text[140000], alfabet[52];
    scanf("%s%s", cheie, text);

    if(doarLitere(cheie) == 0 || doarLitere(text) == 0) {
        printf("INVALID\n");
        return 0;
    }
    
    alfabetExtins(alfabet);

    extindereCheie(cheie, text);

    criptare(cheie, text, alfabet);

    printf("%s\n", text);
    
    return 0;
}

int doarLitere(char sir[]) {
    int i;
    for(i = 0; i < strlen(sir); i++)
        if(isalpha(sir[i]) == 0)
            return 0;
    return 1;
}

void alfabetExtins(char alfabet[])
{
    int i;
    for(i = 0; i < 26; i++)
        alfabet[i] = 'a' + i;
    for(i = 26; i < 52; i++)
        alfabet[i] = 'A' + i - 26;
}

void extindereCheie(char cheie[], char text[]) {
    char copieCheie[140000];
    int i;
    strcpy(copieCheie, cheie);
    while(strlen(cheie) < strlen(text))
        strcat(cheie, copieCheie);
    for(i = strlen(cheie); i > strlen(text) - 1; i--)
        cheie[i] = '\0';
}

int distanta(char litera) {
    int dist;
    if(litera >= 'a' && litera <= 'z')
        dist = (int)litera - (int)'a';
    else
        dist = (int)litera - (int)'A' + 26;  
    return dist;
}

void criptare(char cheie[], char text[], char alfabet[]) {
    int i;
    for(i = 0; i < strlen(text); i++)
    {
        if(text[i] >= 'A' && text[i] <= 'Z')
            text[i] = alfabet[((int)text[i] - (int)'A' + distanta(cheie[i]) + 26) % 52];
        else
            text[i] = alfabet[((int)text[i] - (int)'a' + distanta(cheie[i])) % 52];
    }
}
