
// Materia: Programación I, Paralelo 4 
// Autor: Adhemar Winston Alaro Anconi 
// Fecha creación: 2/12/2026 
#include <iostream>
#include <fstream>
#include <string>
using namespace std;

void cifrar();

int main()
{
    cifrar();

    return 0;
}

void cifrar()
{
    ifstream entrada;
    entrada.open("mensaje.txt");

    char letra;

    if (entrada.is_open())
    {
        ofstream salida;
        salida.open("mensaje_cifrado.txt");

        if (salida.is_open())
        {
            while (entrada.get(letra))
            {
                if (letra >= 'A' && letra <= 'Z')
                {
                    letra = 'A' + (letra - 'A' + 3) % 26;
                }
                else if (letra >= 'a' && letra <= 'z')
                {
                    letra = 'a' + (letra - 'a' + 3) % 26;
                }

                salida << letra;
            }

            salida.close();
            cout << "Mensaje cifrado correctamente";
        }
        else
        {
            cout << "Error al crear archivo";
        }

        entrada.close();
    }
    else
    {
        cout << "Error al abrir archivo";
    }
}