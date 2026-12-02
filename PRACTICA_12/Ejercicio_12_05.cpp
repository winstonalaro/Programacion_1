
// Materia: Programación I, Paralelo 4 
// Autor: Adhemar Winston Alaro Anconi 
// Fecha creación: 2/12/2026 

#include <iostream>
#include <fstream>
#include <string>
#include <vector>
using namespace std;

struct Producto
{
    string nombre;
    double precio;
};

void actualizar(string nombre, double precio);

int main()
{
    string nombre;
    double precio;

    cout << "Producto a modificar: ";
    cin >> nombre;

    cout << "Nuevo precio: ";
    cin >> precio;

    actualizar(nombre, precio);

    return 0;
}

void actualizar(string nombre, double precio)
{
    ifstream entrada;
    entrada.open("productos.txt");

    vector<Producto> productos;
    Producto p;
    bool encontrado = false;

    if (entrada.is_open())
    {
        while (entrada >> p.nombre >> p.precio)
        {
            if (p.nombre == nombre)
            {
                p.precio = precio;
                encontrado = true;
            }

            productos.push_back(p);
        }

        entrada.close();

        if (encontrado == true)
        {
            ofstream salida;
            salida.open("productos.txt");

            if (salida.is_open())
            {
                for (int i = 0; i < productos.size(); i++)
                {
                    salida << productos[i].nombre << " ";
                    salida << productos[i].precio << endl;
                }

                salida.close();
                cout << "Precio actualizado";
            }
            else
            {
                cout << "Error al escribir archivo";
            }
        }
        else
        {
            cout << "El producto no existe";
        }
    }
    else
    {
        cout << "Error al abrir archivo";
    }
}