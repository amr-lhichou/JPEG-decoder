# Notre décodeur JPEG à nous 

Par Jad Fawaz, Jad El Mir et Amr L'Hichou

---

Bienvenue sur la page d'accueil de _votre_ projet JPEG, un grand espace de liberté, sous le regard bienveillant de vos enseignants préférés.
Le sujet sera disponible dès le lundi 5 mai à l'adresse suivante : [https://formationc.pages.ensimag.fr/projet/jpeg/jpeg/](https://formationc.pages.ensimag.fr/projet/jpeg/jpeg/).

---

# Structure du projet

## Découpage des fonctionnalités en modules

### **1. Lecture du fichier JPEG**
**Module :** `lecteur_jpeg.h`  
- **Entrée :** Chemin du fichier JPEG (chaîne de caractères).  
- **Sortie :** Structure `jpeg_image_t` contenant les métadonnées et les données compressées de l'image.

---

### **2. Gestion des flux binaires**
**Module :** `bitstream.h`  
- **Entrée :** Fichier JPEG ouvert en mode binaire.  
- **Sortie :** Flux binaire (`Bitstream`) permettant une lecture bit par bit ou octet par octet.

---

### **3. Gestion des données compressées**
**Module :** `datastream.h`  
- **Entrée :** Données compressées extraites du fichier JPEG.  
- **Sortie :** Structure `Datastream` permettant une lecture organisée des bits pour le décodage.

---

### **4. Décodage Huffman**
**Module :** `huffman.h`  
- **Entrée :**  
  - Flux de données (`Datastream`).  
  - Arbre de Huffman pour les coefficients DC et AC.  
- **Sortie :** Coefficients DC et AC décodés pour un bloc.

---

### **5. Déquantification**
**Module :** `dequantification.h`  
- **Entrée :**  
  - Bloc de coefficients DCT (1D).  
  - Table de quantification associée.  
- **Sortie :** Bloc de coefficients DCT déquantifiés (1D).

---

### **6. Zigzag inverse**
**Module :** `zigzag.h`  
- **Entrée :** Bloc de coefficients DCT déquantifiés (1D).  
- **Sortie :** Bloc de coefficients DCT réorganisés en matrice 8x8.

---

### **7. Transformée en cosinus discrète inverse (IDCT)**
**Module :** `idct.h` ou `idct_rapide.h`  
- **Entrée :** Bloc de coefficients DCT (8x8).  
- **Sortie :** Bloc spatial (8x8) contenant des valeurs proches des pixels.

---

### **8. Conversion YCbCr vers RGB**
**Module :** `ycbcr.h`  
- **Entrée :** Blocs Y, Cb, Cr (luminance et chrominance).  
- **Sortie :** Blocs RGB (rouge, vert, bleu).

---

### **9. Sur-échantillonnage**
**Module :** `upsampling.h`  
- **Entrée :**  
  - Blocs sous-échantillonnés (Cb, Cr).  
  - Facteurs d'échantillonnage horizontaux et verticaux.  
- **Sortie :** Blocs sur-échantillonnés (Cb, Cr).

---

### **10. Écriture de l'image en sortie**
**Module :** `ppm.h`  
- **Entrée :**  
  - Blocs RGB ou niveaux de gris.  
  - Dimensions de l'image.  
- **Sortie :** Fichier PPM (couleur) ou PGM (niveaux de gris).

---

## Résumé des étapes principales
1. Lecture et extraction des données JPEG (`lecteur_jpeg.h`, `bitstream.h`, `datastream.h`).
2. Décodage des blocs (Huffman, déquantification, zigzag, IDCT).
3. Conversion des blocs en pixels (sur-échantillonnage, YCbCr > RGB).
4. Écriture de l'image décodée dans un fichier PPM/PGM.

## Arbre de dépendances des modules

```
main.c
├── huffman.h
│   └── datastream.h
├── zigzag.h
├── idct.h
├── idct_rapide.h
├── ycbcr.h
├── ppm.h
│   └── lecteur_jpeg.h
│       ├── bitstream.h
│       └── dequantification.h
└── upsampling.h
    └── lecteur_jpeg.h
```

## Structures de données

L'image ci-dessous illustre les principales structures de données utilisées dans le projet pour le décodage JPEG. Ces structures permettent de gérer les métadonnées de l'image, les flux binaires, les données compressées, ainsi que les arbres de Huffman.

![Structures de données](bin/structs.jpg)

### Description des structures :
1. **`jpeg_image_t`** :  
   - Représente l'image JPEG avec ses métadonnées et données compressées.  
   - Contient :
     - `largeur`, `longueur` : Dimensions de l'image.
     - `nb_composantes` : Nombre de composantes (1 pour niveaux de gris, 3 pour couleur).
     - `composantes[]` : Tableau décrivant chaque composante (facteurs d'échantillonnage, tables de Huffman associées, etc.).
     - `quant_tables[]` : Tables de quantification.
     - `huffman_tables[]` : Tables de Huffman pour les coefficients DC et AC.
     - `data` : Liste chaînée contenant les données compressées.

2. **`Bitstream`** :  
   - Permet la lecture bit par bit ou octet par octet des données JPEG.  
   - Contient :
     - `ptr` : Pointeur vers le fichier JPEG.
     - `oct` : Octet courant en cours de lecture.
     - `pos` : Position actuelle dans l'octet.

3. **`Datastream`** :  
   - Structure pour gérer les données compressées organisées en bits.  
   - Contient :
     - `oct_courant` : Pointeur vers la cellule courante dans une liste chaînée.
     - `bit_pos` : Position actuelle dans l'octet.

4. **Arbre de Huffman (`huffman_noeud_t`)** :  
   - Représente un nœud dans l'arbre de Huffman utilisé pour le décodage.  
   - Contient :
     - `valide` : Indique si le nœud est une feuille.
     - `symbole` : Valeur associée au nœud (si feuille).
     - Pointeurs vers les fils gauche et droit.

Ces structures sont essentielles pour chaque étape du pipeline de décodage JPEG, de la lecture des données compressées jusqu'à la reconstruction des blocs de pixels.

# Timeline

## - Le 06 Mai 2025

Mise en place du plan initial pour le Projets avec les modules (Fait principalement par Jad El Mir):

![image](bin/plan_jpeg.jpg)

**Répartition des tâches (dans un premier temps):**

| Membre de l'équipe | Tâches |
| :---: | :-- |
| Jad Fawaz | Lecteur Jpeg, Bitstream |
| Jad El Mir | Huffman |
| Amr L'Hichou | Quantification, Zigzag, iDCT, colorspace |

## - Le 09 Mai 2025

**Tâches finies:**

- Lecteur JPEG
- Bitstream
- Huffman (mais il y'a quelques bugs)
- Quantification et zigzag
- iDCT
- Colorspace
- Ajout d'un nouveau module Datastream (Par Jad Fawaz)

**Répartition des nouvelles tâches:**

| Membre de l'équipe | Tâches |
| :---: | :-- |
| Jad Fawaz | ppm et pgm writer, résolution des Bugs avec Jad El Mir |
| Jad El Mir | Huffman (résolution des Bugs), écrire le programme principal|
| Amr L'Hichou | iDCT rapide |

## - Le 13 Mai 2025

**Tâches finies:**

- ppm et pgm writer
- programme principal
- résolution des Bugs dans `huffman.c`

**Répartition des nouvelles tâches:**

| Membres de l'équipe | Tâches |
| :---: | :-- |
| Jad Fawaz & Jad El Mir | Implémentation de la version couleur |
| Amr L'Hichou | iDCT rapide |

## - Le 15 Mai 2025

**Tâches finies:**

- Version Couleur, sans sous-échantillonage
- iDCT rapide (formules et squelette)

**Répartition des nouvelles tâches:**

| Membres de l'équipe | Tâches |
| :---: | :-- |
| Jad Fawaz & Jad El Mir | Implémentation de sur-échantillonage |
| Amr L'Hichou | iDCT rapide (implémentation) |

## - Le 20 Mai 2025

**Tâches finies:**

- Version Couleur avec sous-échantillonage
- iDCT rapide (implémentation)

**Répartition des nouvelles tâches:**

| Membres de l'équipe | Tâches |
| :---: | :-- |
| Jad Fawaz & Jad El Mir | Tests, nettoyage du code et optimisations |
| Amr L'Hichou | iDCT rapide (Debug) |

