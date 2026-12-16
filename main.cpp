#include <iostream>
#include <limits>

#include "natalia.h"
#include "adrian.h"
#include "luis.h"

using namespace std;

int main() {
    int opcion = 0;

    do {
        cout << endl;
        cout << "==============================================" << endl;
        cout << "      SISTEMA DE GESTION - FARMACIA CHAVEZ" << endl;
        cout << "==============================================" << endl;
        cout << "1. Gestion de productos" << endl;
        cout << "2. Gestion de clientes" << endl;
        cout << "3. Gestion de proveedores" << endl;
        cout << "4. Gestion de compras a proveedores" << endl;
        cout << "5. Registro de ventas" << endl;
        cout << "6. Reportes estadisticos" << endl;
        cout << "7. Salir" << endl;
        cout << "Seleccione una opcion: ";

        if (!(cin >> opcion)) {
            cin.clear();
            cin.ignore(numeric_limits<streamsize>::max(), '\n');
            cout << "Opcion invalida. Ingrese un numero del 1 al 7." << endl;
            continue;
        }
        cin.ignore(numeric_limits<streamsize>::max(), '\n');

        switch (opcion) {
            case 1:
                menuProductos();
                break;

            case 2:
                adrian_menuClientes();
                break;

            case 3:
                adrian_menuProveedores();
                break;

            case 4:
                adrian_menuCompras();
                break;

            case 5:
                luis_registrarVenta();
                break;

            case 6:
                luis_menuReportes();
                break;

            case 7:
                cout << "Saliendo del sistema..." << endl;
                break;

            default:
                cout << "Opcion incorrecta. Seleccione una opcion del 1 al 7." << endl;
                break;
        }

    } while (opcion != 7);

    return 0;
}