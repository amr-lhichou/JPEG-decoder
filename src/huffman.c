#include <stdlib.h>
#include <stdint.h>
#include <string.h>

#include "../include/huffman.h"
#include "../include/datastream.h"

// Crée un nouveau noeud vide
huffman_noeud_t *creation_noeud() {
    huffman_noeud_t *noeud = malloc(sizeof(huffman_noeud_t));
    noeud->est_feuille = 0;
    noeud->symbole = 0;
    noeud->gauche = NULL;
    noeud->droite = NULL;
    return noeud;
}


void inserer_code(huffman_noeud_t *racine, uint64_t code, uint8_t longueur, int8_t symbole) {
    huffman_noeud_t *noeud = racine;
    int8_t bit;

    for (int8_t i = longueur - 1; i >= 0; i--)
    {                                            // Parcourt les bits du code
        bit = (code >> i) & 1;            // Extrait le bit i 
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


huffman_noeud_t *construire_arbre_huffman(uint8_t nb_symboles[16], int8_t symboles[256]) {
    huffman_noeud_t *racine = creation_noeud();
    uint8_t symbole_index = 0;

    uint64_t code = 0;

    uint8_t count;

    for (uint8_t longueur = 1; longueur <= 16; longueur++) {
        count = nb_symboles[longueur - 1];

        for (uint8_t i = 0; i < count; i++) {
            inserer_code(racine, code, longueur, symboles[symbole_index]);
            code++;
            symbole_index++;
        }

        code <<= 1;  // Shift only once per length
    }
    return racine;
}


int8_t decodage_huffman(Datastream *stream, huffman_noeud_t *racine) {
    huffman_noeud_t *noeud = racine;
    int8_t bit;

    while(noeud && !noeud->est_feuille) {
        bit = lire_bit_data(stream);                  // Lit un bit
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


int16_t decodage_dc(Datastream *stream, huffman_noeud_t *racine, int16_t dc_prec) {
    int8_t magnitude = decodage_huffman(stream, racine);   // Lit la magnitude

    if(magnitude == -1) {
        fprintf(stderr, "Erreur: Magnitude = -1, impossible, voir lecture de données\n");
        exit(3);
    }

    if(magnitude == 0) return dc_prec;                      // Cas spécial : même valeur que le précédent

    int16_t bits = lire_n_bits_data(stream, magnitude);          // Lit les bits
    if(bits == -1) return -1;

    int16_t valeur_dc;

    if (bits < (1 << (magnitude - 1))) {
        valeur_dc = bits - (1 << magnitude) + 1;  // valeur négative
    } else {
        valeur_dc = bits;  // valeur positive
    }

    return dc_prec + valeur_dc;                              // Ajoute au précédent
}


int16_t decodage_ac(Datastream *stream, huffman_noeud_t *racine, int16_t bloc[64]) {

    memset(&bloc[1], 0, (64 - 1) * sizeof(int16_t));  // Zero bloc[1] to bloc[63]
    uint8_t k = 1;  // la position dans le bloc
    uint8_t rle;
    uint8_t magnitude;
    int16_t valeur_ac;
    int16_t bits;

    while (k < 64)
    {
        int symbole = decodage_huffman(stream, racine);
        if (symbole == -1) return -1;

        uint8_t usymbole = (uint8_t)symbole;

        if(usymbole == 0x00) break;         // End Of Block (EOB)
        if(usymbole == 0xF0) {              // ZRL : saut de 16 zéros (-16 = 0xF0)
            k += 16;
            continue;
        }

        rle = usymbole >> 4;         // Nombres de zéros à sauter
        magnitude = usymbole & 0x0F; // Magnitude du coefficient

        k += rle;                          // Avance de rle zéros
        if (k >= 64) return -1;  // Invalid RunLength (exceeds block size)

        valeur_ac = 0;
        if (magnitude > 0) {
            bits = lire_n_bits_data(stream, magnitude);
            if (bits == -1) return -1;

            if (bits < (1 << (magnitude - 1))) {
                valeur_ac = bits - (1 << magnitude) + 1;
            } else {
                valeur_ac = bits;
            }
        }

        if(k < 64) {
            bloc[k] = valeur_ac;                         // Place la valeur dans le bloc
            k++;
        }
    }

    return 0;  // Succès
}

void afficher_arbre_huffman(huffman_noeud_t *racine, uint32_t path){
    if (racine == NULL) return;
    if (racine->gauche == NULL && racine->droite == NULL){
        printf("path: %x symbol: %x\n", path, racine->symbole); // à changer le format d'affichage plus tard
    } else {
        afficher_arbre_huffman(racine->gauche, path*2);
        afficher_arbre_huffman(racine->droite, path*2 + 1);
    }

}

void liberer_arbre_huffman(huffman_noeud_t *racine){
    if (racine == NULL)
        return;

    liberer_arbre_huffman(racine->gauche);
    liberer_arbre_huffman(racine->droite);
    
    free(racine);
}
