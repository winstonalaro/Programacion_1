
// Materia: Programación I, Paralelo 4 
// Autor: Adhemar Winston Alaro Anconi 
// Fecha creación: 2/12/2026 
#include <iostream>
#include <fstream>
#include <string>
#include <sstream>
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
    entrada.open("documento.txt");

    string linea, palabra;
    int lineas = 0;
    int palabras = 0;
    int caracteres = 0;

    if (entrada.is_open())
    {
        while (getline(entrada, linea))
        {
            lineas++;
            caracteres += linea.size();

            stringstream datos(linea);

            while (datos >> palabra)
            {
                palabras++;
            }
        }

        cout << "Cantidad de lineas: " << lineas << endl;
        cout << "Cantidad de palabras: " << palabras << endl;
        cout << "Cantidad de caracteres: " << caracteres << endl;

        entrada.close();
    }
    else
    {
        cout << "Error al abrir archivo";
    }
}