#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <ctype.h>

#define COLOR_YELLOW "\033[1;33m"
#define COLOR_WHITE "\033[1;37m"
#define COLOR_RED "\033[1;31m"
#define COLOR_GREEN "\033[1;32m"
#define COLOR_RESET "\033[0m"
#define error_msg(msg) fprintf(stderr, COLOR_RED "Error: %s\n" COLOR_RESET, msg)

char promp_default [256] = ":>>";
char *prompt = promp_default;
char delimiters[256] = {' ', '\n'};
int cntDelimiters = 2;
char *stopWords = NULL;

typedef struct Node {
    char *bloqueName;
    char *data;
    int sizeTotal;
    int numFiles;
    struct Node *previous;
} Bloque;

Bloque *listaBloques = NULL;
Bloque *bloqueActual = NULL;

//Cambia el prompt actual
void cambiarPrompt(char *newPrompt)
{
    snprintf(prompt, 256, " [%s] :>>", newPrompt);
}

//Convierte una cadena a minusculas
char *lowerCase(char *str)
{
    for(int i = 0; str[i] != '\0'; i++)
    {
        str[i] = tolower(str[i]);
    }
    return str;
}

//Calcula el numero de ficheros que se quieren cargar en memoria
int calcularNumFicheros(char *input)
{
    char *temp = strdup(input);
    int cnt = 0;
    char *token = strtok(temp, " ");
    while(token != NULL)
    {
        cnt++;
        token = strtok(NULL, " ");
    }
    free(temp);
    return cnt;
}

int cargarStopWords()
{
    //Abro fichero
    FILE *file = fopen("_stop_words.txt", "rb");
    if(file == NULL) 
    {
        printf(COLOR_RED "Error: No existe el fichero '_stop_words.txt'\n" COLOR_WHITE);
        return 0;
    }

    fseek(file, 0, SEEK_END);
    int fileSize = ftell(file);

    if(fileSize == 0)
    {
        printf(COLOR_RED "Error: no hay 'stop words'\n" COLOR_WHITE);
        fclose(file);
        return 0;
    }

    //Lectura del fichero
    fseek(file, 0, SEEK_SET);
    stopWords = malloc(fileSize + 1);
    fread(stopWords, 1, fileSize, file);

    stopWords[fileSize] = '\0';
    return 1;
}

void borrarStopWords()
{
    int status = 0;
    if(stopWords == NULL)
    {
        status = cargarStopWords();
    }
    if(status == 1)
    {

    }
}


void verStopWords()
{
    int status = 0;
    if(stopWords == NULL)
    {
        status = cargarStopWords();
    }
    if(status == 1)
    {
        printf(COLOR_GREEN "\nLas 'stop words' cargadas son:\n");
        printf("%s\n \n", stopWords);
    }
}

//Funcion para cargar los archivos en un bloque
Bloque cargarBloque(char *nomFich) 
{
    int n = calcularNumFicheros(nomFich);
    Bloque B = {0};
    B.numFiles = n;
    int totalSize = 0;
    
    char **listaFich = malloc(n * sizeof(char*)); 
    if(listaFich == NULL) 
    {
        printf(COLOR_RED "Error: No has adjuntado archivos para cargar\n" COLOR_RESET);
        return B;
    }
    
    //Se copia la cadena para tokenizar sin modificar el original
    char *tempNomFich = strtok(strdup(nomFich), ""); 
    char *token = strtok(tempNomFich, " ");
    
    for(int i = 0; i < n && token != NULL; i++) 
    {
        listaFich[i] = strdup(token); 
        token = strtok(NULL, " ");
    }
    cambiarPrompt(listaFich[0]);

    for(int i = 0; i < n; i++) 
    {
        FILE *file = fopen(listaFich[i], "rb");
        if(file == NULL) 
        {
            printf(COLOR_RED "Error: Could not open file %s\n" COLOR_RESET, listaFich[i]);
            for(int j=0; j<n; j++)
            {
                free(listaFich[j]);
            }
            free(listaFich);
            B.data = NULL;
            return B;
        }
        fseek(file, 0, SEEK_END);

        //ftell() devuelve la posicion actual del cursor en bytes desde el inicio del archivo
        totalSize += ftell(file);
        fclose(file);
    }

    B.sizeTotal = totalSize;
    B.data = malloc(totalSize);
    if(B.data == NULL)
    {
        printf(COLOR_RED "Error: Ha habido un error reservando la memoria para los archivos\n" COLOR_RESET);
        for(int j=0; j<n; j++)
        {
            free(listaFich[j]);
        }
        free(listaFich);
        
        return B;
    }

    int offset = 0;
    for(int i = 0; i < n; i++) 
    {
        FILE *file = fopen(listaFich[i], "rb");
        if(file == NULL) 
        {
             printf(COLOR_RED "Error: el fichero '%s' no existe\n" COLOR_RESET, listaFich[i]);
             continue; 
        }
        
        fseek(file, 0, SEEK_END);
        int fileSize = ftell(file);
        fseek(file, 0, SEEK_SET);
        
        fread(B.data + offset, 1, fileSize, file);
        offset += fileSize;
        fclose(file);
    }
    for(int i = 0; i < n; i++) {
        free(listaFich[i]);
    }

    B.previous = bloqueActual;
    bloqueActual = &B;
    free(listaFich);
    return B;
}

//Muestra los delimitadores actuales
void delimitadorVer()
{
    printf(COLOR_GREEN);
    printf("\nLos delimitadores que hay son: \n");
    for(int i = 0; i < cntDelimiters; i++)
    {
        if(delimiters[i] == ' ')
            printf("'{ESP}'");
        else if(delimiters[i] == '\n')
            printf(", '{\\n}'");
        else
        printf(", '%c' ", delimiters[i]);
    }

    printf("\n \n");
}

//Comprueba si un delimitador ya existe en la cadena de delimitadores
int delimeterExists(char c, char *delimiters, int numDelims)
{
    for (int i = 0; i < numDelims; i++) {
        if (delimiters[i] == c) return 1;
    }
    return 0;
}

//Inserta delimitadores toma como argumento la cadena completa despues del comando 
void delimitadorInsertar(char *input)
{
    char *token = strtok(input, " ");
    if(token == NULL) 
    {
        printf(COLOR_RED "Error: no se introdujo ningun delimitador.\n" COLOR_RESET);
        return;
    }
    while(token != NULL) 
    {
        if(strlen(token) != 1) 
        {
            printf(COLOR_RED "Error: '%s' no es un delimitador de un solo caracter .\n" COLOR_RESET, token);
            token = strtok(NULL, " ");
            continue;
        }

        char c = token[0];

        if(!delimeterExists(c, delimiters, cntDelimiters)) 
        {
            delimiters[cntDelimiters++] = c;
        }else{
            printf(COLOR_RED "Error: El delimitador '%c' ya existe\n" COLOR_RESET, c);
        }
        token = strtok(NULL, " ");
    }

    delimiters[cntDelimiters] = '\0';
}


void cambiarNombreBloque(char *newName)
{

}

void salir()
{
    Bloque *current = listaBloques;
    while(current != NULL)
    {
        Bloque *previous = current->previous;
        free(current->data);
        free(current->bloqueName);
        free(current);
        current = previous;
    }
    if(stopWords != NULL)
    {
        free(stopWords);
    }
    exit(0);
}

//Para ejecutar comandos
void ejecutarComando(char input[])
{
    input[strcspn(input, "\n")] = '\0';
    char *command = strtok(input, " ");
    if(strcmp(command, "delimitador") == 0)
    {
        char *subcommand = strtok(NULL, " ");
        if(strcmp(subcommand, "ver") == 0)
         {
            delimitadorVer();
         } else if(strcmp(subcommand, "insertar") == 0)
         {
            delimitadorInsertar(strtok(NULL, "\0"));
         }
    }else if(strcmp(command, "cargar") == 0)
    {
        cargarBloque(strtok(NULL, "\n")); 
    }else if(strcmp(command, "filtro") == 0)
    {
        if(strcmp(strtok(NULL, " "), "ver") == 0)
        {
            verStopWords();
        }

    }else if(strcmp(command, "salir") == 0)
    {
        printf(COLOR_GREEN "Fin...\n" COLOR_RESET);
        salir();
    }else{
        printf(COLOR_RED "Error: Comando no reconocido '%s'\n" COLOR_WHITE , command);
    }
}

//Imprimir menu principal
void printMainMenu()
{
    printf(COLOR_WHITE);
    printf("Available Commands:\n");
    printf("-> Delimitador ver \n");
    printf("-> Delimitador insertar <delim1>[,<delim2>, ...]\n");
    printf("-> Cargar [stop] <fichero1> [<fichero2>, ...]\n");
    printf("-> Bloques\n");
    printf("-> Cambiar <nombre_bloque\n");
    printf("-> Filtro ver\n");
    printf("-> Top <N>\n");
    printf("-> Ver <palabra1> [<palabra2>, ...]\n");
    printf("-> Lineas\n");
    printf("-> Frases\n");
    printf("-> Salir\n");
    printf("%s", prompt);
    char input[256];
    fgets(input, sizeof(input), stdin);
    ejecutarComando(lowerCase(input));
}