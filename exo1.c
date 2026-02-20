#include <stdio.h>
#include <stdlib.h>



typedef struct Element {
    int valeur;
    struct Element *suivant;
} Element;

typedef struct {
    Element *sommet;*
    Element *queue;
} File;



File *initialisationFile() {
    File *f = malloc(sizeof(File));
    if (f == NULL) {
        
        exit(EXIT_FAILURE);
    }
    f->sommet = NULL;
    f->queue = NULL;
    return f;
}


void enfiler(File *f, int val) {
    Element *nouveau = (Element*)malloc(sizeof(Element));
    nouveau->valeur = val;
    nouveau->suivant = NULL;
    
    if(f->queue == NULL){
        f->sommet = nouveau;
        f->queue = nouveau;
    } else {
        f->queue->suivant = nouveau;
        f->queue = nouveau;

    }
}

int defiler(File *f){
    int val = -1;
    if(f->sommet == NULL){
        printf("la file est vide");
        return -1;
    }
    Element *toDelete = f->sommet;
    val = toDelete->valeur;
    f->sommet = f->sommet->suivant;
   
    if(f->sommet == NULL){
        f->queue = NULL;
    }
    free(toDelete);
    return val;
}

void afficherFile(File *f) {
    Element *temp = f->sommet;
    printf("File: ");
    while(temp != NULL){
        printf("%d -> ", temp->valeur);
        temp = temp->suivant;
    }
    
    printf("NULL\n");
}

int nbElementsFile(File *f) {
    int compteur = 0;
    Element *temp = f->sommet;

    while (temp != NULL) {
        compteur++;
        temp = temp->suivant;
    }

    return compteur;
}

int fileIdentique(File *f1, File *f2) {
    Element *e1 = f1->sommet;
    Element *e2 = f2->sommet;

    while (e1 != NULL && e2 != NULL) {
        if (e1->valeur != e2->valeur)
            return 0;

        e1 = e1->suivant;
        e2 = e2->suivant;
    }

    return (e1 == NULL && e2 == NULL);
}





int main() {
    File *f1 = initialisationFile();
    File *f2 = initialisationFile();
    File *f3 = initialisationFile();

    enfiler(f1, 10);
    enfiler(f1, 20);
    enfiler(f1, 30);

    afficherFile(f1);

    enfiler(f2, 5);
    enfiler(f2, 6);
    enfiler(f2, 7);

    enfiler(f3, 5);
    enfiler(f3, 6);
    enfiler(f3, 7);

    afficherFile(f2);

    if (fileIdentique(f2, f3))
        printf("Les files sont identiques\n");
    else
        printf("Les files sont differentes\n");

    printf("Nombre d'elements f1 : %d\n", nbElementsFile(f1));

    printf("Defile : %d\n", defiler(f1));
    afficherFile(f1);

    

    return 0;
}