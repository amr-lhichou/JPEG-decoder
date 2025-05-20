#include <stdlib.h>
#include <stdio.h>
#include <stdint.h>
#include <string.h>
#include "../include/bitstream.h"

Bitstream* init_bitstream(char* nom_fichier){
    Bitstream* fichier = malloc(sizeof(Bitstream));
    FILE* ptr_fichier = fopen(nom_fichier, "rb"); // rb: read binary
    if (ptr_fichier == NULL){
        printf("Erreur: le fichier %s n'existe pas, ou n'est pas accessible en mode lecture.\n", nom_fichier);
        exit(0);
    }
    // vérification de l'extension (.jpg ou jpeg)
    char *ext = strrchr(nom_fichier, '.');
    if ((ext == NULL) || !((strcmp(ext, ".jpeg") == 0) || (strcmp(ext, ".jpg") == 0))){
        printf("Erreur: le fichier n'est pas de type 'jpg' ou 'jpeg'.\n");
        exit(0);
    }

    fichier->ptr = ptr_fichier;
    fichier->oct = fgetc(fichier->ptr);
    fichier->bit_pos = 7;
    return fichier;
}

void fermer_bitstream(Bitstream *fichier){
    fclose(fichier->ptr);
    free(fichier);
    return;
}

uint8_t lire_bit(Bitstream *fichier){
    // Dans le cas où on a lu tout l'octet actuel
    if (fichier->bit_pos == -1){
        fichier->oct= fgetc(fichier->ptr);
        fichier->bit_pos = 7;
    }
    uint8_t bit = (fichier->oct & (1 << fichier->bit_pos)) >> fichier->bit_pos;
    fichier->bit_pos--;
    return bit;
}

uint32_t lire_n_bits(Bitstream *fichier, uint32_t n){
    uint32_t bits = 0;
    for (uint32_t i = 0; i < n; i++){
        bits = (bits << 1) | lire_bit(fichier);
    }
    return bits;
}

uint8_t lire_octet(Bitstream *fichier){
    uint8_t octet = 0;
    if (fichier->bit_pos == 7){
        octet = fichier->oct;
        fichier->oct = fgetc(fichier->ptr);
        return octet;
    }
    //else
    octet = lire_n_bits(fichier, 8);
    return octet;
}


uint16_t lire_2_octets(Bitstream *fichier){
    uint16_t val = 0;
    val = lire_octet(fichier);
    val = (val << 8) | lire_octet(fichier);
    return val;
}