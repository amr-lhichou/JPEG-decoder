#include <stdio.h>
#include <stdlib.h>
#include <stdint.h>
#include <string.h>
#include <stdbool.h>
#include "../include/lecteur_jpeg.h"
#include "../include/bitstream.h"

void init_jpeg(jpeg_image_t *img){
    img->largeur = 0;
    img->longueur = 0;
    img->nb_composantes = 0;
    img->spectre = 0;
    img->data = malloc(sizeof(Data));
}

jpeg_image_t* decode_jpeg(Bitstream *f){
    jpeg_image_t *img = malloc(sizeof(jpeg_image_t));
    init_jpeg(img);
    uint8_t oct_actuel;
    do{
        oct_actuel = lire_octet(f);
        if (oct_actuel == 0xff){
            oct_actuel = lire_octet(f);
            switch (oct_actuel){
                case SOI:
                    break;
                case APP0:
                    printf("\n");
                    printf("----- Section APP0 -----\n");
                    traiter_APP0(f);
                    printf("---- APP0 : Success ----\n");
                    printf("\n");
                    break;
                case COM:
                    printf("\n");
                    printf("----- Section COM -----\n");
                    traiter_COM(f);
                    printf("---- COM : Success ----\n");
                    printf("\n");
                    break;
                case DQT:
                    printf("\n");
                    printf("----- Section DQT -----\n");
                    traiter_DQT(f, img);
                    printf("---- DQT : Success ----\n");
                    printf("\n");
                    break;
                case SOF0:
                    printf("\n");
                    printf("----- Section SOF0 -----\n");
                    traiter_SOF0(f, img);
                    printf("---- SOF0 : Success ----\n");
                    printf("\n");
                    break;
                case DHT:
                    printf("\n");
                    printf("----- Section DHT -----\n");
                    traiter_DHT(f, img);
                    printf("---- DHT : Success ----\n");
                    printf("\n");
                    break;
                case SOS:
                    printf("\n");
                    printf("----- Section SOS -----\n");
                    traiter_SOS(f, img);
                    printf("---- SOS : Success ----\n");
                    printf("\n");
                    break;
                default:
                    break;
            }
        }
    } while (!feof(f->ptr));
    return img;
}

void traiter_APP0(Bitstream *f){
    size_t taille = lire_2_octets(f);
    taille = taille - 2; // on enleve la partie concerant la taille de la section
    if (taille < 5){
        fermer_bitstream(f);
        printf("Erreur: Taille de la section APP0 plus petite que 5.\n");
        exit(1);
    }
    // verification de 'JFIF'
    char jfif_str[5];
    for (int i = 0; i < 5; i++){
        jfif_str[i] = lire_octet(f);
        taille--;
    }
    if (strcmp(jfif_str, "JFIF") != 0){
        fermer_bitstream(f);
        printf("Erreur lors de la lecture de 'JFIF' dans la section APP0.\n");
        exit(1);
    }

    // verification de la version, doit etre 1.1
    if (lire_octet(f) != 0x01){
        fermer_bitstream(f);
        printf("Erreur: Version differente que 1.1 de JFIF (APP0).\n");
        exit(1);
    }
    taille--;
    if (lire_octet(f) != 0x01)
    {
        fermer_bitstream(f);
        printf("Erreur: Version differente que 1.1 de JFIF (APP0).\n");
        exit(1);
    }
    taille--;

    // on passe par les autres octets de la section
    while (taille > 0){
        lire_octet(f);
        taille--;
    }

    return;
}

void traiter_COM(Bitstream *f){
    size_t taille = lire_2_octets(f);
    taille = taille - 2;
    char commentaire[taille];
    for (size_t i = 0; i < taille; i++){
        commentaire[i] = lire_octet(f);
    }
    printf("Commentaire: %s\n", commentaire);
    return;
}

void traiter_SOF0(Bitstream *f, jpeg_image_t *img){
    size_t taille = lire_2_octets(f);
    taille = taille - 2;

    // verification de la precision
    if (lire_octet(f) != 0x08){
        fermer_bitstream(f);
        printf("Erreur: Precision differente que 8 bits (SOF0).\n");
        exit(1);
    }
    taille--;

    // longueur
    img->longueur = lire_2_octets(f);
    taille = taille - 2;
    // largeur
    img->largeur = lire_2_octets(f);
    taille = taille - 2;
    printf("Taille d'image: %ux%u\n", img->largeur, img->longueur);
    // nb composantes
    img->nb_composantes = lire_octet(f);
    taille--;
    printf("Nb composante: %u\n", img->nb_composantes);
    // lire infos des composantes
    for (uint8_t i = 0; i < img->nb_composantes;i++){
        img->composantes[i].iC = lire_octet(f);
        img->composantes[i].h = lire_n_bits(f, 4);
        img->composantes[i].v = lire_n_bits(f, 4);
        img->composantes[i].iQ = lire_octet(f);
        printf("- Composante numero %u:\n", i);
        printf("> iC = %u\n", img->composantes[i].iC);
        printf("> h = %u\n", img->composantes[i].h);
        printf("> v = %u\n", img->composantes[i].v);
        printf("> iQ = %u\n", img->composantes[i].iQ);
        taille = taille - 3;
    }
    if (taille != 0){
        printf("Erreur dans la taille de la section SOF0.\n");
        fermer_bitstream(f);
        exit(1);
    }
    return;
}

void traiter_DQT(Bitstream *f, jpeg_image_t *img){
    size_t taille = lire_2_octets(f);
    taille = taille - 2;
    uint8_t nb_tables = (uint8_t)(taille / 64); // on travaille avec des tables de precision 8 bits
    printf("Nb tables quant: %u\n", nb_tables);
    uint8_t indice_table;
    for (size_t i = 0; i < nb_tables; i++)
    {
        if (lire_n_bits(f, 4) != 0)
            {
                printf("Erreur: Precision des tables de quantification est different que 8 (DQT).\n");
                fermer_bitstream(f);
                exit(1);
            }
        indice_table = lire_n_bits(f, 4);
        img->quant_tables[indice_table].definie = true;
        printf("Table d'incdice %u: ", indice_table);
        for (uint8_t j = 0; j < 64; j++)
        {
            img->quant_tables[indice_table].vals[j] = lire_octet(f);
            printf("%u ", img->quant_tables[indice_table].vals[j]);
        }
        printf("\n");
    }

    return;
}

void traiter_DHT(Bitstream *f, jpeg_image_t *img){
    size_t taille = lire_2_octets(f);
    taille = taille - 2;
    // lecture des indices
    uint8_t comp = lire_n_bits(f, 4);
    uint8_t indice = lire_n_bits(f, 4);
    printf("Comp: %u, Indice: %u\n", comp, indice);
    // lecture de nombres des longueurs
    uint8_t octet_courant;
    printf("Longueurs: ");
    for (size_t i = 0; i < 16; i++){
        octet_courant = lire_octet(f);
        img->huffman_tables[comp][indice].num_codes[i] = octet_courant;
        if (octet_courant != 0){
            img->huffman_tables[comp][indice].nb_symbs = img->huffman_tables[comp][indice].nb_symbs + octet_courant;
        }
        printf("%u ", octet_courant);
    }
    printf("\n");
    printf("Nb symboles: %d\n", img->huffman_tables[comp][indice].nb_symbs);
    // lecture des symboles
    printf("Symboles: ");
    for (uint32_t i = 0; i < img->huffman_tables[comp][indice].nb_symbs; i++)
    {
        octet_courant = lire_octet(f);
        img->huffman_tables[comp][indice].symboles[i] = octet_courant;
        printf("%x ", octet_courant);
    }
    printf("\n");
}

void afficher_donnees(Data* data){
    Cellule_t *cel = data->tete;
    printf("Données: ");
    while (cel != NULL)
    {
        printf("%x ", cel->val);
        cel = cel->suiv;
    }
    printf("\n");
}


void traiter_SOS(Bitstream *f, jpeg_image_t *img){
    size_t taille = lire_2_octets(f);
    taille = taille - 2;

    uint8_t nb_composantes = lire_octet(f);
    printf("Nb composantes: %u\n", nb_composantes);

    for (size_t i = 0; i < nb_composantes; i++){
        uint8_t id_comp = lire_octet(f);
        img->composantes[id_comp - 1].tableH_DC = lire_n_bits(f, 4);
        img->composantes[id_comp - 1].tableH_AC = lire_n_bits(f, 4);
        printf("Id comp: %u, DC/AC: %u%u\n",id_comp, img->composantes[id_comp - 1].tableH_DC, img->composantes[id_comp - 1].tableH_AC);
    }

    lire_octet(f); // on lit le 00 avant le spectre (toujours 0 en mode baseline)
    img->spectre = lire_octet(f); // souvent 0x3F (63)
    printf("Spectre: %u\n", img->spectre);
    lire_octet(f); // l'octet d'approximation (en mode sequentielle c'est egale a 00)

    // lecture de données
    lire_donnees(f, img->data);
    afficher_donnees(img->data);
    return;
}

Cellule_t *creer_cellule(uint8_t val){
    Cellule_t *nouv_cel = malloc(sizeof(Cellule_t));
    nouv_cel->val = val;
    nouv_cel->suiv = NULL;
    return nouv_cel;
}

void init_data(Data *l){
    if (l == NULL)
        return;
    l->tete = NULL;
    l->queue = NULL;
    return;
}

void ajout_en_tete(Data *l, uint8_t val){
    if (l == NULL)
        return;
    if (l->tete == NULL){
        l->tete = creer_cellule(val);
        l->queue = l->tete;
        return;
    }
    Cellule_t *cel = creer_cellule(val);
    cel->suiv = l->tete;
    l->tete = cel;
    return;
}

void ajout_en_queue(Data *l, uint8_t val){
    if (l == NULL)
        return;
    if (l->queue == NULL){
        // queue est NULL donc pas de tete aussi
        l->queue = creer_cellule(val);
        l->tete = l->queue;
        return;
    }
    Cellule_t *cel = creer_cellule(val);
    l->queue->suiv = cel;
    l->queue = cel;
    return;
}

// void supprime_queue(Data *l){
//     if (l == NULL)
//         return;
//     if (l->queue == NULL)
//     {
//         // Rien à faire
//         return;
//     }
//     Cellule_t *cel = l->tete;
//     if (cel->suiv == NULL){
//         l->queue = NULL;
//         l->tete = NULL;
//         free(cel);
//         return;
//     }
//     while (cel->suiv != l->queue){
//         cel = cel->suiv;
//     }
//     l->queue = cel;
//     cel = cel->suiv;
//     free(cel);
//     l->queue->suiv = NULL;
// }

void lire_donnees(Bitstream *f, Data *data){
    uint8_t octet_courant;
    bool fin = false;
    do
    {
        octet_courant = lire_octet(f);
        if (octet_courant == 0xFF){
            octet_courant = lire_octet(f);
            if (octet_courant == EOI){ // end of image
                fin = true;
            }
            else{ // sinon alors il existe un stuff byte apres et on l'ajoute pas en tous cas
                ajout_en_queue(data, 0xFF);
            }
            
        } else{
            ajout_en_queue(data, octet_courant);
        }
    } while (!fin);
}

