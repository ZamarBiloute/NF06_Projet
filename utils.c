#include <ctype.h>

/*
 * Fonction : to_lower
 * ------------------------
 * Convertit une chaine de caractère en minuscule
 *
 * Paramètre : Chaine de caractère 
 * 
 * Retourne : la chaine converti
 */
char *to_lower(char *s) {
    if (s == NULL) {
        return NULL;
    }
    // Conversion en minuscule de chaque caractère
    for (size_t i = 0; s[i] != '\0' ; i++) {
        s[i] = (char)tolower((unsigned char)s[i]);
    }
    return s;
}