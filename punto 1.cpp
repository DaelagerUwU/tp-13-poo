#include <iostream>
#include <vector>
#include <string>
using namespace std;
/*
1. Crea una clase Biblioteca que tenga una colección de objetos Libro.
- Implementa métodos para agregar, eliminar y buscar libros.
- Agrega un método para calcular el número total de páginas de todos los libros.
*/
/*__________________________________________________50
|                      Clases                       |
|___________________________________________________*/
class Libro {
private:
    string titulo;
    string autor;
    int paginas;
public:
    Libro(string Titulo, string Autor, int Paginas) : titulo(Titulo), autor(Autor), paginas(Paginas) {}
    string getTitulo() const { return titulo; }
    string getAutor() const { return autor; }
    int getPaginas() const { return paginas; }

    void mostrar() const { cout<<"Titulo: "<<titulo<<"\nAutor: "<<autor<<"\nPaginas: "<<paginas<<endl; }
};

class Biblioteca {
private:
    vector<Libro> estanteria;
public:
    int libro_Buscar(string titulo) const;
    void libro_Agregar (string titulo, string autor, int paginas);
    void libro_Eliminar(string titulo);
    void libro_Paginas_total() const;
    void libro_Mostrar() const;
};

/*__________________________________________________50
|             Definicion de las Clases              |
|___________________________________________________*/
int Biblioteca::libro_Buscar(string titulo) const{
    for(int i=0; i<estanteria.size(); i++)
        if(titulo==estanteria[i].getTitulo())
            return i;
    return -1;
}

void Biblioteca::libro_Agregar(string titulo, string autor, int paginas) { 
    estanteria.push_back({titulo, autor, paginas}); 
}

void Biblioteca::libro_Eliminar(string titulo) {
    int pos=libro_Buscar(titulo);
    if(pos!=-1) estanteria.erase(estanteria.begin() + pos);
}

void Biblioteca::libro_Paginas_total() const {
    int total=0;
    for(auto libro : estanteria) total+=libro.getPaginas();
    cout<<"La suma de todas las paginas de los libros es "<<total<<" paginas"<<endl;
}

void Biblioteca::libro_Mostrar() const { 
    for(auto libro : estanteria) { libro.mostrar(); cout<<"\n"; } 
}

/*__________________________________________________50
|                     Metodos                       |
|___________________________________________________*/

void agregar_libro_input(Biblioteca &obj) {
    string titulo, autor; int paginas;
    cout<<"ingrese los siguientes datos del libro: ";
    cout<<"- Titulo:  ";
    cin.ignore(); getline(cin,titulo);
    cout<<"- Autor:   ";
    getline(cin, autor);
    cout<<"- Paginas: ";
    cin>>paginas;
    obj.libro_Agregar(titulo, autor, paginas);
}

/*__________________________________________________50
|                       Main                        |
|___________________________________________________*/

int main() {
    Biblioteca alejandria;
    string titulo;
    cout<<"Ingrese la cantidad de libros que desea ingresar: ";
    int cant; cin>>cant;
    for(int i=0; i<cant; i++) {
        agregar_libro_input(alejandria);
    }
    bool salir=false;
    while(!salir) {
        alejandria.libro_Mostrar();
        cout<<"1-Agregar libro\n2-Eliminar libro\n3-Buscar libro\n4-Paginas totales\n5-Salir\nSeleccione una opcion: ";
        int opcion; cin>>opcion;
        switch(opcion) {
            case 1:
                agregar_libro_input(alejandria);
            break;
            case 2:
                cout<<"Ingrese el titulo del libro que desea eliminar: ";
                getline(cin,titulo);
                alejandria.libro_Eliminar(titulo);
            break;
            case 3:
                cout<<"Ingrese el titulo del libro que desea buscar: ";
                getline(cin,titulo);
                int num=alejandria.libro_Buscar(titulo);
            break;
            case 4:
                alejandria.libro_Paginas_total();
            break;
            case 5:
                salir=true;
            break;
            default:
                cout<<"Error: opcion fuera de rango"<<endl;
            break;
        }
    }
    return 0;
}
