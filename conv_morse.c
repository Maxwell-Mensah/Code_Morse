
#include <stdio.h>
#include <string.h>
#include <stdlib.h>
#include <ctype.h>
#include "conv_morse.h"

// Le dictionnaire est masqué ici (encapsulation)
static MorseEntry dictionnaire[] = {
    {'A', ".-"},    {'B', "-..."},  {'C', "-.-."},  {'D', "-.."},
    {'E', "."},     {'F', "..-."},  {'G', "--."},   {'H', "...."},
    {'I', ".."},    {'J', ".---"},  {'K', "-.-"},   {'L', ".-.."},
    {'M', "--"},    {'N', "-."},    {'O', "---"},   {'P', ".--."},
    {'Q', "--.-"},  {'R', ".-."},   {'S', "..."},   {'T', "-"},
    {'U', "..-"},   {'V', "...-"},  {'W', ".--"},   {'X', "-..-"},
    {'Y', "-.--"},  {'Z', "--.."},
    {'0', "-----"}, {'1', ".----"}, {'2', "..---"}, {'3', "...--"},
    {'4', "....-"}, {'5', "....."}, {'6', "-...."}, {'7', "--..."},
    {'8', "---.."}, {'9', "----."},
    {' ', "/"},     {'.', ".-.-.-"}, {',', "--..--"}, {'?', "..--.."}
};

static int nbEntrees = sizeof(dictionnaire) / sizeof(dictionnaire[0]);

// 2. Recherche pour : Morse -> Alphabet
// Cette fonction reste presque la même, mais on s'assure 
// qu'elle retourne bien une lettre propre
char chercherLettre(const char *codeMorse) {
    for (int i = 0; i < nbEntrees; i++) {
        if (strcmp(dictionnaire[i].morse, codeMorse) == 0) {
            return dictionnaire[i].lettre;
        }
    }
    return '?'; 
}

void traduirePhrase(const char *entreeMorse) {
    char resultat[1000] = "";
    char *copie = strdup(entreeMorse);
    if (!copie) return;

    char *segment = strtok(copie, " ");
    while (segment != NULL) {
        char l = chercherLettre(segment);
        int len = strlen(resultat);
        resultat[len] = l;
        resultat[len + 1] = '\0';
        segment = strtok(NULL, " ");
    }

    printf("Resultat : %s\n", resultat);
    free(copie);
}
const char* chercherMorse(char lettre) {
    // Transforme la lettre en majuscule si c'est une minuscule
    char lettreMaj = (char)toupper((unsigned char)lettre);

    for (int i = 0; i < nbEntrees; i++) {
        if (dictionnaire[i].lettre == lettreMaj) {
            return dictionnaire[i].morse;
        }
    }
    return NULL; 

}

// Fonction pour transformer du texte en Morse
void texteVersMorse(const char *texte, char *resultat) {
    resultat[0] = '\0';
    for (int i = 0; texte[i] != '\0'; i++) {
        // Si c'est un espace dans le texte d'origine, on met un slash pour le Morse
        if (texte[i] == ' ') {
            strcat(resultat, "/ ");
            continue;
        }

        const char *m = chercherMorse(texte[i]);
        if (m != NULL) {
            strcat(resultat, m);
            strcat(resultat, " "); // Espace entre chaque lettre Morse
        }
    }
}


