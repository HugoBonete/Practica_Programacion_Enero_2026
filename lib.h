#ifndef LIB_H
#define LIB_H

#include <stdio.h>

#define COLOR_YELLOW "\033[1;33m"
#define COLOR_WHITE  "\033[1;37m"
#define COLOR_RED    "\033[1;31m"
#define COLOR_GREEN  "\033[1;32m"
#define COLOR_RESET  "\033[0m"

typedef struct Node {
    char *bloqueName;
    char *data;
    int sizeTotal;
    int numFiles;
} Bloque;

// Funciones
void printMainMenu();
Bloque cargarBloque(char *filenames[], int n);
int delimeterExists(char c, char *delimiters, int numDelims);
void ejecutarComando(char input[]);
void delimitadorVer();
void delimitadorInsertar(char *input);
int calcularNumFicheros(char *input);
char *lowerCase(char *str);
int cargarStopWords();
void verStopWords();
void cambiarPrompt(char *newPrompt);
void salir();
int comprobarFichero(char *name);

#endif