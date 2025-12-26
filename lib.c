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

char **stopWords = NULL;
int stopWordsSize = 0;

typedef struct Palabras{
    char *key;
    int value;
    struct Palabras *next;
    int size;
} Palabra;

typedef struct Node {
    char *bloqueName;
    char *data;
    int sizeTotal;
    Palabra *primera_palabra;
    struct Node *previous;
} Bloque;

Bloque *bloqueActual = NULL;

//Cambia el prompt actual
void cambiarPrompt(char *newPrompt)
{
    snprintf(prompt, 256, "[%s]:>>", newPrompt);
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
    FILE *file = fopen("_stop_words.txt", "rb");
    if (!file)
    {
        printf(COLOR_RED "Error: No existe el fichero '_stop_words.txt'\n" COLOR_WHITE);
        return 0;
    }

    fseek(file, 0, SEEK_END);
    long fileSize = ftell(file);
    fseek(file, 0, SEEK_SET);

    if (fileSize <= 0)
    {
        printf(COLOR_RED "Error: no hay 'stop words'\n" COLOR_WHITE);
        fclose(file);
        return 0;
    }

    char *buffer = malloc(fileSize + 1);
    fread(buffer, 1, fileSize, file);
    buffer[fileSize] = '\0';
    fclose(file);

    stopWords = NULL;
    stopWordsSize = 0;

    char *token = strtok(buffer, " \t\r\n");
    while (token)
    {
        char **tmp = realloc(stopWords, (stopWordsSize + 1) * sizeof(char*));
        if (!tmp)
        {
            free(buffer);
            free(stopWords);
            printf(COLOR_RED "Error reservando memoria\n" COLOR_RESET);
            return 0;
        }

        stopWords = tmp;
        stopWords[stopWordsSize] = strdup(token);

        stopWordsSize++;
        token = strtok(NULL, " \t\r\n");
    }

    free(buffer);
    return 1;
}


void borrarStopWords(char *data)
{
    if(stopWords == NULL && !cargarStopWords()) return;
    
    char *temp = strdup(data);
    char *resultado = data;
    int offset = 0;
    
    // Procesar carácter por carácter para preservar \n
    char *inicio = temp;
    char palabra[256];
    int pos = 0;
    
    for(int i = 0; temp[i] != '\0'; i++)
    {
        if(temp[i] == '\n')
        {
            // Procesar palabra acumulada si existe
            if(pos > 0)
            {
                palabra[pos] = '\0';
                
                // Verificar si es stop word
                int esStopWord = 0;
                char *wordLower = strdup(palabra);
                lowerCase(wordLower);
                
                for(int j = 0; j < stopWordsSize; j++)
                {
                    char *stopLower = strdup(stopWords[j]);
                    lowerCase(stopLower);
                    
                    if(strcmp(wordLower, stopLower) == 0)
                    {
                        esStopWord = 1;
                        free(stopLower);
                        break;
                    }
                    free(stopLower);
                }
                
                if(!esStopWord)
                {
                    strcpy(resultado + offset, palabra);
                    offset += strlen(palabra);
                    resultado[offset++] = ' ';
                }
                
                free(wordLower);
                pos = 0;
            }
            
            // Preservar el salto de línea
            resultado[offset++] = '\n';
        }
        else if(temp[i] == ' ' || temp[i] == '\t')
        {
            // Procesar palabra acumulada
            if(pos > 0)
            {
                palabra[pos] = '\0';
                
                int esStopWord = 0;
                char *wordLower = strdup(palabra);
                lowerCase(wordLower);
                
                for(int j = 0; j < stopWordsSize; j++)
                {
                    char *stopLower = strdup(stopWords[j]);
                    lowerCase(stopLower);
                    
                    if(strcmp(wordLower, stopLower) == 0)
                    {
                        esStopWord = 1;
                        free(stopLower);
                        break;
                    }
                    free(stopLower);
                }
                
                if(!esStopWord)
                {
                    strcpy(resultado + offset, palabra);
                    offset += strlen(palabra);
                    resultado[offset++] = ' ';
                }
                
                free(wordLower);
                pos = 0;
            }
        }
        else
        {
            // Acumular caracteres de la palabra
            palabra[pos++] = temp[i];
        }
    }
    
    // Procesar última palabra si existe
    if(pos > 0)
    {
        palabra[pos] = '\0';
        
        int esStopWord = 0;
        char *wordLower = strdup(palabra);
        lowerCase(wordLower);
        
        for(int j = 0; j < stopWordsSize; j++)
        {
            char *stopLower = strdup(stopWords[j]);
            lowerCase(stopLower);
            
            if(strcmp(wordLower, stopLower) == 0)
            {
                esStopWord = 1;
                free(stopLower);
                break;
            }
            free(stopLower);
        }
        
        if(!esStopWord)
        {
            strcpy(resultado + offset, palabra);
            offset += strlen(palabra);
        }
        
        free(wordLower);
    }
    
    resultado[offset] = '\0';
    free(temp);
}


void verStopWords()
{
    int status = 0;
    if(stopWords == NULL)
    {
        status = cargarStopWords();
    }
    printf(COLOR_GREEN "\nLas 'stop words' cargadas son:\n");
    for(int i = 0; i < stopWordsSize; i++)
    {
        printf("%s\n", stopWords[i]);
    }
}


void contarLineas()
{
    if(bloqueActual == NULL)
    {
        printf(COLOR_RED "Error: No hay ningun bloque cargado en memoria\n" COLOR_WHITE);
        return;
    }
    char *data = strdup(bloqueActual->data);
    int cnt = 0;
    char *token = strtok(data, "\n");
    while(token != NULL)
    {
        cnt++;
        token = strtok(NULL, "\n");
    }
    printf(COLOR_GREEN "El bloque '%s' tiene %d lineas\n" COLOR_WHITE, bloqueActual->bloqueName, cnt);
    free(data);
}


void contarFrases()
{
    if(bloqueActual == NULL)
    {
        printf(COLOR_RED "Error: No hay ningun bloque cargado en memoria\n" COLOR_WHITE);
        return;
    }
    if(bloqueActual->data == NULL || bloqueActual->sizeTotal == 0)
    {
        printf(COLOR_GREEN "Error: El bloque '%s' tiene 0 frases\n" COLOR_WHITE, bloqueActual->bloqueName);
        return;
    }
    char *data = strdup(bloqueActual->data);
    int cnt = -1;
    char *token = strtok(data, ".");
    while(token != NULL)
    {
        if(strlen(token) > 0)
        {
            cnt++;
        }
        token = strtok(NULL, ".");
    }
    printf(COLOR_GREEN "El bloque '%s' tiene %d frases\n" COLOR_WHITE, bloqueActual->bloqueName, cnt);
    free(data);
}


int comprobarFichero(char *name)
{
    if(name == NULL) return 0;
    Bloque *aux = bloqueActual;
    while(aux != NULL)
    {
        if(strcmp(aux->bloqueName, name) == 0)
        {
            return 1;
        }
        aux = aux->previous;
    }
    return 0;
}


void ordenarPalabras(Palabra **tabla)
{
    if(tabla == NULL || *tabla == NULL || (*tabla)->next == NULL)
    {
        return;
    }

    Palabra *sorted = NULL;

    while(*tabla != NULL)
    {
        Palabra *current = *tabla;
        Palabra *maxNode = current;
        Palabra *prevMax = NULL;
        Palabra *prev = NULL;

        while(current != NULL)
        {
            if(current->value < maxNode->value)
            {
                maxNode = current;
                prevMax = prev;
            }
            prev = current;
            current = current->next;
        }

        if(prevMax != NULL)
        {
            prevMax->next = maxNode->next;
        }
        else
        {
            *tabla = maxNode->next;
        }
        maxNode->next = sorted;
        sorted = maxNode;
    }

    *tabla = sorted;
}


Palabra *contarPalabras(Bloque *bloque)
{
    if(bloque == NULL || bloque->data == NULL)
    {
        return NULL;
    }

    char *dataCopy = strdup(bloque->data);
    Palabra *tabla = NULL;
    char *ptr1;

    for(char *word = strtok_r(dataCopy, delimiters, &ptr1); word != NULL; word = strtok_r(NULL, delimiters, &ptr1))
    {
        Palabra *current = tabla;
        while(current != NULL)
        {
            if(strcmp(current->key, word) == 0)
            {
                current->value++;
                break;
            }
            current = current->next;
        }
        if(current == NULL)
        {
            Palabra *newNode = malloc(sizeof(Palabra));
            newNode->key = strdup(word);
            newNode->value = 1;
            newNode->next = tabla;
            tabla = newNode;
        }
    }
    ordenarPalabras(&tabla);
    Palabra *current = tabla;
    free(dataCopy);
    return tabla;
}

//Funcion para cargar los archivos en un bloque
void cargarBloque(char *nomFich) 
{
    char *auxNom = (strdup(nomFich));
    if(nomFich == NULL) 
    {
        printf(COLOR_RED "Error: No has adjuntado archivos para cargar\n" COLOR_RESET);
        return;
    }
    int borrar = 0;
    if(strcmp(strtok(auxNom, " "), "stop") == 0)
    {
        borrar = 1;
        auxNom = strtok(NULL, "");
        if(comprobarFichero(auxNom) == 1)
        {
            printf(COLOR_RED "Error: El bloque con nombre '%s' ya esta cargado en memoria\n" COLOR_WHITE, auxNom);
            free(auxNom);
            return;
        }
        nomFich = auxNom;
    }
    
    int n = calcularNumFicheros(nomFich);
    Bloque *B = malloc(sizeof(Bloque));
    memset(B, 0, sizeof(Bloque));
    
    int totalSize = 0;
    
    char **listaFich = malloc(n * sizeof(char*)); 
    if(listaFich == NULL) 
    {
        printf(COLOR_RED "Error: No has adjuntado archivos para cargar\n" COLOR_RESET);
        return;
    }
    
    //Se copia la cadena para tokenizar sin modificar el original
    char *tempNomFich = strtok(strdup(nomFich), ""); 
    char *token = strtok(tempNomFich, " ");
    
    for(int i = 0; i < n && token != NULL; i++) 
    {
        listaFich[i] = strdup(token); 
        token = strtok(NULL, " ");
    }
    
    B->bloqueName = strdup(listaFich[0]);

    for(int i = 0; i < n; i++) 
    {
        FILE *file = fopen(listaFich[i], "rb");
        if(file == NULL) 
        {
            printf(COLOR_RED "Error: El fichero '%s' no existe\n" COLOR_RESET, listaFich[i]);
            for(int j=0; j<n; j++)
            {
                free(listaFich[j]);
            }
            free(listaFich);
            B->data = NULL;
            return;
        }
        fseek(file, 0, SEEK_END);

        //ftell() devuelve la posicion actual del cursor en bytes desde el inicio del archivo
        totalSize += ftell(file);
        fclose(file);
    }

    B->sizeTotal = totalSize;
    B->data = malloc(totalSize + 1);
    if(B->data == NULL)
    {
        printf(COLOR_RED "Error: Ha habido un error reservando la memoria para los archivos\n" COLOR_RESET);
        for(int j=0; j<n; j++)
        {
            free(listaFich[j]);
        }
        free(listaFich);
        
        return;
    }

    int offset = 0;
    for(int i = 0; i < n; i++) 
    {
        FILE *file = fopen(listaFich[i], "rb");
        if(file == NULL) 
        {
            printf(COLOR_RED "Error: El fichero '%s' esta vacio\n" COLOR_RESET, listaFich[i]);
            continue; 
        }
        
        fseek(file, 0, SEEK_END);
        int fileSize = ftell(file);
        fseek(file, 0, SEEK_SET);
        
        fread(B->data + offset, 1, fileSize, file);
        offset += fileSize;
        fclose(file);
    }

    B->data[totalSize] = '\0';

    if(borrar == 1)
    {
        borrarStopWords(B->data);
    }
    cambiarPrompt(listaFich[0]);
    B->primera_palabra = contarPalabras(B);
    B->previous = bloqueActual;
    bloqueActual = B;
    for(int i = 0; i < n; i++) {
        free(listaFich[i]);
    }
    free(listaFich);
}


void verBloques()
{
    Bloque *temp = bloqueActual;
    while(temp != NULL)
    {
        Bloque *previous = temp->previous;
        printf(COLOR_GREEN "Bloque: %s, Tamano total: %d\n" COLOR_WHITE, temp->bloqueName);
        temp = previous;
    }
    free(temp);
}


void cambiarBloque(char *name)
{
    if(name == NULL)
    {
        printf(COLOR_RED "Error: No se ha introducido el nombre del bloque\n" COLOR_WHITE);
        return;
    }

    Bloque *temp = bloqueActual;
    Bloque *prev = NULL;
    while(temp != NULL)
    {
        if(strcmp(temp->bloqueName, name) == 0)
        {
            if(temp == bloqueActual)
            {
                printf(COLOR_GREEN "El bloque %s ya esta seleccionado\n" COLOR_WHITE, name);
                return;
            }

            if (prev != NULL)
            {
                prev->previous = temp->previous;
            }
            temp->previous = bloqueActual;
            bloqueActual = temp;
            cambiarPrompt(name);
            printf(COLOR_GREEN "Bloque cambiado a '%s'\n" COLOR_WHITE, name);
            return;
        }
        prev = temp;
        temp = temp->previous;
    }
    printf(COLOR_RED "Error: No existe ningun bloque con el nombre '%s'\n" COLOR_WHITE, name);
}


void verPalabras(char *input)
{
    if(input == NULL)
    {
        printf(COLOR_RED "Error: No se han introducido palabras para buscar\n" COLOR_WHITE);
        return;
    }else if(bloqueActual == NULL || bloqueActual->data == NULL)
    {
        printf(COLOR_RED "Error: No hay ningun bloque cargado en memoria\n" COLOR_WHITE);
        return;
    }

    char *subcommand = strdup(input);
    char *ptr1;
    char *palabra = strtok_r(subcommand, " ", &ptr1);

    while(palabra != NULL)
    {
        /*printf("subcomando: %s\n", subcommand);
        printf("\npalabra a buscar: %s\n", palabra);*/
        Palabra *lista = bloqueActual->primera_palabra;
        int cnt = 0;
        while(lista != NULL)
        {
            char *temp = strdup(lista -> key);
            if(strcmp(lowerCase(temp), lowerCase(palabra)) == 0)
            {
                printf(COLOR_GREEN "La palabra '%s' se encuentra %d veces\n", palabra, lista->value, COLOR_WHITE);
            }
            if(cnt == 0 && lista->next == NULL)
            {
                printf(COLOR_RED "La palabra '%s' no se encuentra en el bloque actual\n" COLOR_WHITE, palabra);
            }
            free(temp);
            lista = lista->next;
        }
        palabra = strtok_r(NULL, " ", &ptr1);
    }
    free(subcommand);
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
    if(input == NULL) 
    {
        printf(COLOR_RED "Error: No se han introducido delimitadores para insertar\n" COLOR_RESET);
        return;
    }
    char *copy = strdup(input);
    strcpy(copy, input);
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
            printf(COLOR_RED "Error: '%s' no es un delimitador de un solo caracter, se cancela la operacion.\n" COLOR_RESET, token);
            token = strtok(NULL, " ");
            return;
        }
        token = strtok(NULL, " ");
    }

    char *token2 = strtok(copy, " ");
    while(token2 != NULL)
    {
        char c = token2[0];
        if(!delimeterExists(c, delimiters, cntDelimiters)) 
        {
            delimiters[cntDelimiters++] = c;
        }else{
            printf(COLOR_RED "Error: El delimitador '%c' ya existe\n" COLOR_RESET, c);
        }
        token2 = strtok(NULL, " ");
    }
    delimiters[cntDelimiters] = '\0';
    free(copy);
    if(bloqueActual != NULL)
    {
        Palabra *current = bloqueActual->primera_palabra;
        while(current != NULL)
        {
            Palabra *next = current->next;
            free(current->key);
            free(current);
            current = next;
        }
        bloqueActual ->primera_palabra = contarPalabras(bloqueActual);
    }
}


void verTop(char *number)
{
    if(number == NULL)
    {
        printf(COLOR_RED "Error: No se ha introducido un numero para mostrar el top\n" COLOR_WHITE);
        return;
    }
    
    if(bloqueActual == NULL || bloqueActual->primera_palabra == NULL)
    {
        printf(COLOR_RED "Error: No hay palabras en el bloque actual\n" COLOR_WHITE);
        return;
    }
    
    int input = atoi(number);
    if(input <= 0)
    {
        printf(COLOR_RED "Error: El numero debe ser mayor que 0\n" COLOR_WHITE);
        return;
    }
    
    Palabra *current = bloqueActual->primera_palabra;
    int cnt = 0;
    
    while(current != NULL && cnt < input)
    {
        printf(COLOR_GREEN "Palabra: '%s', Frecuencia: %d\n" COLOR_WHITE, current->key, current->value);
        current = current->next;
        cnt++;
    }
}

void salir()
{
    Bloque *current = bloqueActual;
    while(current != NULL)
    {
        Bloque *previous = current->previous;
        free(current->data);
        free(current->bloqueName);
        free(current);
        current = previous;
    }

    if (stopWords == NULL)
    {
        printf(COLOR_GREEN "Fin...\n" COLOR_WHITE);
        exit(0);
    }

    for (int i = 0; i < stopWordsSize; i++)
    {
        free(stopWords[i]); 
    }
    free(stopWords);
    stopWords = NULL;
    stopWordsSize = 0;
    printf(COLOR_GREEN "Fin...\n" COLOR_WHITE);
    exit(0);
}

//Para ejecutar comandos
void ejecutarComando(char input[])
{
    input[strcspn(input, "\n")] = '\0';
    char *command = strtok(strdup(input), " ");
    if(strcmp(command, "delimitador") == 0)
    {
        char *subcommand = strtok(NULL, " ");
        if(subcommand == NULL)
        {
            printf(COLOR_RED "Error: No se ha introducido ningun subcomando para 'delimitador'\n" COLOR_WHITE);
            return;
        }
        if(strcmp(subcommand, "ver") == 0)
        {
            delimitadorVer();
        }else if(strcmp(subcommand, "insertar") == 0)
        {
            delimitadorInsertar(strtok(NULL, "\0"));
        }else{
            printf(COLOR_RED "Error: Subcomando no reconocido '%s'\n" COLOR_WHITE , subcommand);
        }
    }else if(strcmp(command, "cargar") == 0)
    {
        cargarBloque(strtok(NULL, "\n")); 
    }else if(strcmp(command, "bloques") == 0)
    {
        verBloques();
    }else if (strcmp(command, "cambiar") == 0)
    {
        cambiarBloque(strtok(NULL, " "));
    }else if(strcmp(command, "top") == 0)
    {
        char *input = strtok(NULL, " ");
        verTop(input);
    }else if(strcmp(command, "filtro") == 0)
    {
        char *subcommand = strtok(NULL, " ");
        if(subcommand == NULL)
        {
            printf(COLOR_RED "Error: No se ha introducido ningun subcomando para 'delimitador'\n" COLOR_WHITE);
            return;
        }
        if(strcmp(subcommand, "ver") == 0)
        {
            verStopWords();
        }else{
            printf(COLOR_RED "Error: Subcomando no reconocido\n" COLOR_WHITE);
        }
    }else if(strcmp(command, "ver") == 0)
    {
        verPalabras(strtok(NULL, "\n"));
    }else if(strcmp(command, "frases") == 0)
    {
        contarFrases();
    }else if(strcmp(command, "lineas") == 0)
    {
        contarLineas();
    }else if(strcmp(command, "salir") == 0)
    {
        free(command);
        salir();
    }else{
        printf(COLOR_RED "Error: Comando no reconocido '%s'\n" COLOR_WHITE , command);
    }
    free(command);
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
    ejecutarComando(input);
}
