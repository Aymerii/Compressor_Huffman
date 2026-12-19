#include <stdio.h>
#include <stdlib.h>
#include <limits.h>
#include <string.h>

typedef struct Noeud {
    unsigned char caractere;
    unsigned long frequence;
    struct Noeud* gauche;
    struct Noeud* droite;
}Node;

Node* creer_noeud(unsigned char c, unsigned long freq){
    Node* n = malloc(sizeof(Node));
    if(n == NULL){
        printf("Erreur d'allocation\n");
        exit(1);
    }

    n->caractere = c;
    n->frequence = freq;
    n->gauche = NULL;
    n->droite = NULL;

    return n;
}

Node* creer_parent(Node* g, Node* d){
    Node* parent = creer_noeud(42,g->frequence + d->frequence); //42 = * visuel sur terminal via afficher arbre comprendre que c'est un noeud parent
    parent->gauche = g;
    parent->droite = d;

    return parent;
}

void liberer_arbre(Node* n){
    if(n == NULL)return;
    liberer_arbre(n -> gauche);
    liberer_arbre(n -> droite);
    free(n);
}

void afficher_arbre(Node *n, int profondeur){
    if(n == NULL) return;
    for(int i = 0;i < profondeur;i++){
            printf("    ");
    }
    if(n -> gauche == NULL && n -> droite == NULL){
        printf("%c(%lu)\n",n->caractere,n->frequence);
    }
    else{
        printf("*(%lu)\n",n->frequence);
    }
    afficher_arbre(n->gauche, profondeur +1);
    afficher_arbre(n->droite, profondeur +1);
}

void compter_frequences(const char *nom_fichier, unsigned long freq[256]){
    FILE *f = fopen(nom_fichier, "rb");   // "r" = lecture, "b" = binaire
    if (f == NULL) {
        printf("Impossible d'ouvrir le fichier\n");
        exit(1);
    }
    int octet;
    while ((octet = fgetc(f)) != EOF) { //-1 == EOF
        freq[octet]++;
    }
    fclose(f);                          
}

void afficher_frequences(unsigned long freq[256]){
    for(int i= 0; i < 256; i++){
        if(freq[i]!= 0){
            printf("octet %d (%c) : %lu\n", i, i, freq[i]);
        }
    }
}

void indice_deux_min(int* i1, int* i2, Node* noeuds[]){
    unsigned long min1 = ULONG_MAX;
    unsigned long min2 = ULONG_MAX;
    *i1 = -1;
    *i2 = -1;

    for(int i = 0;i < 256; i++){
        if(noeuds[i] != 0){
            if(noeuds[i]->frequence < min1){
                min1 = noeuds[i]-> frequence;
                *i1 = i;
            }
        }
    }
    for(int i = 0; i < 256; i++){
        if(noeuds[i] != 0){
            if(noeuds[i]->frequence < min2 && i != *i1){
                    min2 = noeuds[i]->frequence;
                    *i2 = i;
            }
        }
    }
}

Node* construire_arbre(unsigned long freq[]){
    int n = 0;
    Node* noeuds[256] = {0};
    for(int i = 0;i < 256; i++){
        if (freq[i] != 0){
            noeuds[n] = creer_noeud(i,freq[i]);
            n++;
        }
    }

    int indice_min1;
    int indice_min2;

    while(n > 1){
        indice_deux_min(&indice_min1, &indice_min2, noeuds);
        Node* nouveau_parent = creer_parent(noeuds[indice_min1], noeuds[indice_min2]);
        noeuds[indice_min1] = nouveau_parent;

        noeuds[indice_min2] = noeuds[n-1]; 
        noeuds[n-1] = NULL;
        n -= 1;
    }
    return noeuds[0];
}

void generer_codes(Node* n, char chemin[], int profondeur, char codes[256][256]){
    if(n == NULL)return;

    if(n -> gauche == NULL && n -> droite == NULL){
        chemin[profondeur]= '\0';
        strcpy(codes[n->caractere], chemin);
        return;
    }
    chemin[profondeur] ='0';
    generer_codes(n->gauche, chemin, profondeur +1, codes);

    chemin[profondeur] = '1';
    generer_codes(n->droite, chemin, profondeur +1, codes);
}

void ecrire_bit(char bit, unsigned char* octet, int* nb_bits, FILE* sortie){
    *octet = *octet << 1;
    if(bit == '1'){
        *octet = *octet | 1;
    }
    (*nb_bits)++;
    if(*nb_bits == 8){
        fputc(*octet,sortie);
        *octet = 0;
        *nb_bits =0;
    }
}

void compresser(const char* nom_entree, const char* nom_sortie, char codes[256][256]){
    unsigned char octet_en_cours = 0;
    int nb_bits = 0;
    FILE *entree = fopen(nom_entree, "rb");   // "r" = lecture, "b" = binaire
    if (entree == NULL) {
        printf("Impossible d'ouvrir le fichier\n");
        exit(1);
    }
    FILE *sortie = fopen(nom_sortie, "wb");   // "w" = ecriture
    if (sortie == NULL) {
        printf("Impossible d'ouvrir le fichier\n");
        exit(1);
    }
    int c;
    while((c =fgetc(entree)) != EOF){
        for(int j=0; codes[c][j] != '\0';j++){
                    ecrire_bit(codes[c][j], &octet_en_cours, &nb_bits,sortie);
                }
    }
    fclose(entree);
    fclose(sortie);
}

int main(void){
    printf("Travail sur fichier réel\nOn compte l'occurence des lettres:\n");
    unsigned long freq[256] = {0};
    char fichier[] = "test.txt";

    compter_frequences(fichier,freq);
    afficher_frequences(freq);
    printf("\n");

    Node *racine = construire_arbre(freq);

    afficher_arbre(racine, 0);

    char codes[256][256] = {0};
    char chemin[256];
    generer_codes(racine,chemin,0,codes);
    printf("\nCodes :\n");
    for(int i=0; i < 256;i++){
        if(codes[i][0] != '\0'){
            printf("octet %d (%c): %s\n",i, i,codes[i]);
        }
    }
    liberer_arbre(racine);
    return 0;
}
