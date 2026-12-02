
// Materia: Programación I, Paralelo 4 
// Autor: Adhemar Winston Alaro Anconi 
// Fecha creación: 2/12/2026 

#include <iostream>
#include <string>
#include <vector>
using namespace std;

struct Producto
{
    string nombre;
    string codigo;
    double precio;
};

void analizar(vector<Producto> productos);

int main()
{
    vector<Producto> productos;
    Producto p;
    int n;

    cout << "Cantidad de productos: ";
    cin >> n;
    cin.ignore();

    for (int i = 0; i < n; i++)
    {
        cout << "Nombre: ";
        getline(cin, p.nombre);

        cout << "Codigo: ";
        getline(cin, p.codigo);

        cout << "Precio: ";
        cin >> p.precio;
        cin.ignore();

        productos.push_back(p);
    }

    analizar(productos);

    return 0;
}

void analizar(vector<Producto> productos)
{
    if (productos.size() == 0)
    {
        cout << "No hay productos";
        return;
    }

    Producto caro = productos[0];
    Producto barato = productos[0];

    for (int i = 1; i < productos.size(); i++)
    {
        if (productos[i].precio > caro.precio)
        {
            caro = productos[i];
        }

        if (productos[i].precio < barato.precio)
        {
            barato = productos[i];
        }
    }

    cout << "Producto mas caro: " << caro.nombre << endl;
    cout << "Precio: " << caro.precio << endl;

    cout << "Producto mas barato: " << barato.nombre << endl;
    cout << "Precio: " << barato.precio << endl;
}