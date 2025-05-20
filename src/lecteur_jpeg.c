#include <stdio.h>
#include <stdlib.h>
#include <stdint.h>
#include <string.h>
#include <stdbool.h>
#include "../include/lecteur_jpeg.h"
#include "../include/bitstream.h"
#include "../include/datastream.h"

bool verbose = false;

void init_jpeg(jpeg_image_t *img){
    img->largeur = 0;
    img->longueur = 0;
    img->nb_composantes = 0;
    img->spectre = 0;
    img->data = malloc(sizeof(Data));
    img->data->tete = NULL;
    img->data->queue = NULL;
    for (int i = 0; i < 2; i++) {
        for (int j = 0; j < 2; j++) { 
            img->huffman_tables[i][j].nb_symbs = 0;
        }
    }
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
                    if (verbose)
                        printf("[SOI]\tmarker found\n");
                    break;
                case APP0:
                    if (verbose){
                        printf("[APP0] ");
                    }
                    traiter_APP0(f);
                    break;
                case COM:
                    if (verbose)
                        printf("[COM]");
                    traiter_COM(f);
                    break;
                case DQT:
                    if (verbose)
                        printf("[DQT]");
                    traiter_DQT(f, img);
                    break;
                case SOF0:
                    if (verbose)
                        printf("[SOF0]");
                    traiter_SOF0(f, img);
                    break;
                case DHT:
                    if (verbose)
                        printf("[DHT]");
                    traiter_DHT(f, img);
                    break;
                case SOS:
                    if (verbose)
                        printf("[SOS]");
                    traiter_SOS(f, img);
                    break;
                default:
                    break;
            }
        }
    } while (!feof(f->ptr));
    if (verbose){
        printf("bitstream empty\n");
    }
    return img;
}

void traiter_APP0(Bitstream *f){
    size_t taille = lire_2_octets(f);
    if (verbose){
        printf("\tlength %lu bytes\n", taille);
    }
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
    if (verbose) printf("\tJFIF application\n");

    if (verbose) printf("\tother parameters ignored (%lu bytes).\n", taille);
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
    if (verbose){
        printf("\tlength %lu bytes\n", taille);
    }
    taille = taille - 2;
    char commentaire[taille];
    for (size_t i = 0; i < taille; i++){
        commentaire[i] = lire_octet(f);
    }
    if (verbose)
        printf("\tComment found: \"%s\"\n", commentaire);
    return;
}

void traiter_SOF0(Bitstream *f, jpeg_image_t *img){
    size_t taille = lire_2_octets(f);
    if (verbose){
        printf("\tlength %lu bytes\n", taille);
    }
    taille = taille - 2;
    // verification de la precision
    if (lire_octet(f) != 0x08){
        fermer_bitstream(f);
        printf("Erreur: Precision differente que 8 bits (SOF0).\n");
        exit(1);
    }
    if (verbose)
        printf("\tsample precision 8\n");
    taille--;

    // longueur
    img->longueur = lire_2_octets(f);
    taille = taille - 2;
    // largeur
    img->largeur = lire_2_octets(f);
    taille = taille - 2;
    // nb composantes
    img->nb_composantes = lire_octet(f);
    taille--;
    if (verbose) {
        printf("\timage height %u\n", img->longueur);
        printf("\timage width %u\n", img->largeur);
        printf("\tnb of component  %u\n", img->nb_composantes);
    }
    // lire infos des composantes
    for (uint8_t i = 0; i < img->nb_composantes;i++){
        img->composantes[i].iC = lire_octet(f);
        img->composantes[i].h = lire_n_bits(f, 4);
        img->composantes[i].v = lire_n_bits(f, 4);
        img->composantes[i].iQ = lire_octet(f);
        if (verbose){
            if (i == 0)
                printf("\tComponent Y\n");
            else if (i == 1)
                printf("\tComponent Cb\n");
            else
                printf("\tComponent Cr\n");
            printf("\t\tid %u\n", img->composantes[i].iC);
            printf("\t\tsampling factors (hxv) %ux%u\n", img->composantes[i].h, img->composantes[i].v);
            printf("\t\tquantization table index %u\n", img->composantes[i].iQ);
        }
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
    if (verbose){
        printf("\tlength %lu bytes\n", taille);
    }
    taille = taille - 2;
    uint8_t nb_tables = (uint8_t)(taille / 64); // on travaille avec des tables de precision 8 bits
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
        if (verbose) {
            printf("\t\tquantization table index %u\n", indice_table);
            printf("\t\tquantization precision 8 bits\n");
            printf("\t\tquantization table read (64 bytes)\n");
        }
        for (uint8_t j = 0; j < 64; j++)
        {
            img->quant_tables[indice_table].vals[j] = lire_octet(f);
        }
    }

    return;
}

void traiter_DHT(Bitstream *f, jpeg_image_t *img){
    size_t taille = lire_2_octets(f);
    if (verbose){
        printf("\tlength %lu bytes\n", taille);
    }
    taille = taille - 2;
    // lecture des indices
    uint8_t comp = lire_n_bits(f, 4);
    uint8_t indice = lire_n_bits(f, 4);
    // lecture de nombres des longueurs
    uint8_t octet_courant;
    if (verbose){
        if (comp == 0)
            printf("\t\tHuffman table type DC\n");
        else
            printf("\t\tHuffman table type AC\n");
        printf("\t\tHuffman table index %u\n", indice);
    }
    for (size_t i = 0; i < 16; i++){
        octet_courant = lire_octet(f);
        img->huffman_tables[comp][indice].num_codes[i] = octet_courant;
        if (octet_courant != 0){
            img->huffman_tables[comp][indice].nb_symbs = img->huffman_tables[comp][indice].nb_symbs + octet_courant;
        }
    }
    if (verbose)
        printf("\t\ttotal nb of huffman symbols %u\n", img->huffman_tables[comp][indice].nb_symbs);
    // lecture des symboles
    for (uint8_t i = 0; i < img->huffman_tables[comp][indice].nb_symbs; i++)
    {
        octet_courant = lire_octet(f);
        img->huffman_tables[comp][indice].symboles[i] = octet_courant;
    }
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
    if (verbose){
        printf("\tlength %lu bytes\n", taille);
    }
    taille = taille - 2;

    uint8_t nb_composantes = lire_octet(f);
    if (verbose)
        printf("\tnb of components in scan %u\n", nb_composantes);

    for (size_t i = 0; i < nb_composantes; i++){
        uint8_t id_comp = lire_octet(f);
        img->composantes[id_comp - 1].tableH_DC = lire_n_bits(f, 4);
        img->composantes[id_comp - 1].tableH_AC = lire_n_bits(f, 4);
        if (verbose){
            printf("\tscan component index %lu\n", i);
            printf("\t\tassociated to component of id %u (frame index %lu)\n", id_comp, i);
            printf("\t\tassociated to DC Huffman table of index %u\n", img->composantes[id_comp - 1].tableH_DC);
            printf("\t\tassociated to AC Huffman table of index %u\n", img->composantes[id_comp - 1].tableH_AC);
        }
    }

    lire_octet(f); // on lit le 00 avant le spectre (toujours 0 en mode baseline)
    img->spectre = lire_octet(f); // souvent 0x3F (63)
    lire_octet(f); // l'octet d'approximation (en mode sequentielle c'est egale a 00)

    if (verbose){
        printf("\tother parameters ignored (3 bytes)\n");
        printf("\tEnd of Scan Header (SOS)\n\n");
        printf("... (image decompression) ...\n");
    }
    // lecture de données
    lire_donnees(f, img->data);
    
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

void lire_donnees(Bitstream *f, Data *data){
    uint8_t octet_courant;
    bool fin = false;
    do
    {
        octet_courant = lire_octet(f);
        if (octet_courant == 0xFF){
            octet_courant = lire_octet(f);
            if (octet_courant == EOI){ // end of image
                if (verbose)
                    printf("... Done\n");
                fin = true;
            }
            else{ // sinon alors il existe un stuff byte apres et on l'ajoute pas en tous cas
                ajout_en_queue(data, 0xFF);
            }
            
        } else{
            ajout_en_queue(data, octet_courant);
        }
    } while (!fin);
    if (verbose)
        printf("[EOI]\tmarker found\n");
}

void liberer_memoire_data(Data *data){
    if (data == NULL) {
        return; // rien a liberer
    }
    
    Cellule_t *cel = data->tete;
    Cellule_t *cel_suiv;
    
    while (cel != NULL){
        cel_suiv = cel->suiv;
        free(cel);
        cel = cel_suiv;
    }
    
    free(data);
}

void liberer_memoire_image(jpeg_image_t *img){
    liberer_memoire_data(img->data);
    free(img);
}
