#ifndef CONV_MORSE_H
#define CONV_MORSE_H

// Définition de la structure
typedef struct {
    char lettre;
    const char *morse;
} MorseEntry;

// Prototypes des fonctions (les déclarations)
char chercherLettre(const char *codeMorse);
void traduirePhrase(const char *entreeMorse);
void texteVersMorse(const char *texte, char *resultat);

#endif