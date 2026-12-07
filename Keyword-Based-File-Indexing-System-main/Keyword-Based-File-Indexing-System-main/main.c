/*STOICA Izabela-Maria - 315CC*/
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

struct lista_cuvinte {
    char cuv[100];
    struct lista_cuvinte* urm;
};

struct Node {
    char id[100];
    int scor;
    int nr_cuv_cheie;
    struct lista_cuvinte *cuvinte_cheie;
    struct Node *urm;
    struct Node *ant;
};

struct lista {
    struct Node* head;
    struct Node* tail;
};

struct nod_arbore {
    char c;
    struct nod_arbore* fii[26];
    int final;
    int nrFiles;
    struct Node* files[100];
};

struct arbore {
    struct nod_arbore* radacina;
};

struct sistem {
    int nr_total_cuv_cheie;
    struct arbore arbore;
    struct lista lista_fisiere;
};

void ADD(struct sistem* sistem, struct Node* fisier, FILE* f2) {
    int gasit = 0;
    struct Node* curent = sistem->lista_fisiere.head;
    while(curent) {
        if(strcmp(curent->id, fisier->id) == 0)
            gasit = 1;
        curent = curent->urm;
    }
    //daca indicatorul a fost gasit
    if(gasit) {
        fprintf(f2, "EXISTS\n");
        return; //esueaza
    }
    
    //daca nu, se insereaza in lista de fisiere
    if(sistem->lista_fisiere.tail == NULL) {
        //daca lista e nula
        fisier->urm = NULL;
        fisier->ant = NULL;
        sistem->lista_fisiere.head = fisier;
        sistem->lista_fisiere.tail = fisier;
    }
    else {
        fisier->urm = NULL;
        sistem->lista_fisiere.tail->urm = fisier;
        fisier->ant = sistem->lista_fisiere.tail;
        sistem->lista_fisiere.tail = fisier;
    }

    //se insereaza cuvinte cheie in arborele de regasire
    struct lista_cuvinte* cuv = fisier->cuvinte_cheie;

    while(cuv) {
        struct nod_arbore* p = sistem->arbore.radacina;
        for(int j = 0; j < strlen(cuv->cuv); j++) {
            int index = cuv->cuv[j] - 'a';
            if(p->fii[index] == NULL) {
                struct nod_arbore* nou = malloc(sizeof(struct nod_arbore));
                nou->c = cuv->cuv[j];
                nou->final = 0;
                nou->nrFiles = 0;
                for(int k = 0; k < 26; k++)
                    nou->fii[k] = NULL;
                p->fii[index] = nou;
            }
            p = p->fii[index];
        }
        p->final = 1;
        p->files[p->nrFiles++] = fisier;
        cuv = cuv->urm;
    }
    fprintf(f2, "OK\n");
}

int PRINT(struct nod_arbore* nod, char cuvant[], int lvl, FILE* f2)
{
    if(nod == NULL)
        return 0;
    int count = 0;
    cuvant[lvl] = nod->c;
    if(nod->final) {
        count++;
        cuvant[lvl + 1] = '\0';
        fprintf(f2, "%s %d ", cuvant, nod->nrFiles);
        char temp[100][100];
        for(int i = 0; i < nod->nrFiles; i++)
            strcpy(temp[i], nod->files[i]->id);
        for(int i = 0; i < nod->nrFiles - 1; i++) {
            for(int j = i + 1; j < nod->nrFiles; j++) {
                if(strcmp(temp[i], temp[j]) > 0) {
                    char aux[100];
                    strcpy(aux, temp[i]);
                    strcpy(temp[i], temp[j]);
                    strcpy(temp[j], aux);
                }
            }
        }
        for(int i = 0; i < nod->nrFiles; i++)
            fprintf(f2, "%s ", temp[i]);
        fprintf(f2, "\n");
    }
    for(int i = 0; i < 26; i++) {
        if(nod->fii[i])
            count = count + PRINT(nod->fii[i], cuvant, lvl + 1, f2);
    }
    return count;
}

void DEL(struct sistem *sistem, char id[100], int nivel, FILE* f2) {
    struct Node* curent = sistem->lista_fisiere.head;
    //verificam daca id ul exista
    int gasit = 0;
    //se cauta id ul in lista de fisiere
    while(curent) {
        if(strcmp(id, curent->id) == 0) {
            gasit = 1;
            //id ul a fost gasit, trebuie sters fisierul
            struct lista_cuvinte* k = curent->cuvinte_cheie;
            while(k) {
                struct nod_arbore* p = sistem->arbore.radacina;
                struct nod_arbore* drum[100];
                int l = 0;
                int indexuri[100];
                for(int i = 0; k->cuv[i]; i++) {
                    int index = k->cuv[i] - 'a';
                    drum[l] = p;
                    indexuri[l] = index;
                    l++;
                    if(p->fii[index] == NULL)
                        break;
                    p = p->fii[index];
                }

                //eliminarea fisierelor din nodul terminal
                int poz = 0;
                for(int i = 0; i < p->nrFiles; i++)
                    if(p->files[i] != curent) {
                        p->files[poz] = p->files[i];
                        poz++;
                    }
                p->nrFiles = poz;
                if(p->nrFiles == 0)
                    p->final = 0;

                //stergem cuvintele
                for(int i = l - 1; i >= 0; i--) {
                    struct nod_arbore* tata = drum[i];
                    int index = indexuri[i];
                    struct nod_arbore* copil = tata->fii[index];
                    if(copil == NULL)
                        break;
                    int are_fii = 0;
                    for(int j = 0; j < 26; j++) {
                        if(copil->fii[j])
                            are_fii = 1;
                    }

                    //stergem
                    if(are_fii == 0 && copil->final == 0 && copil->nrFiles == 0) {
                        free(copil);
                        tata->fii[index] = NULL;
                    }
                    else break;

                }
                k = k->urm;
            }
            
            //se elimina fisierul din lista de fisiere
            if(curent->ant)
                curent->ant->urm = curent->urm;
            else
                sistem->lista_fisiere.head = curent->urm;
            if(curent->urm)
                curent->urm->ant = curent->ant;
            else
                sistem->lista_fisiere.tail = curent->ant;
            free(curent);
            fprintf(f2, "OK\n");
            return;
        }
        curent = curent->urm;
    }
    if(!gasit) {
        fprintf(f2, "NOT FOUND\n");
    }
}

//adauga un cuvant-cheie la un fisier
void ADDKW(struct sistem* sistem, char id[], char cuv_cheie[], FILE* f2)
{
    //verific daca id-ul exista in sistem
    int gasit = 0;
    struct Node* curent = sistem->lista_fisiere.head;
    while(curent) {
        if(strcmp(curent->id, id) == 0) {
            gasit = 1;
            break;
        }
        curent = curent->urm;
    }
    if(!gasit) {
        //daca nu exista, operatia esueaza
        fprintf(f2, "NOT FOUND\n");
        return;
    }
    //daca am gasit fisierul in sistem
    if(gasit) {
        //verific daca am deja cuv-cheie
        //parcurg arborele
        struct nod_arbore* arbore_curent = sistem->arbore.radacina;
        int k = 0; //indice litera in cuv cheie
        int exista = 1;
        while(k < strlen(cuv_cheie)) {
            int gasit_litera = 0;
            for(int i = 0; i < 26; i++) {
                if(cuv_cheie[k] == 'a' + i) {
                    if(arbore_curent->fii[i]) {
                        arbore_curent = arbore_curent->fii[i];
                        k++;
                        gasit_litera = 1;
                        break;
                    }
                }
            }
            if(!gasit_litera) {
                exista = 0;
                break;
            }
        }

        //adaug cuvantul
        //ca in ADD
        struct nod_arbore* p = sistem->arbore.radacina;
        for(int j = 0; j < strlen(cuv_cheie); j++) {
            int index = cuv_cheie[j] - 'a';
            if(p->fii[index] == NULL) {
                struct nod_arbore* nou = malloc(sizeof(struct nod_arbore));
                nou->c = cuv_cheie[j];
                nou->final = 0;
                nou->nrFiles = 0;
                for(int k = 0; k < 26; k++)
                    nou->fii[k] = NULL;
                p->fii[index] = nou;
            }
            p = p->fii[index];
        }
        //verificam daca fisierul exista deja
        for(int i = 0; i < p->nrFiles; i++) {
            if(p->files[i] == curent) {
                fprintf(f2, "OK\n");
                return;
            }
        }
        //in nodul terminal adaug referinta catre fisier
        p->final = 1;
        p->files[p->nrFiles++] = curent;
        struct lista_cuvinte* nou_kw = malloc(sizeof(struct lista_cuvinte));
        strcpy(nou_kw->cuv, cuv_cheie);
        nou_kw->urm = curent->cuvinte_cheie;
        curent->cuvinte_cheie = nou_kw;
        fprintf(f2, "OK\n");
    }
}

//sterge un cuvant cheie din fisier
void DELKW(struct sistem* sistem, char id[], char cuv_cheie[], FILE* f2)
{
    //verific daca id-ul exista in sistem
    int gasit = 0;
    struct Node* curent = sistem->lista_fisiere.head;
    while(curent) {
        if(strcmp(curent->id, id) == 0) {
            gasit = 1;
            break;
        }
        curent = curent->urm;
    }
    if(!gasit) {
        //daca nu exista, operatia esueaza
        fprintf(f2, "NOT FOUND\n");
        return;
    }
    //daca am gasit fisierul in sistem
    if(gasit) {
        //verific daca am cuv-cheie in lista sa de cuvinte
        //parcurg arborele
        struct nod_arbore* arbore_curent = sistem->arbore.radacina;
        struct nod_arbore* drum[100];
        int indexuri[100];
        int k = 0, l = 0; //indice litera in cuv cheie
        int exista = 1;
        while(k < strlen(cuv_cheie)) {
            int gasit_litera = 0;
            int index = cuv_cheie[k] - 'a';
            if(arbore_curent->fii[index]) {
                drum[l] = arbore_curent;
                indexuri[l] = index;
                l++;
                arbore_curent = arbore_curent->fii[index];
                k++;
                gasit_litera = 1;
            }
            if(!gasit_litera) {
                exista = 0;
                break;
            }
        }

        if(exista && arbore_curent->final) {
            int poz = -1;
            for(int i = 0; i < arbore_curent->nrFiles; i++) {
                if(arbore_curent->files[i] == curent) {
                    poz = i;
                    break;
                }
            }

            if(poz != -1) {
                for(int i = poz; i < arbore_curent->nrFiles - 1; i++)
                    arbore_curent->files[i] = arbore_curent->files[i+1];
                arbore_curent->nrFiles--;

                //daca nodul terminal nu mai are referinte trebuie sters
                if(arbore_curent->nrFiles == 0) {
                    arbore_curent->final = 0;
                }
            }
        }

        if(arbore_curent->nrFiles == 0) {
            //stergem cuvantul
            //ca in functia DEL
            for(int i = l - 1; i >= 0; i--) {
                struct nod_arbore* tata = drum[i];
                int index = indexuri[i];
                struct nod_arbore* copil = tata->fii[index];
                int are_fii = 0;
                for(int j = 0; j < 26; j++) {
                    if(copil->fii[j])
                        are_fii = 1;
                }

                //stergem
                if(are_fii == 0 && copil->final == 0 && copil->nrFiles == 0) {
                    free(copil);
                    tata->fii[index] = NULL;
                }
                else break;
            }
        }

        //se sterge cuvantul cheie din lista de cuvinte
        struct lista_cuvinte* curent_cuv = curent->cuvinte_cheie, *ant = NULL;
        while(curent_cuv) {
            if(strcmp(curent_cuv->cuv, cuv_cheie) == 0) {
                if(ant)
                    ant->urm = curent_cuv->urm;
                else
                    curent->cuvinte_cheie = curent_cuv->urm;
                free(curent_cuv);
                curent->nr_cuv_cheie--;
                break;
            }
            ant = curent_cuv;
            curent_cuv = curent_cuv->urm;
        }
        fprintf(f2, "OK\n");
    }
}

//afiseaza fisierele care au cuv cheie primit
void FIND(struct sistem* sistem, char cuv_cheie[], FILE* f2)
{
    int k = 0;
    int nr = 0; //cate fisiere gasim
    struct nod_arbore* curent = sistem->arbore.radacina;
    while(k < strlen(cuv_cheie)) {
        int gasit_litera = 0;
        for(int i = 0; i < 26; i++) {
            if(curent->fii[i]) {
                if('a' + i == cuv_cheie[k]) {
                    curent = curent->fii[i];
                    gasit_litera = 1;
                    k++;
                    break; //am gasit deja litera, trecem la urmatoarea
                }
            }
        }
        if(!gasit_litera) {
            fprintf(f2, "EMPTY\n");
            return;
        }
    }

    //daca am gasit cuvantul, afisam id-urile lexicografic
    //le punem separat intr-o matrice de cuvinte si o sortam, apoi afisam
    if(curent->final) {
        char cuvinte[100][100];
        //creare matrice cuvinte
        for(int i = 0; i < curent->nrFiles; i++) {
            struct Node* fisier = curent->files[i];
            strcpy(cuvinte[i], fisier->id);
        }
        //sortare matrice cuvinte
        char aux[100];
        for(int i = 0; i < curent->nrFiles - 1; i++) {
            for(int j = i + 1; j < curent->nrFiles; j++)
                if(strcmp(cuvinte[i], cuvinte[j]) > 0) {
                    strcpy(aux, cuvinte[i]);
                    strcpy(cuvinte[i], cuvinte[j]);
                    strcpy(cuvinte[j], aux);
                }
        }
        nr = curent->nrFiles;
        //afisam id-urile ordonate
        fprintf(f2, "%d ", nr);
        for(int i = 0; i < curent->nrFiles; i++)
            fprintf(f2, "%s ", cuvinte[i]);
        fprintf(f2, "\n");
    }
}

//functie ajutatoare ca sa stabilim ordinea in heap
int primul(struct Node* n1, struct Node* n2) {
    if(n1->scor > n2->scor) return 1;
    if(n1->scor < n2->scor) return 0;
    return strcmp(n1->id, n2->id) < 0;
}

//cele mai relevante k fisiere asociate cuvantului
void TOPK(struct sistem* sistem, char cuv_cheie[], int k, FILE* f2) {
    //cautam cuvantul cheie in sistem
    int k2 = 0;
    struct nod_arbore* curent = sistem->arbore.radacina;
    while(k2 < strlen(cuv_cheie)) {
        int gasit_litera = 0;
        for(int i = 0; i < 26; i++) {
            if(curent->fii[i]) {
                if('a' + i == cuv_cheie[k2]) {
                    curent = curent->fii[i];
                    gasit_litera = 1;
                    k2++;
                }
            }
        }
        if(!gasit_litera) {
            fprintf(f2, "EMPTY\n");
            return;
        }
    }
    //daca am ajuns la un nod care nu e terminal
    if(!curent->final || curent->nrFiles == 0) {
        fprintf(f2, "EMPTY\n");
        return;
    }

    //dupa ce am ajuns in nodul terminal
    //punem referintele catre fisiere intr-un max-heap
    //determinam scorul maxim
    struct Node* heap[100];
    int dim = 0;
    for(int i = 0; i < curent->nrFiles; i++) {
        heap[dim] = curent->files[i];
        int fiu = dim;
        dim++;
        //urcam fisierul daca are scor mai mare
        //daca au scor egal, luam lexicografic
        //folosim functia ajutatoare definita deasupra
        while(fiu > 0) {
            int parinte = (fiu - 1) / 2;
            if(primul(heap[fiu], heap[parinte])) {
                struct Node* aux = heap[fiu];
                heap[fiu] = heap[parinte];
                heap[parinte] = aux;
                fiu = parinte;
            }
            else break;
        }
    }
    //extragem primele k
    int afisate = 0;
    int maxim;
    if(k < dim)
        maxim = k;
    else
        maxim = dim;
    fprintf(f2, "%d ", maxim);
    while(afisate < maxim) {
        fprintf(f2, "%s", heap[0]->id);
        afisate++;
        if(afisate < maxim) fprintf(f2, " ");
        dim--;
        heap[0] = heap[dim];
        int parinte = 0;
        while(1) {
            int st = 2 * parinte + 1;
            int dr = 2 * parinte + 2;
            int best = parinte;

            if(st < dim) {
                if(primul(heap[st], heap[best]))
                    best = st;
            }

            if(dr < dim) {
                if(primul(heap[dr], heap[best]))
                    best = dr;
            }

            if(best != parinte) {
                struct Node* aux = heap[parinte];
                heap[parinte] = heap[best];
                heap[best] = aux;
                parinte = best;
            }
            else break;
        }
    }
    fprintf(f2, "\n");
}

//functia prefix
void PREFIX(struct sistem* sistem, char prefix[], FILE* f2)
{
    int k = 0;
    struct nod_arbore* curent = sistem->arbore.radacina;
    while(k < strlen(prefix)) {
        int index = prefix[k] - 'a';
        if(index >= 0 && index < 26 && curent->fii[index]) {
            curent = curent->fii[index];
            k++;
        }
        else {
            fprintf(f2, "EMPTY\n");
            return;
        }
    }
    struct nod_arbore* stiva[1000];
    int top = 0;
    stiva[top++] = curent;
    struct Node* colectie[1000];
    int nr = 0;

    while(top > 0) {
        struct nod_arbore* nod = stiva[--top];
        if(nod->final) {
            for(int i = 0; i < nod->nrFiles; i++)
                colectie[nr++] = nod->files[i];
        }

        for(int i = 0; i < 26; i++) {
            if(nod->fii[i]) {
                stiva[top++] = nod->fii[i];
            }
        }
    }
    
    if(nr == 0) {
        fprintf(f2, "EMPTY\n");
        return;
    }

    char id_unic[100][100];
    int nr_unic = 0;

    for(int i = 0; i < nr; i++) {
        int exista = 0;
        for(int j = 0; j < nr_unic; j++) {
            if(strcmp(id_unic[j], colectie[i]->id) == 0) {
                exista = 1;
                break;
            }
        }
        if(!exista)
            strcpy(id_unic[nr_unic++], colectie[i]->id);
    }

    //sortare matrice
    char aux[100];
    for(int i = 0; i < nr_unic - 1; i++) {
        for(int j = i + 1; j < nr_unic; j++)
            if(strcmp(id_unic[i], id_unic[j]) > 0) {
                strcpy(aux, id_unic[i]);
                strcpy(id_unic[i], id_unic[j]);
                strcpy(id_unic[j], aux);
            }
    }
    //afisam id-urile ordonate
    fprintf(f2, "%d", nr_unic);
    for(int i = 0; i < nr_unic; i++)
        fprintf(f2, " %s", id_unic[i]);
    fprintf(f2, "\n");
}

void free_arbore(struct nod_arbore* nod) {
    if(nod == NULL)
        return;
    for(int i = 0; i < 26; i++) {
        if(nod->fii[i] != NULL)
            free_arbore(nod->fii[i]);
    }
    free(nod);
}

void free_sistem(struct sistem* s) {
    struct Node* curent = s->lista_fisiere.head;
    while(curent != NULL) {
        struct Node* aux = curent;
        curent = curent->urm;

        struct lista_cuvinte* cuv = aux->cuvinte_cheie;
        while(cuv != NULL) {
            struct lista_cuvinte* aux_cuv = cuv;
            cuv = cuv->urm;
            free(aux_cuv);
        }
        free(aux);
    }
    free_arbore(s->arbore.radacina);
}
int main()
{
    //deschidere fisiere
    FILE* f1 = fopen("indexare.in", "r");
    FILE* f2 = fopen("indexare.out", "w");
    //initializare sistem
    struct sistem sistem;
    sistem.lista_fisiere.head = NULL;
    sistem.lista_fisiere.tail = NULL;
    sistem.arbore.radacina = malloc(sizeof(struct nod_arbore));
    for(int i= 0 ; i < 26; i++)
        sistem.arbore.radacina->fii[i] = NULL;
    sistem.arbore.radacina->final = 0;
    sistem.arbore.radacina->nrFiles = 0;

    //citirea
    int n; //nr operatii
    fscanf(f1, "%d", &n);
    for(int i = 0; i < n; i++) {
        char instructiune[20];
        fscanf(f1, "%s", instructiune);
        if(strcmp(instructiune, "ADD") == 0) {
            struct Node* nou = malloc(sizeof(struct Node));
            fscanf(f1, "%s %d %d", nou->id, &nou->scor, &nou->nr_cuv_cheie);
            nou->cuvinte_cheie = NULL;
            struct lista_cuvinte* ultim = NULL;
            for(int j = 0; j < nou->nr_cuv_cheie; j++) {
                struct lista_cuvinte* lista = malloc(sizeof(struct lista_cuvinte));
                fscanf(f1, "%s", lista->cuv);
                lista->urm = NULL;
                if(nou->cuvinte_cheie == NULL)
                    nou->cuvinte_cheie = lista;
                else
                    ultim->urm = lista;

            ultim = lista;
            }
            ADD(&sistem, nou, f2);
        }
        else if(strcmp(instructiune, "PRINT") == 0) {
            char cuvant[100];
            int total = 0;
            for(int j = 0; j < 26; j++) {
                if(sistem.arbore.radacina->fii[j])
                    total += PRINT(sistem.arbore.radacina->fii[j], cuvant, 0, f2);
            }
            if(total == 0)
                fprintf(f2, "EMPTY\n");
        }
        else if(strcmp(instructiune, "DEL") == 0) {
            char id[100];
            fscanf(f1, "%s", id);
            DEL(&sistem, id, 0, f2);
        }
        else if(strcmp(instructiune, "ADDKW") == 0) {
            char id[100];
            char cuv[100];
            fscanf(f1, "%s %s", id, cuv);
            ADDKW(&sistem, id, cuv, f2);
        }
        else if(strcmp(instructiune, "DELKW") == 0) {
            char id[100];
            char cuv[100];
            fscanf(f1, "%s %s", id, cuv);
            DELKW(&sistem, id, cuv, f2);
        }
        else if(strcmp(instructiune, "FIND") == 0) {
            char cuv[100];
            fscanf(f1, "%s", cuv);
            FIND(&sistem, cuv, f2);
        }
        else if(strcmp(instructiune, "TOPK") == 0) {
            char cuv[100];
            int d;
            fscanf(f1, "%s %d", cuv, &d);
            TOPK(&sistem, cuv, d, f2);
        }
        else if(strcmp(instructiune, "PREFIX") == 0) {
            char cuv[100];
            fscanf(f1, "%s", cuv);
            PREFIX(&sistem, cuv, f2);
        }
    }
    free_sistem(&sistem);
    fclose(f1);
    fclose(f2);
    return 0;
}