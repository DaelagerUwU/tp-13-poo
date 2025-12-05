#include <iostream>
#include <vector>
using namespace std;

/*
2. Diseña una clase Restaurante con una colección de objetos Mesa.
- Cada Mesa tiene un número de comensales y un estado (ocupada, libre).
- Implementa métodos para reservar una mesa, liberar una mesa y obtener el número de mesas libres.
*/

/*|-class-|_-1-_|-Mesa-|_____|_____|*/
class Mesa {
private:
    int comensales;
    bool estado=false;// true es ocupado, false es libre
public:
    /*|-_-|-Constructor-|-_-|*/
    Mesa() : comensales(0), estado(false) {} // todas empiezan libres

	/*|-_-|-Getters-|-_-|*/
    int getComensales() const { return comensales; }
    bool getEstado() const { return estado; }

	/*|-_-|-Setters-|-_-|*/
    void setComensales(int num) { comensales=num; }
    void setEstado(bool Estado) { estado=Estado; }
};
/*|-class-|_-2-_|-Restaurante-|_____|_____|*/
class Restaurante{
private:
    vector<Mesa> mesas;
public:
    /*|-_-|-Constructor-|-_-|*/
    Restaurante(int cantidad) { mesas.resize(cantidad); }

    /*|-_-|-Metodos-|-_-|*/
    void mesa_mostrar(int num) const;
    void mesa_Reservar(int num, int comensales);
    void mesa_Liberar(int num);
    void mesas_libres() const;
    void mesas_mostrar() const;
};
/*|-class-|__-2-__|-Definicion-|_____|_____|*/
void Restaurante::mesa_mostrar(int num) const {
    cout<<"Mesa numero "<<num+1<<":\n";
    cout<<"- Comensales: "<<mesas[num].getComensales()<<"\n- Estado: ";
    if(mesas[num].getEstado() == true) { cout<<"ocupada\n"; } else { cout<<"libre\n"; }
}
void Restaurante::mesa_Reservar(int num, int comensales) {
    if(mesas[num].getEstado() == true) { cout<<"Error: la mesa ya esta ocupada\n"; return; }
    mesas[num].setEstado(true);
    mesas[num].setComensales(comensales);
    cout<<"Mesa "<<num+1<<" reservada con "<<comensales<<" comensales\n";
}
void Restaurante::mesa_Liberar(int num) {
    mesas[num].setEstado(false);
    mesas[num].setComensales(0);
    cout<<"Mesa "<<num+1<<" liberada\n";
}
void Restaurante::mesas_libres() const{ 
    int libres=0;
    for(const auto& mesa : mesas)
        if(mesa.getEstado()==false)
            libres++;
    cout<<"Hay "<<libres<<" mesas libres\n";
}
void Restaurante::mesas_mostrar() const{
    for(int num=0; num<mesas.size(); num++)
        mesa_mostrar(num);
}

/*|_____|_____|-Main-|_____|_____|*/
int main() {
    int cantidad;
    cout<<"Cuantas mesas tiene el restaurante? ";
    cin>>cantidad;

    Restaurante r(cantidad);

    int opcion = 0;

    while (opcion != 5) {
        cout<<"\n===== MENU DEL RESTAURANTE =====\n";
        cout<<"1. Reservar una mesa\n";
        cout<<"2. Liberar una mesa\n";
        cout<<"3. Mostrar todas las mesas\n";
        cout<<"4. Mostrar cantidad de mesas libres\n";
        cout<<"5. Salir\n";
        cout<<"Seleccione una opcion: ";
        cin >> opcion;

        int num, com;
        switch (opcion) {
        case 1:
            cout << "Numero de mesa a reservar (1-" << cantidad << "): ";
            cin >> num;
            if (num < 1 || num > cantidad) {
                cout << "Error: mesa inexistente.\n";
                break;
            }
            cout << "Cantidad de comensales: ";
            cin >> com;
            r.mesa_Reservar(num - 1, com);
        break;

        case 2:
            cout << "Numero de mesa a liberar (1-" << cantidad << "): ";
            cin >> num;
            if (num < 1 || num > cantidad) {
                cout << "Error: mesa inexistente.\n";
                break;
            }
            r.mesa_Liberar(num - 1);
        break;

        case 3:
            r.mesas_mostrar();
        break;

        case 4:
            r.mesas_libres();
        break;

        case 5:
            cout << "Saliendo del programa...\n";
        break;

        default:
            cout << "Opcion invalida.\n";
        }
    }

    return 0;
}