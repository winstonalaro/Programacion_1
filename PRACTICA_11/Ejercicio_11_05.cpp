
// Materia: Programación I, Paralelo 4 
// Autor: Adhemar Winston Alaro Anconi 
// Fecha creación: 2/12/2026 

#include <iostream>
#include <string>
#include <vector>
using namespace std;

struct Cancion
{
    string titulo;
    string artista;
    int duracionSegundos;
};

void duracion(vector <Cancion> &canciones);
int main (){
    vector <Cancion> canciones;
    Cancion c;
    int n; 
    cout<<"ingrese la cantidad de canciones que desea : ";
    cin>>n;
    cin.ignore();
    for (int i = 0; i < n; i++)
    {
        cout<<"Titulo : ";
        getline(cin,c.titulo);

        cout<<"Artista : ";
        getline(cin,c.artista);

        cout << "Duracion en segundos: ";
        cin >> c.duracionSegundos;
        cin.ignore();

        canciones.push_back(c);
    }
    duracion(canciones);
    return 0;
}
void duracion(vector <Cancion> &canciones){
    int total = 0; 
    for (int i = 0; i < canciones.size(); i++)
    {
        total += canciones[i].duracionSegundos;
    }
    cout << "Minutos: " << total / 60 << endl;
    cout << "Segundos: " << total % 60 << endl;
    
}