#ifndef LECTEUR_JPEG_H_
#define LECTEUR_JPEG_H_

#include <stdio.h>
#include <stdlib.h>
#include <stdint.h>
#include <string.h>
#include <stdbool.h>
#include "bitstream.h"
#include "dequantification.h"

#define MAX_HUFFMAN_SYMBOLES 256

extern bool verbose;

enum
{
    SOI = 0xD8,
    EOI = 0xD9,
    APP0 = 0xE0,
    COM = 0xFE,
    DQT = 0xDB,
    SOF0 = 0xC0,
    DHT = 0xC4,
    SOS = 0xDA,
    DRI = 0xDD,
    STUFF_BYTE = 0x00,
};

/* 
* Une cellule qui contient un octet et un pointeur vers la cellule suivante
*/
struct Cellule
{
    uint8_t val;
    struct Cellule *suiv;
};

typedef struct Cellule Cellule_t;

/* 
* Une liste chainée qui contient les donnees compresses
* On a choisi ce type de structure comme il y'a pas une contrainte de taille sur ce type
*/
typedef struct {
    Cellule_t *tete;
    Cellule_t *queue; // pour ajouter les données avec en temps constant
} Data;

typedef struct {
    uint8_t iC;
    uint8_t iQ;
    uint8_t h, v;
    uint8_t tableH_DC; // table huffman DC a utiliser
    uint8_t tableH_AC; // table huffman AC a utiliser
} composante_t;

typedef struct {
    uint8_t num_codes[16]; // liste de nombres des symboles de longueur i (0 < i < 16)
    int8_t symboles[MAX_HUFFMAN_SYMBOLES]; // les symboles associés
    uint8_t nb_symbs; // nb de symboles
} huffman_table_t;

typedef struct
{
    uint32_t largeur, longueur;
    uint32_t nb_composantes; 
    composante_t composantes[3];
    quant_table_t quant_tables[4];
    huffman_table_t huffman_tables[2][2];
    uint8_t spectre; // spectre des blocs (normalement doit etre de 64 bits)
    Data *data; // les donnees compressees
} jpeg_image_t;

/*
 * Fonction: init_jpeg
 * Spec: Initialiser les champs de la structure jpeg_image_t à des valeurs par défaut
 *
 * @img: Pointeur vers la structure jpeg_image_t à initialiser
 *
 * @return: Rien
 *
 * Cette fonction met tous les pointeurs internes à NULL et les champs numériques à 0
 * pour garantir un état propre avant le décodage du JPEG.
 */
void init_jpeg(jpeg_image_t *img);

/* 
* Fonction: lecteur_jpeg
* Spec: extraction de données du fichier JPEG
* 
* @f: Bitstream du fichier JPEG
*
* @return: une structure contenant tous les infos du JPEG
*/
jpeg_image_t* decode_jpeg(Bitstream *f);

/*
 * Fonction: traiter_APP0
 * Spec: Traite la section APP0 de l'image
 * 
 * @f: Le bitstream
 * 
 * @return: Rien
 */
void traiter_APP0(Bitstream *f);

/*
 * Fonction: traiter_COM
 * Spec: Traite la section COM de l'image (nous on l'ignore)
 * 
 * @f: Le bitstream
 * 
 * @return: Rien
 */
void traiter_COM(Bitstream *f);

/*
 * Fonction: traiter_SOF0
 * Spec: Traite la section SOF0 de l'image et ajoute les informations en relation avec cette section a img
 * 
 * @f: Le bitstream
 * @img: la structure contenant les infos du JPEG
 * 
 * @return: Rien
 */
void traiter_SOF0(Bitstream *f, jpeg_image_t *img);

/*
 * Fonction: traiter_DQT
 * Spec: Traite la section DQT de l'image et ajoute les informations en relation avec cette section a img
 * 
 * @f: Le bitstream
 * @img: la structure contenant les infos du JPEG
 * 
 * @return: Rien
 */
void traiter_DQT(Bitstream *f, jpeg_image_t *img);

/*
 * Fonction: traiter_SHT
 * Spec: Traite la section DHT de l'image et ajoute les informations en relation avec cette section a img
 * 
 * @f: Le bitstream
 * @img: la structure contenant les infos du JPEG
 * 
 * @return: Rien
 */
void traiter_DHT(Bitstream *f, jpeg_image_t *img);

/*
 * Fonction: traiter_SOS
 * Spec: Traite la section SOS de l'image et ajoute les informations en relation avec cette section a img
 * 
 * @f: Le bitstream
 * @img: la structure contenant les infos du JPEG
 * 
 * @return: Rien
 */
void traiter_SOS(Bitstream *f, jpeg_image_t *img);

/*
 * Fonction: lire_donnees
 * Spec: Lire les données compressées
 *
 * @f: Le bitstream
 * @data: une liste chainée contenant les données
 *
 * @return: Rien
 */
void lire_donnees(Bitstream *f, Data *data);

/*
 * Fonction: creer_cellule
 * Spec: Créer une nouvelle cellule contenant une valeur
 *
 * @val: La valeur à stocker dans la cellule (uint8_t)
 *
 * @return: Un pointeur vers la cellule nouvellement créée (Cellule_t*)
 */
Cellule_t* creer_cellule(uint8_t val);

/*
 * Fonction: init_data
 * Spec: Initialiser la structure de données pour contenir les blocs décodés
 *
 * @l: Pointeur vers la structure Data à initialiser
 *
 * @return: Rien
 */
void init_data(Data *l);

/*
 * Fonction: ajout_en_tete
 * Spec: Ajouter un bloc de données au début de la liste
 *
 * @l: Pointeur vers la liste chaînée Data
 * @val: Valeur à ajouter
 *
 * @return: Rien
 */
void ajout_en_tete(Data *l, uint8_t val);

/*
 * Fonction: ajout_en_queue
 * Spec: Ajouter un bloc de données à la fin de la liste
 *
 * @l: Pointeur vers la liste chaînée Data
 * @val: Valeur à ajouter
 *
 * @return: Rien
 */
void ajout_en_queue(Data *l, uint8_t val);

void liberer_memoire_data(Data *data);

void liberer_memoire_image(jpeg_image_t *img);

#endif