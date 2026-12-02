
// Materia: Programación I, Paralelo 4 
// Autor: Adhemar Winston Alaro Anconi 
// Fecha creación: 2/12/2026 

#include <iostream>
#include <fstream>
#include <string>
using namespace std;

void contar();

int main()
{
    contar();

    return 0;
}

void contar()
{
    ifstream entrada;
    string palabra;
    int contador = 0;

    entrada.open("texto.txt");

    if (entrada.is_open())
    {
        while (entrada >> palabra)
        {
            contador++;
        }

        cout << "Cantidad de palabras: ";
        cout << contador << endl;

        entrada.close();
    }
    else
    {
        cout << "Error al abrir el archivo";
    }
}