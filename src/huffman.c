#include <stdlib.h>
#include <stdint.h>
#include <string.h>

#include "../include/huffman.h"
#include "../include/bitstream.h"

// Crée un nouveau noeud vide
huffman_noeud_t *creation_noeud() {
    huffman_noeud_t *noeud = malloc(sizeof(huffman_noeud_t));
    noeud->est_feuille = 0;
    noeud->symbole = 0;
    noeud->gauche = NULL;
    noeud->droite = NULL;
    return noeud;
}


void inserer_code(huffman_noeud_t *racine, uint8_t code, uint8_t longueur, uint8_t symbole) {
    huffman_noeud_t *noeud = racine;

    for(uint8_t i = longueur - 1; i >= 0; i--) {  // Parcourt les bits du code
        uint8_t bit = (code >> i) & 1;            // Extrait le bit i 
        if(bit == 0) {
            if(!noeud->gauche) { noeud->gauche = creation_noeud(); }  // Crée noeud gauche si vide
            noeud = noeud->gauche;
        } else {
            if(!noeud->droite) { noeud->droite = creation_noeud(); }  // Crée noeud droite si vide
            noeud = noeud->droite;
        }
    }

    noeud->est_feuille = 1;     // Marque comme feuille
    noeud->symbole = symbole;    // Associe le symbole au noeud
}


huffman_noeud_t *construire_arbre_huffman(uint8_t nb_symboles[16], uint8_t symboles[256]) {
    huffman_noeud_t *racine = creation_noeud();
    uint8_t symbole_index = 0;
    uint8_t code = 0;

    for(uint8_t longueur = 1; longueur <= 16; longueur++) {        // Pour chaque longueur de code
        uint8_t comte = nb_symboles[longueur - 1];                 // Nombre de symboles de cette longueur

        for(uint8_t i = 0; i < comte; i++) {                        // Insère chaque symbole
            uint8_t symbole = symboles[symbole_index];
            inserer_code(racine, code, longueur, symbole);         // Ajoute le code dans l’arbre
            code++;                                                // Passe au code suivant
            symbole_index++;
        }

        code <<= 1;                                                // Double la taille des codes pour la prochaine longueur
    }
    return racine;
}


uint8_t decodage_huffman(Datastream *stream, huffman_noeud_t *racine) {
    huffman_noeud_t *noeud = racine;

    while(noeud && !noeud->est_feuille) {
        uint8_t bit = lire_bit_data(stream);                  // Lit un bit
        if(bit == -1) {
            return -1;                                   // Erreur de lecture
        }

        noeud = (bit == 0) ? noeud->gauche : noeud->droite; // Avance dans l’arbre
    }

    if(noeud && noeud->est_feuille) {
        return noeud->symbole;                          // Retourne le symbole trouvé
    }

    return -1;  // Erreur (aucune feuille atteinte)
}


uint8_t decodage_dc(Datastream *stream, huffman_noeud_t *racine, int16_t dc_prec) {
    uint8_t magnitude = decodage_huffman(stream, racine);   // Lit la magnitude

    if(magnitude == -1) return -1;

    if(magnitude == 0) return dc_prec;                      // Cas spécial : même valeur que le précédent

    uint8_t bits = lire_n_bits_data(stream, magnitude);          // Lit les bits
    if(bits == -1) return -1;

    int16_t valeur_dc;
    uint8_t msb = (bits >> (magnitude - 1)) & 1;             // Extrait le MSB

    if(msb == 0){
        valeur_dc = bits - (1 << magnitude) + 1;             // Négatif
    } else {
        valeur_dc = bits;                                    // Positif
    }

    return dc_prec + valeur_dc;                              // Ajoute au précédent
}


uint8_t decodage_ac(Datastream *stream, huffman_noeud_t *racine, int16_t bloc[64]) {
    uint8_t k = 1;  // la position dans le bloc

    while(k < 64) {
        uint8_t symbole = decodage_huffman(stream, racine);   // Lit un symbole RLE

        if(symbole == -1) return -1;

        if(symbole == 0x00) break;         // End Of Block (EOB)
        if(symbole == 0xF0) {              // ZRL : saut de 16 zéros
            k += 16;
            continue;
        }

        uint8_t rle = symbole >> 4;         // Nombres de zéros à sauter
        uint8_t magnitude = symbole & 0x0F; // Magnitude du coefficient

        k += rle;                          // Avance de rle zéros

        uint8_t bits = lire_n_bits_data(stream, magnitude);  // Lit les bits du coefficient

        if(bits == -1) return -1;

        int16_t valeur_ac;
        uint8_t msb = (bits >> (magnitude - 1)) & 1;     // Vérifie le signe

        if(msb == 0){
            valeur_ac = bits - (1 << magnitude) + 1;     // Valeur négative
        } else {
            valeur_ac = bits;                            // Valeur positive
        }

        if(k < 64) {
            bloc[k] = valeur_ac;                         // Place la valeur dans le bloc
            k++;
        }
    }

    return 0;  // Succès
}
