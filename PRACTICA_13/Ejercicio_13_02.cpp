// Materia: Programación I, Paralelo 4 
// Autor: Adhemar Winston Alaro Anconi 
// Fecha creación: 2/12/2026 

#include <iostream>
#include <fstream>
#include <string>
#include <iomanip>
#include <sstream>
using namespace std;

struct Producto
{
    int codigo;
    char nombre[40];
    int cantidad;
    double precio;
};

void adicionar();
void listar();
void buscar();
void modificar();
void vender();
bool existe(int codigo);
int cantidadVendida(int codigo);

int main()
{
    int op;

    do
    {
        cout << "\nMENU FARMACIA CHAVEZ";
        cout << "\n1. Adicionar producto";
        cout << "\n2. Listado de productos";
        cout << "\n3. Buscar producto";
        cout << "\n4. Modificar producto";
        cout << "\n5. Adicionar venta";
        cout << "\n6. Salir";
        cout << "\nOpcion: ";
        cin >> op;

        switch (op)
        {
            case 1: adicionar(); break;
            case 2: listar(); break;
            case 3: buscar(); break;
            case 4: modificar(); break;
            case 5: vender(); break;
        }

    } while (op != 6);

    return 0;
}

bool existe(int codigo)
{
    ifstream entrada("PRODUCTOS.BIN", ios::binary);
    Producto p;
    bool encontrado = false;

    while (entrada.read((char*)&p, sizeof(p)))
    {
        if (p.codigo == codigo)
        {
            encontrado = true;
        }
    }

    entrada.close();
    return encontrado;
}

void adicionar()
{
    Producto p;

    cout << "Codigo: ";
    cin >> p.codigo;
    cin.ignore();

    if (existe(p.codigo))
    {
        cout << "El codigo ya existe";
        return;
    }

    cout << "Nombre: ";
    cin.getline(p.nombre, 40);

    cout << "Cantidad inicial: ";
    cin >> p.cantidad;

    cout << "Precio unitario: ";
    cin >> p.precio;

    ofstream salida("PRODUCTOS.BIN",
                    ios::binary | ios::app);

    if (salida.is_open())
    {
        salida.write((char*)&p, sizeof(p));
        salida.close();
        cout << "Producto registrado";
    }
    else
    {
        cout << "Error al abrir archivo";
    }
}

int cantidadVendida(int codigo)
{
    ifstream entrada("VENTAS.txt");

    string linea, ci, nombre, dato;
    int cod, cantidad, total = 0;

    while (getline(entrada, linea))
    {
        stringstream datos(linea);

        getline(datos, ci, ';');
        getline(datos, nombre, ';');
        getline(datos, dato, ';');

        cod = stoi(dato);

        datos >> cantidad;

        if (cod == codigo)
        {
            total += cantidad;
        }
    }

    entrada.close();
    return total;
}

void listar()
{
    ifstream entrada("PRODUCTOS.BIN", ios::binary);

    Producto p;
    int vendidas;

    cout << left;
    cout << setw(10) << "Codigo";
    cout << setw(20) << "Nombre";
    cout << setw(12) << "Inicial";
    cout << setw(12) << "Precio";
    cout << setw(12) << "Vendidas";
    cout << "Total" << endl;

    while (entrada.read((char*)&p, sizeof(p)))
    {
        vendidas = cantidadVendida(p.codigo);

        cout << setw(10) << p.codigo;
        cout << setw(20) << p.nombre;
        cout << setw(12) << p.cantidad;
        cout << setw(12) << p.precio;
        cout << setw(12) << vendidas;
        cout << vendidas * p.precio << endl;
    }

    entrada.close();
}

void buscar()
{
    ifstream entrada("PRODUCTOS.BIN", ios::binary);

    Producto p;
    int codigo;
    bool encontrado = false;

    cout << "Codigo a buscar: ";
    cin >> codigo;

    while (entrada.read((char*)&p, sizeof(p)))
    {
        if (p.codigo == codigo)
        {
            cout << "Nombre: " << p.nombre << endl;
            cout << "Cantidad: " << p.cantidad << endl;
            cout << "Precio: " << p.precio << endl;

            encontrado = true;
        }
    }

    if (!encontrado)
    {
        cout << "Producto no encontrado";
    }

    entrada.close();
}

void modificar()
{
    fstream archivo("PRODUCTOS.BIN",
                    ios::in | ios::out | ios::binary);

    Producto p;
    int codigo;
    bool encontrado = false;

    cout << "Codigo a modificar: ";
    cin >> codigo;
    cin.ignore();

    while (archivo.read((char*)&p, sizeof(p))
           && !encontrado)
    {
        if (p.codigo == codigo)
        {
            cout << "Nuevo nombre: ";
            cin.getline(p.nombre, 40);

            cout << "Nueva cantidad: ";
            cin >> p.cantidad;

            cout << "Nuevo precio: ";
            cin >> p.precio;

            archivo.seekp(-(int)sizeof(p), ios::cur);
            archivo.write((char*)&p, sizeof(p));

            encontrado = true;
        }
    }

    archivo.close();

    if (encontrado)
        cout << "Producto modificado";
    else
        cout << "Producto no encontrado";
}

void vender()
{
    string ci, nombre;
    int codigo, cantidad;

    cout << "Codigo del producto: ";
    cin >> codigo;
    cin.ignore();

    if (!existe(codigo))
    {
        cout << "Producto no encontrado";
        return;
    }

    cout << "CI del cliente: ";
    getline(cin, ci);

    cout << "Nombre del cliente: ";
    getline(cin, nombre);

    cout << "Cantidad vendida: ";
    cin >> cantidad;

    if (cantidad <= 0)
    {
        cout << "Cantidad incorrecta";
        return;
    }

    ofstream salida("VENTAS.txt", ios::app);

    if (salida.is_open())
    {
        salida << ci << ";";
        salida << nombre << ";";
        salida << codigo << ";";
        salida << cantidad << endl;

        salida.close();
        cout << "Venta registrada";
    }
    else
    {
        cout << "Error al abrir archivo";
    }
}