#include <stdio.h>
#include <stdlib.h>


void dossier_base (){
    
}



int main (){
    return 0;
}


struct pixel {
    int R,G,B;
};

struct image {
    int L;
    int H;
    char *Nom_fichier;
    struct pixel **p; 
};


void allouer (struct image *img){
    int i;
    img->p = malloc(sizeof(struct pixel*)*img->H);
    for (i=0;i<img->H; i++){
        img->p[i] = malloc (sizeof(struct pixel)*img->L);
    }
}

void lire_pixel (struct image *img, FILE *F){
    int i,j;
    for (i=0; i < img->H; i++){
        for (j=0; j < img->L; j++){
            fscanf(F, "%d %d %d ",&img->p[i][j].R, &img->p[i][j].G, &img->p[i][j].B);
        }
    }
}

struct image lire_fichier (char *nom){
    int max;
    struct image img;
    FILE *F;
    F= fopen(nom,"r");                             //voir si marche 
    if (F == NULL){exit(3);}
    char c[3];
    fscanf(F,"%2s",c);
    if (strcmp(c,"P3")!=0) {exit (2);}         
    fscanf(F, "%d %d", &img.L, &img.H);
    fscanf(F, "%d", &max);   
    allouer(&img);                       // passer tt l'entete mm si utilise pas max 
    lire_pixel(&img, F);
    fclose(F);
    return img;
}