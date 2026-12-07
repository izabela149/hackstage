#include <stdio.h>
#include <string.h>
#include <stdlib.h>

//alias pentru functii care primesc
//char ca argument și returnează *char
typedef char* (*codare)(char c);

//functia care generează șirul de lungime L, cu funcția rand
char* generare_sir(int seed, int L);

//bazată pe nr de apariții
char* codificare1(char c);

//transformări pe biți
char* codificare2(char c);

//conversie de litere, din mici în mari
char* codificare3(char c);

//functia care pentru fiecare caracter aplica o codificare
//si adauga rezultatul la sirul final
char* transformare_sir(codare *vector_codificari, char *s);

int main()
{
    int seed, L;
    codare vector_codificari[3] = {codificare1, codificare2, codificare3};
    scanf("%d%d", &seed, &L);
    char *s = generare_sir(seed, L);
    char *final = transformare_sir(vector_codificari, s);

    printf("%s\n", final);
    free(s);
    free(final);
    return 0;
}

char* generare_sir(int seed, int L)
{
    char *s = (char *)malloc((L+1) * sizeof(char));
    int i;
    srand(seed);
    for(i = 0; i < L; i++)
        s[i] = 32 + rand() % 94;
    s[L] = '\0';
    return s;
}

char* codificare1(char c)
{
    static int frecventa[132] = {0};
    frecventa[(int) c]++;
    int l = frecventa[(int) c];
    char *rez = (char *)malloc((l + 2) * sizeof(char));
    sprintf(rez, "%c%d", c, l - 1);
    return rez;
}

char* codificare2(char c)
{
    unsigned char copie = (unsigned char)c;
    copie ^= (1 << 3);
    copie ^= (1 << 6);
    unsigned char temp = copie;
    int nr_de_1 = 0;
    for(int i = 0; i < 8; i++) {
        if(temp & 1) nr_de_1++;
        temp >>= 1;
    }
    copie |= 0x20;
    copie &= ~1;
    char *rez = (char *)malloc(10 * sizeof(char));
    sprintf(rez, "%c%d", copie, nr_de_1);
    return rez;
}

char* codificare3(char c)
{
    char *rez = (char *)malloc(2 * sizeof(char));
    if(c >= 'a' && c <= 'z')
        rez[0] = c - 32;
    else
        rez[0] = c;
    rez[1] = '\0';
    return rez;
}

char* transformare_sir(codare *vector_codificari, char *s)
{
    int i, nr, l = strlen(s);
    int capacitate = l * 10;
    char *rez = malloc(capacitate);
    int poz = 0;

    for(i = 0; i < l; i++) {
        nr = rand() % 3;
        char *codificat = vector_codificari[nr](s[i]);
        int lungime = strlen(codificat);
        if(poz + lungime + 1 > capacitate) {
            capacitate = (poz + lungime + 1) * 2;
            rez = realloc(rez, capacitate);
        }

        memcpy(rez + poz, codificat, lungime);
        poz = poz + lungime;
        free(codificat);
    }
    rez[poz] = '\0';
    return rez;
}