#include "mongoose.h"
#include "conv_morse.h"
#include <string.h>
#include <stdio.h>

// Fonction utilitaire pour le décodage Morse -> Alphabet (votre logique actuelle)
void morseVersAlphabet(char *msg, char *resultat) {
    resultat[0] = '\0';
    char *segment = strtok(msg, " ");
    while (segment != NULL) {
        char l = chercherLettre(segment);
        if (l != '?') {
            int curr_len = strlen(resultat);
            resultat[curr_len] = l;
            resultat[curr_len + 1] = '\0';
        }
        segment = strtok(NULL, " ");
    }
}

static void fn(struct mg_connection *c, int ev, void *ev_data) {
  if (ev == MG_EV_HTTP_MSG) {
    struct mg_http_message *hm = (struct mg_http_message *) ev_data;

    // Vérification de l'URL /translate
    if (mg_strcmp(hm->uri, mg_str("/translate")) == 0) {
      char msg[500] = "";
      char mode[20] = "";
      char resultat[1000] = "";
      
      // Extraction des paramètres msg et mode depuis l'URL
      mg_http_get_var(&hm->query, "msg", msg, sizeof(msg));
      mg_http_get_var(&hm->query, "mode", mode, sizeof(mode));
      
      if (strlen(msg) > 0) {
        if (strcmp(mode, "toMorse") == 0) {
          // APPEL : Alphabet -> Morse
          texteVersMorse(msg, resultat);
        } else {
          // APPEL : Morse -> Alphabet
          // On utilise une copie car strtok modifie la chaîne
          char temp_msg[500];
          strcpy(temp_msg, msg);
          morseVersAlphabet(temp_msg, resultat);
        }

        // Envoi de la réponse avec headers CORS pour le navigateur
        mg_http_reply(c, 200, 
            "Content-Type: text/plain; charset=utf-8\r\n"
            "Access-Control-Allow-Origin: *\r\n", 
            "%s", resultat);
      } else {
        mg_http_reply(c, 400, "", "Message vide");
      }
    } else {
      mg_http_reply(c, 404, "", "Not Found");
    }
  }
}

int main() {
  struct mg_mgr mgr;
  mg_mgr_init(&mgr);
  
  printf("==========================================\n");
  printf("  SERVEUR MORSE BI-DIRECTIONNEL ACTIF     \n");
  printf("  Ecoute sur : http://localhost:8000      \n");
  printf("==========================================\n");
  
  mg_http_listen(&mgr, "http://0.0.0.0:8000", fn, NULL);
  
  for (;;) {
    mg_mgr_poll(&mgr, 1000);
  }
  
  mg_mgr_free(&mgr);
  return 0;
}