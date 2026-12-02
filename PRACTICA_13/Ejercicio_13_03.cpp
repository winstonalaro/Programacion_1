// Materia: Programación I, Paralelo 4 
// Autor: Adhemar Winston Alaro Anconi 
// Fecha creación: 2/12/2026 

#include <iostream>
#include <fstream>
#include <cstring>
#include <string>
#include <sstream>
#include <cstdio>
#include <iomanip>
using namespace std;

struct Pizza
{
    int codigo;
    char nombre[40];
    char tipo[20];
    char tamano[20];
    double precio;
};

void adicionar();
void listar();
void modificar();
void eliminar();
void vender();
bool buscarPizza(int codigo, Pizza &p);
int cantidadVendida(int codigo);

int main()
{
    int op;

    do
    {
        cout << "\nMENU PIZZERIA ELIS";
        cout << "\n1. Adicionar pizza";
        cout << "\n2. Listado de pizzas";
        cout << "\n3. Modificar precio";
        cout << "\n4. Eliminar pizza";
        cout << "\n5. Adicionar venta";
        cout << "\n6. Salir";
        cout << "\nOpcion: ";
        cin >> op;

        switch (op)
        {
            case 1: adicionar(); break;
            case 2: listar(); break;
            case 3: modificar(); break;
            case 4: eliminar(); break;
            case 5: vender(); break;
        }

    } while (op != 6);

    return 0;
}

bool buscarPizza(int codigo, Pizza &p)
{
    ifstream entrada("PRODUCTO.BIN", ios::binary);

    Pizza aux;
    bool encontrado = false;

    while (entrada.read((char*)&aux, sizeof(aux)))
    {
        if (aux.codigo == codigo)
        {
            p = aux;
            encontrado = true;
        }
    }

    entrada.close();
    return encontrado;
}

void adicionar()
{
    Pizza p, aux;
    int tipo, tamano;

    cout << "Codigo: ";
    cin >> p.codigo;
    cin.ignore();

    if (buscarPizza(p.codigo, aux))
    {
        cout << "El codigo ya existe";
        return;
    }

    cout << "Nombre: ";
    cin.getline(p.nombre, 40);

    cout << "1. Tradicional\n2. Especial\n";
    cin >> tipo;

    if (tipo == 1)
        strcpy(p.tipo, "TRADICIONAL");
    else if (tipo == 2)
        strcpy(p.tipo, "ESPECIAL");
    else
    {
        cout << "Tipo incorrecto";
        return;
    }

    cout << "1. XS\n2. Mediana\n3. Grande";
    cout << "\n4. Familiar\n5. Interminable\n";
    cin >> tamano;

    switch (tamano)
    {
        case 1: strcpy(p.tamano, "XS"); break;
        case 2: strcpy(p.tamano, "MEDIANA"); break;
        case 3: strcpy(p.tamano, "GRANDE"); break;
        case 4: strcpy(p.tamano, "FAMILIAR"); break;
        case 5: strcpy(p.tamano, "INTERMINABLE"); break;
        default:
            cout << "Tamano incorrecto";
            return;
    }

    cout << "Precio base: ";
    cin >> p.precio;

    if (tipo == 2)
    {
        p.precio = p.precio * 1.10;
    }

    ofstream salida("PRODUCTO.BIN",
                    ios::binary | ios::app);

    if (salida.is_open())
    {
        salida.write((char*)&p, sizeof(p));
        salida.close();
        cout << "Pizza registrada";
    }
    else
    {
        cout << "Error al abrir archivo";
    }
}

int cantidadVendida(int codigo)
{
    ifstream entrada("VENTAS.TXT");

    string linea, ci, dato, tamano;
    int cod, cantidad, total = 0;

    while (getline(entrada, linea))
    {
        stringstream datos(linea);

        getline(datos, ci, ';');
        getline(datos, dato, ';');

        cod = stoi(dato);

        getline(datos, tamano, ';');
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
    ifstream entrada("PRODUCTO.BIN", ios::binary);

    Pizza p;
    int cantidad;

    cout << left;
    cout << setw(8) << "Codigo";
    cout << setw(16) << "Nombre";
    cout << setw(16) << "Tipo";
    cout << setw(16) << "Tamano";
    cout << setw(10) << "Precio";
    cout << setw(10) << "Cantidad";
    cout << "Total" << endl;

    while (entrada.read((char*)&p, sizeof(p)))
    {
        cantidad = cantidadVendida(p.codigo);

        cout << setw(8) << p.codigo;
        cout << setw(16) << p.nombre;
        cout << setw(16) << p.tipo;
        cout << setw(16) << p.tamano;
        cout << setw(10) << p.precio;
        cout << setw(10) << cantidad;
        cout << cantidad * p.precio << endl;
    }

    entrada.close();
}

void modificar()
{
    fstream archivo("PRODUCTO.BIN",
                    ios::binary | ios::in | ios::out);

    Pizza p;
    int codigo;
    bool encontrado = false;

    cout << "Codigo de pizza: ";
    cin >> codigo;

    while (!encontrado &&
           archivo.read((char*)&p, sizeof(p)))
    {
        if (p.codigo == codigo)
        {
            cout << "Nuevo precio base: ";
            cin >> p.precio;

            if (strcmp(p.tipo, "ESPECIAL") == 0)
            {
                p.precio *= 1.10;
            }

            archivo.seekp(-(int)sizeof(p), ios::cur);
            archivo.write((char*)&p, sizeof(p));

            encontrado = true;
        }
    }

    archivo.close();

    if (encontrado)
        cout << "Precio modificado";
    else
        cout << "Pizza no encontrada";
}

void eliminar()
{
    ifstream entrada("PRODUCTO.BIN", ios::binary);

    if (!entrada.is_open())
    {
        cout << "No existe el archivo";
        return;
    }

    ofstream salida("Temporal.bin", ios::binary);

    if (!salida.is_open())
    {
        cout << "Error al crear temporal";
        return;
    }

    Pizza p;
    int codigo;
    bool encontrado = false;

    cout << "Codigo a eliminar: ";
    cin >> codigo;

    while (entrada.read((char*)&p, sizeof(p)))
    {
        if (p.codigo != codigo)
        {
            salida.write((char*)&p, sizeof(p));
        }
        else
        {
            encontrado = true;
        }
    }

    entrada.close();
    salida.close();

    if (encontrado)
    {
        remove("PRODUCTO.BIN");
        rename("Temporal.bin", "PRODUCTO.BIN");

        cout << "Pizza eliminada";
    }
    else
    {
        remove("Temporal.bin");
        cout << "Pizza no encontrada";
    }
}

void vender()
{
    Pizza p;
    string ci;
    int codigo, cantidad;

    cout << "Codigo de pizza: ";
    cin >> codigo;
    cin.ignore();

    if (!buscarPizza(codigo, p))
    {
        cout << "Pizza no encontrada";
        return;
    }

    cout << "CI del cliente: ";
    getline(cin, ci);

    cout << "Cantidad: ";
    cin >> cantidad;

    if (cantidad <= 0)
    {
        cout << "Cantidad incorrecta";
        return;
    }

    ofstream salida("VENTAS.TXT", ios::app);

    if (salida.is_open())
    {
        salida << ci << ";";
        salida << codigo << ";";
        salida << p.tamano << ";";
        salida << cantidad << endl;

        salida.close();

        cout << "Total a pagar: ";
        cout << cantidad * p.precio << " Bs.";
    }
    else
    {
        cout << "Error al abrir archivo";
    }
}