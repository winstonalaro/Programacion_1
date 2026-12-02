// Materia: Programación I, Paralelo 4 
// Autor: Adhemar Winston Alaro Anconi 
// Fecha creación: 2/12/2026 

#include <iostream>
using namespace std;

int potencia(int a, int n);

int main()
{
    int a, n;

    cout << "Ingrese base: ";
    cin >> a;

    cout << "Ingrese exponente: ";
    cin >> n;

    cout << "Resultado: " << potencia(a, n);

    return 0;
}

int potencia(int a, int n)
{
    if (n == 0)
    {
        return 1;
    }

    return a * potencia(a, n - 1);
}