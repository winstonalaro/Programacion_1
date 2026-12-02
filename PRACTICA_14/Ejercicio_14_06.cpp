// Materia: Programación I, Paralelo 4 
// Autor: Adhemar Winston Alaro Anconi 
// Fecha creación: 2/12/2026 
#include <iostream>
#include <vector>
using namespace std;

void llenar(vector<int> &v, int n);
bool comparar(vector<int> &a, vector<int> &b, int i);

int main()
{
    vector<int> a, b;
    int n, m;

    cout << "Cantidad de elementos del vector A: ";
    cin >> n;
    llenar(a, n);

    cout << "Cantidad de elementos del vector B: ";
    cin >> m;
    llenar(b, m);

    if (comparar(a, b, 0))
    {
        cout << "Los vectores son iguales";
    }
    else
    {
        cout << "Los vectores son diferentes";
    }

    return 0;
}

void llenar(vector<int> &v, int n)
{
    int dato;

    for (int i = 0; i < n; i++)
    {
        cout << "Ingrese numero: ";
        cin >> dato;

        v.push_back(dato);
    }
}

bool comparar(vector<int> &a, vector<int> &b, int i)
{
    if (a.size() != b.size())
    {
        return false;
    }

    if (i == a.size())
    {
        return true;
    }

    if (a[i] != b[i])
    {
        return false;
    }

    return comparar(a, b, i + 1);
}