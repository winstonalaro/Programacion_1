// Materia: Programación I, Paralelo 4 
// Autor: Adhemar Winston Alaro Anconi 
// Fecha creación: 2/12/2026 

#include <iostream>
#include <fstream>
#include <cstring>
using namespace std;

struct structEstudiante
{
    char ci[10];
    char nombres[30];
    char apellidos[30];
};

struct structNotas
{
    char ci[10];
    char materia[30];
    int nota;
};

void registrar();
void ingresarNota();
void reporte();
bool existeEstudiante(char ci[]);
bool existeNota(char ci[], char materia[]);

int main()
{
    int op;

    do
    {
        cout << "\n1. Registrar estudiante";
        cout << "\n2. Ingresar materia y nota";
        cout << "\n3. Reporte";
        cout << "\n4. Salir";
        cout << "\nOpcion: ";
        cin >> op;
        cin.ignore();

        switch (op)
        {
            case 1: registrar(); break;
            case 2: ingresarNota(); break;
            case 3: reporte(); break;
        }

    } while (op != 4);

    return 0;
}

bool existeEstudiante(char ci[])
{
    ifstream entrada;
    entrada.open("Estudiantes.bin", ios::binary);

    structEstudiante e;
    bool existe = false;

    while (entrada.read((char*)&e, sizeof(e)))
    {
        if (strcmp(e.ci, ci) == 0)
        {
            existe = true;
        }
    }

    entrada.close();
    return existe;
}

bool existeNota(char ci[], char materia[])
{
    ifstream entrada;
    entrada.open("Notas.bin", ios::binary);

    structNotas n;
    bool existe = false;

    while (entrada.read((char*)&n, sizeof(n)))
    {
        if (strcmp(n.ci, ci) == 0 &&
            strcmp(n.materia, materia) == 0)
        {
            existe = true;
        }
    }

    entrada.close();
    return existe;
}

void registrar()
{
    structEstudiante e;

    cout << "CI: ";
    cin.getline(e.ci, 10);

    if (existeEstudiante(e.ci))
    {
        cout << "El estudiante ya existe";
        return;
    }

    cout << "Nombres: ";
    cin.getline(e.nombres, 30);

    cout << "Apellidos: ";
    cin.getline(e.apellidos, 30);

    ofstream salida;
    salida.open("Estudiantes.bin",
                ios::binary | ios::app);

    if (salida.is_open())
    {
        salida.write((char*)&e, sizeof(e));
        salida.close();
        cout << "Estudiante registrado";
    }
    else
    {
        cout << "Error al abrir archivo";
    }
}

void ingresarNota()
{
    structNotas n;

    cout << "CI del estudiante: ";
    cin.getline(n.ci, 10);

    if (!existeEstudiante(n.ci))
    {
        cout << "El estudiante no existe";
        return;
    }

    cout << "Materia: ";
    cin.getline(n.materia, 30);

    if (existeNota(n.ci, n.materia))
    {
        cout << "La materia ya tiene nota";
        return;
    }

    cout << "Nota: ";
    cin >> n.nota;

    ofstream salida;
    salida.open("Notas.bin",
                ios::binary | ios::app);

    if (salida.is_open())
    {
        salida.write((char*)&n, sizeof(n));
        salida.close();
        cout << "Nota registrada";
    }
    else
    {
        cout << "Error al abrir archivo";
    }
}

void reporte()
{
    ifstream entrada;
    entrada.open("Estudiantes.bin", ios::binary);

    structEstudiante e;
    structNotas n;

    if (!entrada.is_open())
    {
        cout << "No hay archivo de estudiantes";
        return;
    }

    while (entrada.read((char*)&e, sizeof(e)))
    {
        cout << "\nCI: " << e.ci << endl;
        cout << e.nombres << " ";
        cout << e.apellidos << endl;

        ifstream notas;
        notas.open("Notas.bin", ios::binary);

        while (notas.read((char*)&n, sizeof(n)))
        {
            if (strcmp(e.ci, n.ci) == 0)
            {
                cout << n.materia << ": ";
                cout << n.nota << endl;
            }
        }

        notas.close();
    }

    entrada.close();
}