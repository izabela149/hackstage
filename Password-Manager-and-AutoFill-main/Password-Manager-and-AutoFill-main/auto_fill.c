#include <stdio.h>
#include <string.h>
#include <stdlib.h>

struct pair {
    char *field;
    char *value;
};

//functie care inlocuieste cuv1 cu cuv2 in text
void inlocuire_cuvant(char **text, char *p, char cuv1[], char cuv2[]);

//functie care verifica daca campul gasit e un cuvant intreg
int este_cuvant(char *p, char text[], char cuv[]);

int main()
{
    int n, i;
    scanf("%d", &n);
    getchar();
    struct pair *cuv = malloc(n * sizeof(struct pair));

    for(i = 0; i < n; i++) {
        char field[1000], value[1000];
        scanf("%s %s",field,value);

        cuv[i].field = (char *)malloc((strlen(field) + 1)* sizeof(char));
        strcpy(cuv[i].field, field);

        cuv[i].value = (char *)malloc((strlen(value) + 1)* sizeof(char));
        strcpy(cuv[i].value, value);
    }
    
    if(n)
        getchar();

    char s[11000];
    fgets(s, 11000, stdin);
    char *text = malloc(strlen(s) + 1);
    strcpy(text, s);
    
    char *p;
    for(i = 0; i < n; i++) {
        p = strstr(text, cuv[i].field);

        while(p) {
            if(este_cuvant(p, text, cuv[i].field)) {
                inlocuire_cuvant(&text, p, cuv[i].field, cuv[i].value);
                p = strstr(text, cuv[i].field);
            }
            else
                p = strstr(p + 1, cuv[i].field);
        }
    }
   
    printf("%s", text);
    //eliberare memorie
    for(i = 0; i < n; i++) {
        free(cuv[i].field);
        free(cuv[i].value);
    }
    free(cuv);
    free(text);
    
    return 0;
}

void inlocuire_cuvant(char **text, char *p, char cuv1[], char cuv2[])
{
    int l_text = strlen(*text), l1 = strlen(cuv1), l2 = strlen(cuv2);
    char *aux = malloc(l_text - l1 + l2 + 1);
    int l_prefix = p - (*text);
    strncpy(aux, *text, l_prefix);
    aux[l_prefix] = '\0';
    strcat(aux, cuv2);
    strcat(aux, p + l1);
    free(*text);
    *text = aux;
}   

int este_cuvant(char *p, char text[], char cuv[])
{
    int l = strlen(cuv);
    if(p == text) {
        if(strchr(" .,;:!?\n", *(p+l)))
            return 1;
    }
    else if(*(p + l) == '\0') {
        if(strchr(" .,;:!?\n", *(p-1)))
            return 1;
    }
    else if(strchr(" .,;:!?\n", *(p-1)))
        if(strchr(" .,;:!?\n", *(p+l)))
            return 1;
    return 0;
}