#include "../include/datastream.h"
#include "../include/bitstream.h"


Datastream *init_datastream(Data *OGdata){
    Datastream *data = malloc(sizeof(Datastream));
    data->oct_courant = OGdata->tete;
    data->bit_pos = 7;
    return data;
}

bool est_vide(Datastream *data){
    return data->oct_courant == NULL;
}

uint8_t lire_bit_data(Datastream *data){
    if (data->bit_pos == -1){
        data->oct_courant = data->oct_courant->suiv;
        if (est_vide(data)){
            printf("Plus de données à lire.\n");
            return -1; // marche comme un code d'erreur
        }
        data->bit_pos = 7;
    }
    uint8_t bit = (data->oct_courant->val & (1 << data->bit_pos)) >> data->bit_pos;
    data->bit_pos--;
    return bit;
}

uint32_t lire_n_bits_data(Datastream *data, uint32_t n){
    uint32_t bits = 0;
    for (uint32_t i = 0; i < n; i++){
        bits = (bits << 1) | lire_bit_data(data);
    }
    return bits;
}

void liberer_memoire_datastream(Datastream *data){
    // on libere pas le contenu car c'est deja traité lors de la liberation d'image
    free(data);
}
