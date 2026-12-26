#include <stdio.h>
#include <stdlib.h>
#include <sys/stat.h>     //pour parcourir dossier
#include <unistd.h>
#include <sys/types.h>
#include <string.h>
#include <dirent.h>


struct pixel {
    int R,G,B;
};

struct image {
    int L;
    int H;
    char *Nom_fichier;
    struct pixel **p; 
};

// Attribue de la memoire pour chaque pixel de l'image
void allouer (struct image *img){                                       //donne place pour chaque pixel(voir plus expl)
    int i;
    img->p = malloc(sizeof(struct pixel*)*img->H);                     //teste malloc a faire    
    for (i=0;i<img->H; i++){
        img->p[i] = malloc (sizeof(struct pixel)*img->L);
    }
}

//Lit un pixel 
void lire_pixel (struct image *img, FILE *F){
    int i,j;
    for (i=0; i < img->H; i++){
        for (j=0; j < img->L; j++){
            fscanf(F, "%d %d %d ",&img->p[i][j].R, &img->p[i][j].G, &img->p[i][j].B);
        }
    }
}

//Lit un fichier ppm 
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

//Creer tout les dossiers a partir de 1024x768 jusqu'a 4x3 
void creer_dossiers (){
    int i=1024;
    int j=768;
    char chemin[100];                          //tableau de char pour stocker chemin de la boucle
    if (access("BASE_PPM", F_OK) != 0) {
        mkdir("BASE_PPM", 0775);               //tester si ca a bien marcher avk perror
    }
    while (i >= 4){
        snprintf(chemin, sizeof(chemin), "BASE_PPM/%dx%d", i, j);      //ecrit direct ds chemin
        if (access(chemin , F_OK) != 0){
            mkdir(chemin, 0775);
        }
        i=i/2;
        j=j/2;
    }
}

void convert_image (char *nom_fichier){
    char nom[256];
    char chemin_entree[256];
    char chemin_sortie[256];       //cree chine cara vide
    char commande[1028];
    snprintf(nom, sizeof(nom), "%s", nom_fichier);          //coupe le .jpeg pour mettre ppm directe apres pour sortie
    char *point = strrchr(nom, '.');                   
    if (point != NULL) *point = '\0';                                
    snprintf(chemin_entree, sizeof(chemin_entree),"%s/%s", "IN316_LES_NOMS/IMAGES/petites", nom_fichier);     //creeation des chemins
    snprintf(chemin_sortie, sizeof(chemin_sortie), "%s/%s.ppm", "BASE_PPM", nom);
    snprintf(commande, sizeof(commande), "magick \"%s\" -compress none \"%s\"",chemin_entree, chemin_sortie);
    system(commande);          //donne au systeme commme si ds terminal 
}


void ranger_dossier(){
    struct dirent* entree;
    DIR *D = opendir("IN316_LES_NOMS/IMAGES/petites");     
    entree = readdir(D);             //lit le preimier fichier du dossier
    while (entree != NULL){
        char *ext = strrchr(entree->d_name, '.');        //convertit que les fichiers jpeg (ignore ., .. et pas une image)
        if (ext != NULL && strcmp(ext, ".jpeg") == 0 ) convert_image(entree->d_name);       
        entree = readdir(D);            // passe au fichier suivant pr boucle
    }
    closedir(D);
}


void libere_image (struct image *img){
    int i=0;
    for (i=0;i<img->H; i++){
       free(img->p[i]);
    }
    free(img->p);                              //mettre img->p a NULL pour verifier
}

void calcul_pix_43 (struct image *ancienne, struct image* nouvelle, int decal_col, int decal_li){
    int i, j;
    allouer(nouvelle);
    for (i=0; i<nouvelle->H; i++ ){
        for (j=0; j<nouvelle->L ; j++){
            nouvelle->p[i][j]=ancienne->p[i+decal_li][j+decal_col];
        }
    } 
}

struct image format_4tier (struct image *img){
    int diff = 0;
    int debut =0;                          
    struct image img_43 = *img;
    if (img->H*4 != img->L*3){
        if (img->H*4 > img->L*3){
                img_43.H = img->L *3/4;            //ajoute l'autre dimension pour nouv
                diff = img->H - img_43.H;
                debut = diff /2;
                calcul_pix_43(img, &img_43, 0,debut);}
        else {
            img_43.L = img->H *4/3;              
            diff = img->L - img_43.L;
            debut = diff / 2;
            calcul_pix_43(img,&img_43, debut, 0);  
        }
    }
    else calcul_pix_43(img, &img_43, 0,0);
    return img_43;
}

void ecrir_ppm (struct image* img, char *chemin){
    int i, j;
    FILE *fichier;
    fichier = fopen(chemin, "w");
    if (fichier == NULL) exit(1);
    fprintf(fichier,"P3\n%d %d\n255\n", img->L, img->H);
    for (i=0; i<img->H; i++){
        for (j=0; j<img->L; j++){
            fprintf(fichier, "%d %d %d ", img->p[i][j].R,img->p[i][j].G,img->p[i][j].B );
        }
    }
    fclose(fichier);
}

struct image dim_1024x768 (struct image *img) {
    int i,j,x,y,sommeR,sommeG,sommeB,debut_zone2c,debut_zone2l,debut_zonec,debut_zonel;
    struct image nouvelle = *img;
    nouvelle.L=1024;
    nouvelle.H=768;
    allouer(&nouvelle);
    for (i=0; i<nouvelle.H; i++){
        for (j=0; j<nouvelle.L;j++){
            sommeB=sommeG=sommeR=0;
            debut_zonel= i* img->H /nouvelle.H;
            debut_zonec= j* img->L /nouvelle.L;
            debut_zone2l=(i+1)*img->H /nouvelle.H;
            debut_zone2c=(j+1)*img->L /nouvelle.L;
            for (x=debut_zonel; x<debut_zone2l; x++){
                for (y=debut_zonec; y< debut_zone2c;y++){
                    sommeR+=img->p[x][y].R;
                    sommeG+=img->p[x][y].G;
                    sommeB+=img->p[x][y].B;
                }
            }
            taille= (debut_zone2l -debut_zonel) * (debut_zone2c -debut_zonec);
            nouvelle.p[i][j].R=sommeR/taille;
            nouvelle.p[i][j].G=sommeG/taille;
            nouvelle.p[i][j].B=sommeB/taille;
        }
    }
    return nouvelle;
}
/*struct image* Redimension (struct image* img, int H, int L){
    return img;
}



void traitement_image (struct image *img, char *chemin) {
    fichier1 = format_4tier(img);
    free(img);
    ecrir_ppm(fichier1, chemin);
    fichier2 = Redimension(fichier);
    free(fichier1);
    ecrir_ppm(fichier2);
}

void traitement_dossier () {
    struct dirent* nom;
    char chemin [256];
    struct image image_lu;
    DIR *D = opendir("BASE_PPM");
    nom = readdir(D);
    while (nom != NULL){
        char *ext = strrchr(nom->d_name, '.');        //convertit que les fichiers jpeg (ignore ., .. et pas une image)
        if (ext != NULL && strcmp(ext, ".pppm") == 0 ) {
            snprintf(chemin, sizeof(chemin), "%s/%s", "BASE_PPM", nom->d_name);
            image_lu = lire_fichier(chemin);
            traitement_image(&image_lu, chemin);
        } 
        nom=readdir(D);
    }
    closedir(D);
}*/
 

int main (){
    return 0;
}