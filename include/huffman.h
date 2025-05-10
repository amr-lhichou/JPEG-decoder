#ifndef HUFFMAN_H_
#define HUFFMAN_H_

#include <stdint.h>
#include "bitstream.h"
#include "datastream.h"

#define MAX_HUFFMAN_SYMBOLES 256

// Structure représentant un nœud dans l'arbre de Huffman
typedef struct huffman_noeud {
    uint8_t est_feuille;             // 1 si le nœud est une feuille
    uint8_t symbole;                 // symbole (valide si est_feuille == 1)
    struct huffman_noeud *gauche;   // sous-arbre gauche (bit = 0)
    struct huffman_noeud *droite;   // sous-arbre droit (bit = 1)
} huffman_noeud_t;

typedef struct {
    uint8_t num_codes[16]; // liste de nombres des symboles de longueur i (0 < i < 16)
    uint8_t symboles[MAX_HUFFMAN_SYMBOLES]; // les symboles associés
    uint32_t nb_symbs; // nb de symboles
} huffman_table_t;

/**
 * Crée un nœud vide de l'arbre Huffman.
 *
 * @return un pointeur vers un nouveau huffman_noeud_t initialisé.
 */
huffman_noeud_t *creation_noeud();

/**
 * Insère un symbole dans l'arbre de Huffman à la position donnée par son code binaire.
 *
 * @param racine   Racine de l'arbre
 * @param code     Code binaire du symbole (ex: 0b101)
 * @param longueur Longueur du code binaire
 * @param symbole  Symbole à insérer
 */
void inserer_code(huffman_noeud_t *racine, uint8_t code, uint8_t longueur, uint8_t symbole);

/**
 * Construit l'arbre de Huffman à partir de la table JPEG (nb de symboles par longueur et la liste des symboles).
 *
 * @param nb_symboles Tableau de 16 éléments, chaque élément donne le nombre de symboles de longueur i+1.
 * @param symboles    Tableau contenant tous les symboles dans l'ordre.
 * @return la racine de l'arbre de Huffman construit.
 */
huffman_noeud_t *construire_arbre_huffman(uint8_t nb_symboles[16], uint8_t symboles[256]);

/**
 * Décode un symbole à partir d’un arbre de Huffman.
 *
 * @param stream Pointeur vers le bitstream
 * @param racine Racine de l’arbre de Huffman
 * @return Le symbole décodé, ou -1 en cas d'erreur.
 */
int8_t decodage_huffman(Datastream *stream, huffman_noeud_t *racine);

/**
 * Décode le coefficient DC à partir du flux binaire et de l’arbre Huffman.
 *
 * @param stream     Flux binaire
 * @param racine     Arbre de Huffman (DC)
 * @param dc_prec    Coefficient DC précédent
 * @return Le nouveau coefficient DC ou -1 en cas d'erreur
 */
int16_t decodage_dc(Datastream *stream, huffman_noeud_t *racine, int16_t dc_prec);

/**
 * Décode les coefficients AC d’un bloc à partir du flux binaire et de l’arbre Huffman.
 *
 * @param stream  Flux binaire
 * @param racine  Arbre de Huffman (AC)
 * @param block   Tableau de 64 coefficients à remplir (doit déjà contenir DC en [0])
 * @return 0 si tout va bien, -1 en cas d'erreur.
 */
int decodage_ac(Datastream *stream, huffman_noeud_t *racine, int16_t block[64]);

#endif // HUFFMAN_H_