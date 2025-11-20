#include <stdio.h>
#include <stdlib.h>
#include <windows.h>
#include "lib.h"

#define COLOR_YELLOW "\033[1;33m"
#define COLOR_WHITE   "\033[1;37m"
#define COLOR_RESET    "\033[0m"

int main() 
{
    //Activar el ANSI para los colores en CMD
    HANDLE h = GetStdHandle(STD_OUTPUT_HANDLE);
    DWORD modo = 0;
    GetConsoleMode(h, &modo);
    SetConsoleMode(h, modo | ENABLE_VIRTUAL_TERMINAL_PROCESSING);

    printf(COLOR_YELLOW "Nombre: Hugo Bonete Alonso\nCorreo: hugo.bonete@goumh.es\n" COLOR_WHITE);

    while(1)
    {
        printMainMenu();
    }

    return 0;
}