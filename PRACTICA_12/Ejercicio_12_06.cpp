
// Materia: Programación I, Paralelo 4 
// Autor: Adhemar Winston Alaro Anconi 
// Fecha creación: 2/12/2026 
#include <iostream>
#include <fstream>
#include <string>
using namespace std;

void filtrar(double n);

int main()
{
    double n;

    cout << "Ingrese temperatura limite: ";
    cin >> n;

    filtrar(n);

    return 0;
}

void filtrar(double n)
{
    ifstream entrada;
    entrada.open("temperaturas.txt");

    string ciudad;
    double temperatura;

    if (entrada.is_open())
    {
        ofstream salida;
        salida.open("altas_temperaturas.txt");

        if (salida.is_open())
        {
            while (entrada >> ciudad >> temperatura)
            {
                if (temperatura > n)
                {
                    salida << ciudad << " ";
                    salida << temperatura << endl;
                }
            }

            salida.close();
            cout << "Archivo generado correctamente";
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