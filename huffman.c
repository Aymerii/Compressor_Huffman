#include <stdio.h>
#include <stdlib.h>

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

    Node* parent = creer_noeud(0,g->frequence + d->frequence);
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

int main(void){
    Node* A = creer_noeud('A',5);
    Node* B = creer_noeud('B',2);
    Node* C = creer_noeud('C',1);

    Node* p_BC = creer_parent(B,C);
    Node* p_ABC = creer_parent(A,p_BC);
    afficher_arbre(p_ABC,0);
    liberer_arbre(p_ABC);
    printf("\n\n\n");

    printf("Travail sur fichier réel\nOn compte l'occurence des lettres:\n");
    unsigned long freq[256] = {0};   // 256 cases, toutes à 0
    char fichier[] = "test.txt";
    compter_frequences(fichier,freq);
    afficher_frequences(freq);

    
    
    return 0;
}