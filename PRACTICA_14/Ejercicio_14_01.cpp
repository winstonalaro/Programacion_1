// Materia: Programación I, Paralelo 4 
// Autor: Adhemar Winston Alaro Anconi 
// Fecha creación: 2/12/2026 
#include <iostream>
using namespace std;

int sumar(int n);

int main()
{
    int n;

    cout << "Ingrese un numero: ";
    cin >> n;

    cout << "Suma: " << sumar(n);

    return 0;
}

int sumar(int n)
{
    if (n == 0)
    {
        return 0;
    }

    return n % 10 + sumar(n / 10);
}