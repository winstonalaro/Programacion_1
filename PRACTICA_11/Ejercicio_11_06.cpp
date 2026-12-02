
// Materia: Programación I, Paralelo 4 
// Autor: Adhemar Winston Alaro Anconi 
// Fecha creación: 2/12/2026 

#include <iostream>
#include <string>
#include <vector>
using namespace std;

struct contacto
{
    string nombrecompleto;
    int telefono ;
};
void buscar(vector <contacto> &contactos,string nombre);
int main (){
    vector<contacto> personas;
    contacto c;
    int n ; 
    string nombre;

    cout<<"ingrese la cantidad de personas n: ";
    cin>>n;
    cin.ignore();
    for (int i = 0; i < n; i++)
    {
        cout<<"ingrese su nombre completo: ";
        getline(cin,c.nombrecompleto);

        cout<<"ingrese su numero de telefono : ";
        cin>>c.telefono;
        cin.ignore();

        personas.push_back(c);

    }
    cout<<"ingrese el nombre a buscar en contactos: ";
    getline(cin,nombre);
    buscar(personas,nombre);

    return 0;
}
void buscar(vector <contacto> &contactos,string nombre){

    for (int i = 0; i < contactos.size(); i++)
    {
        if (contactos[i].nombrecompleto.find(nombre) != string::npos)
        {
            cout << contactos[i].nombrecompleto << endl;
            cout << contactos[i].telefono << endl;
        } 
    }
}