// Materia: Programación I, Paralelo 4 
// Autor: Adhemar Winston Alaro Anconi 
// Fecha creación: 2/12/2026 

#include <iostream>
using namespace std;

int fibonacci(int n);

int main()
{
    int n;

    cout << "Ingrese posicion: ";
    cin >> n;

    cout << "Resultado: " << fibonacci(n);

    return 0;
}

int fibonacci(int n)
{
    if (n == 0)
    {
        return 0;
    }

    if (n == 1)
    {
        return 1;
    }

    return fibonacci(n - 1) + fibonacci(n - 2);
}