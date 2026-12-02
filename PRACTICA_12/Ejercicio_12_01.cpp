

// Materia: Programación I, Paralelo 4 
// Autor: Adhemar Winston Alaro Anconi 
// Fecha creación: 2/12/2026 

#include <iostream>
#include <fstream>
#include <string>
using namespace std;

void guardar(int n);
void lectura();
int main(){

    int n ;
    cout<<"ingrese la cantidad de nombres: n ";
    cin>>n;
    cin.ignore();

    guardar(n);
    void lectura();
    return 0;
}
void guardar(int n){

    ofstream salida;
    salida.open("nombres.txt");
    string nombres;

    if (salida.is_open())
    {
        for (int i = 0; i < n; i++)
        {
            cout<<"ingrese el nombre: ";
            getline(cin, nombres);
            salida << nombres << endl;
        }
        salida.close();
    }
}
void lectura(){
    ifstream entrada;
    string nombres;
    entrada.open("nombres.txt");

    if (entrada.is_open())
    {
        cout<<"Lista de nombres ";

        while (getline(entrada,nombres))
        {
            cout << nombres << endl;
        }
        entrada.close();
    }
    else{
        cout<<"Error al abrir el archivo : ";
    }
    
}