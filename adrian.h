#ifndef ADRIAN_H
#define ADRIAN_H

#include <iostream>
#include <fstream>
#include <cstring>
#include <string>

using namespace std;

struct Producto {
    char codigo[15];
    char nombre[50];
    char categoria[30];
    char descripcion[100];
    float precioCompra;
    float precioVenta;
    int cantidad;
    char fechaVencimiento[15];
    bool eliminado;
};

struct Cliente {
    char ci[15];
    char nombres[40];
    char apellidos[40];
    char telefono[20];
    char direccion[80];
    bool eliminado;
};

struct Proveedor {
    char codigo[15];
    char nombre[60];
    char telefono[20];
    char direccion[80];
    bool eliminado;
};

struct Compra {
    int numeroCompra;
    char codigoProveedor[15];
    char fechaCompra[15];
    float total;
};

struct DetalleCompra {
    int numeroCompra;
    char codigoProducto[15];
    int cantidadComprada;
    float precioCompraUnitario;
    float subtotal;
};


void adrian_limpiar() {
    cin.ignore();
}

bool adrian_existeCliente(string ci) {
    Cliente c;
    ifstream archivo("CLIENTES.BIN", ios::binary);

    while (archivo.read((char*)&c, sizeof(Cliente))) {
        if (string(c.ci) == ci && c.eliminado == false) {
            return true;
        }
    }
    return false;
}

bool adrian_existeProveedor(string codigo) {
    Proveedor p;
    ifstream archivo("PROVEEDORES.BIN", ios::binary);

    while (archivo.read((char*)&p, sizeof(Proveedor))) {
        if (string(p.codigo) == codigo && p.eliminado == false) {
            return true;
        }
    }
    return false;
}

bool adrian_existeProducto(string codigo) {
    Producto p;
    ifstream archivo("PRODUCTOS.BIN", ios::binary);

    while (archivo.read((char*)&p, sizeof(Producto))) {
        if (string(p.codigo) == codigo && p.eliminado == false) {
            return true;
        }
    }
    return false;
}

int adrian_nuevaCompra() {
    Compra c;
    int mayor = 0;
    ifstream archivo("COMPRAS.BIN", ios::binary);

    while (archivo.read((char*)&c, sizeof(Compra))) {
        if (c.numeroCompra > mayor) {
            mayor = c.numeroCompra;
        }
    }
    return mayor + 1;
}
//clientes

void adrian_registrarCliente() {
    Cliente c;

    cout << "\n--- REGISTRAR CLIENTE ---\n";
    cout << "CI: ";
    cin.getline(c.ci, 15);

    if (adrian_existeCliente(c.ci)) {
        cout << "Ya existe un cliente con esa CI.";
        return;
    }

    cout << "Nombres: ";
    cin.getline(c.nombres, 40);
    cout << "Apellidos: ";
    cin.getline(c.apellidos, 40);
    cout << "Telefono: ";
    cin.getline(c.telefono, 20);
    cout << "Direccion: ";
    cin.getline(c.direccion, 80);

    c.eliminado = false;

    ofstream archivo("CLIENTES.BIN", ios::binary | ios::app);
    if (archivo) {
        archivo.write((char*)&c, sizeof(Cliente));
        cout << "Cliente registrado.\n";
    } else {
        cout << "Error al abrir CLIENTES.BIN.\n";
    }
}

void adrian_listarClientes() {
    Cliente c;
    bool encontrado = false;
    ifstream archivo("CLIENTES.BIN", ios::binary);

    cout << "\n--- CLIENTES REGISTRADOS ---\n";
    while (archivo.read((char*)&c, sizeof(Cliente))) {
        if (c.eliminado == false) {
            encontrado = true;
            cout << "\nCI: " << c.ci;
            cout << "\nNombre: " << c.nombres << " " << c.apellidos;
            cout << "\nTelefono: " << c.telefono;
            cout << "\nDireccion: " << c.direccion << "\n";
        }
    }

    if (encontrado == false) {
        cout << "No hay clientes registrados.\n";
    }
}

void adrian_buscarCliente() {
    Cliente c;
    string ci;
    bool encontrado = false;

    cout << "Ingrese la CI: ";
    getline(cin, ci);

    ifstream archivo("CLIENTES.BIN", ios::binary);
    while (archivo.read((char*)&c, sizeof(Cliente))) {
        if (string(c.ci) == ci && c.eliminado == false) {
            encontrado = true;
            cout << "\nCI: " << c.ci;
            cout << "\nNombre: " << c.nombres << " " << c.apellidos;
            cout << "\nTelefono: " << c.telefono;
            cout << "\nDireccion: " << c.direccion << "\n";
        }
    }

    if (encontrado == false) {
        cout << "Cliente no encontrado.\n";
    }
}

void adrian_modificarCliente() {
    Cliente c;
    string ci;
    bool encontrado = false;

    cout << "CI del cliente que desea modificar: ";
    getline(cin, ci);

    fstream archivo("CLIENTES.BIN", ios::binary | ios::in | ios::out);

    while (archivo.read((char*)&c, sizeof(Cliente))) {
        if (string(c.ci) == ci && c.eliminado == false) {
            encontrado = true;

            cout << "Nuevos nombres: ";
            cin.getline(c.nombres, 40);
            cout << "Nuevos apellidos: ";
            cin.getline(c.apellidos, 40);
            cout << "Nuevo telefono: ";
            cin.getline(c.telefono, 20);
            cout << "Nueva direccion: ";
            cin.getline(c.direccion, 80);

            archivo.seekp(-sizeof(Cliente), ios::cur);
            archivo.write((char*)&c, sizeof(Cliente));
            cout << "Cliente modificado.\n";
            return;
        }
    }

    if (encontrado == false) {
        cout << "Cliente no encontrado.\n";
    }
}

void adrian_eliminarCliente() {
    Cliente c;
    string ci;
    bool encontrado = false;

    cout << "CI del cliente que desea eliminar: ";
    getline(cin, ci);

    fstream archivo("CLIENTES.BIN", ios::binary | ios::in | ios::out);

    while (archivo.read((char*)&c, sizeof(Cliente))) {
        if (string(c.ci) == ci && c.eliminado == false) {
            encontrado = true;
            c.eliminado = true;

            archivo.seekp(-sizeof(Cliente), ios::cur);
            archivo.write((char*)&c, sizeof(Cliente));
            cout << "Cliente eliminado.\n";
            return;
        }
    }

    if (encontrado == false) {
        cout << "Cliente no encontrado.\n";
    }
}

void adrian_menuClientes() {
    int opcion;

    do {
        cout << "\n===== GESTION DE CLIENTES =====\n";
        cout << "1. Registrar\n";
        cout << "2. Listar\n";
        cout << "3. Buscar por CI\n";
        cout << "4. Modificar\n";
        cout << "5. Eliminar\n";
        cout << "0. Volver\n";
        cout << "Opcion: ";
        cin >> opcion;
        adrian_limpiar();

        switch (opcion) {
            case 1: adrian_registrarCliente(); break;
            case 2: adrian_listarClientes(); break;
            case 3: adrian_buscarCliente(); break;
            case 4: adrian_modificarCliente(); break;
            case 5: adrian_eliminarCliente(); break;
            case 0: break;
            default: cout << "Opcion incorrecta.\n";
        }
    } while (opcion != 0);
}

//proveedores

void adrian_registrarProveedor() {
    Proveedor p;

    cout << "\n--- REGISTRAR PROVEEDOR ---\n";
    cout << "Codigo: ";
    cin.getline(p.codigo, 15);

    if (adrian_existeProveedor(p.codigo)) {
        cout << "Ya existe ese proveedor.\n";
        return;
    }

    cout << "Nombre o razon social: ";
    cin.getline(p.nombre, 60);
    cout << "Telefono: ";
    cin.getline(p.telefono, 20);
    cout << "Direccion: ";
    cin.getline(p.direccion, 80);

    p.eliminado = false;

    ofstream archivo("PROVEEDORES.BIN", ios::binary | ios::app);
    if (archivo) {
        archivo.write((char*)&p, sizeof(Proveedor));
        cout << "Proveedor registrado.\n";
    } else {
        cout << "Error al abrir PROVEEDORES.BIN.\n";
    }
}

void adrian_listarProveedores() {
    Proveedor p;
    bool encontrado = false;
    ifstream archivo("PROVEEDORES.BIN", ios::binary);

    cout << "\n--- PROVEEDORES REGISTRADOS ---\n";
    while (archivo.read((char*)&p, sizeof(Proveedor))) {
        if (p.eliminado == false) {
            encontrado = true;
            cout << "\nCodigo: " << p.codigo;
            cout << "\nNombre: " << p.nombre;
            cout << "\nTelefono: " << p.telefono;
            cout << "\nDireccion: " << p.direccion << "\n";
        }
    }

    if (encontrado == false) {
        cout << "No hay proveedores registrados.\n";
    }
}

void adrian_buscarProveedor() {
    Proveedor p;
    string codigo;
    bool encontrado = false;

    cout << "Codigo del proveedor: ";
    getline(cin, codigo);

    ifstream archivo("PROVEEDORES.BIN", ios::binary);
    while (archivo.read((char*)&p, sizeof(Proveedor))) {
        if (string(p.codigo) == codigo && p.eliminado == false) {
            encontrado = true;
            cout << "\nCodigo: " << p.codigo;
            cout << "\nNombre: " << p.nombre;
            cout << "\nTelefono: " << p.telefono;
            cout << "\nDireccion: " << p.direccion << "\n";
        }
    }

    if (encontrado == false) {
        cout << "Proveedor no encontrado.\n";
    }
}

void adrian_modificarProveedor() {
    Proveedor p;
    string codigo;
    bool encontrado = false;

    cout << "Codigo del proveedor que desea modificar: ";
    getline(cin, codigo);

    fstream archivo("PROVEEDORES.BIN", ios::binary | ios::in | ios::out);

    while (archivo.read((char*)&p, sizeof(Proveedor))) {
        if (string(p.codigo) == codigo && p.eliminado == false) {
            encontrado = true;

            cout << "Nuevo nombre: ";
            cin.getline(p.nombre, 60);
            cout << "Nuevo telefono: ";
            cin.getline(p.telefono, 20);
            cout << "Nueva direccion: ";
            cin.getline(p.direccion, 80);

            archivo.seekp(-sizeof(Proveedor), ios::cur);
            archivo.write((char*)&p, sizeof(Proveedor));
            cout << "Proveedor modificado.\n";
            return;
        }
    }

    if (encontrado == false) {
        cout << "Proveedor no encontrado.\n";
    }
}

void adrian_eliminarProveedor() {
    Proveedor p;
    string codigo;
    bool encontrado = false;

    cout << "Codigo del proveedor que desea eliminar: ";
    getline(cin, codigo);

    fstream archivo("PROVEEDORES.BIN", ios::binary | ios::in | ios::out);

    while (archivo.read((char*)&p, sizeof(Proveedor))) {
        if (string(p.codigo) == codigo && p.eliminado == false) {
            encontrado = true;
            p.eliminado = true;

            archivo.seekp(-sizeof(Proveedor), ios::cur);
            archivo.write((char*)&p, sizeof(Proveedor));
            cout << "Proveedor eliminado.\n";
            return;
        }
    }

    if (encontrado == false) {
        cout << "Proveedor no encontrado.\n";
    }
}

void adrian_menuProveedores() {
    int opcion;

    do {
        cout << "\n===== GESTION DE PROVEEDORES =====\n";
        cout << "1. Registrar\n";
        cout << "2. Listar\n";
        cout << "3. Buscar por codigo\n";
        cout << "4. Modificar\n";
        cout << "5. Eliminar\n";
        cout << "0. Volver\n";
        cout << "Opcion: ";
        cin >> opcion;
        adrian_limpiar();

        switch (opcion) {
            case 1: adrian_registrarProveedor(); break;
            case 2: adrian_listarProveedores(); break;
            case 3: adrian_buscarProveedor(); break;
            case 4: adrian_modificarProveedor(); break;
            case 5: adrian_eliminarProveedor(); break;
            case 0: break;
            default: cout << "Opcion incorrecta.\n";
        }
    } while (opcion != 0);
}

void adrian_registrarCompra() {
    Compra c;
    DetalleCompra detalles[50];
    int cantidadDetalles = 0;
    char respuesta;

    cout << "\n--- REGISTRAR COMPRA ---\n";
    cout << "Codigo del proveedor: ";
    cin.getline(c.codigoProveedor, 15);

    if (adrian_existeProveedor(c.codigoProveedor) == false) {
        cout << "El proveedor no existe.\n";
        return;
    }

    c.numeroCompra = adrian_nuevaCompra();

    cout << "Fecha de compra (DD/MM/AAAA): ";
    cin.getline(c.fechaCompra, 15);

    c.total = 0;

    do {
        cout << "Codigo del producto: ";
        cin.getline(detalles[cantidadDetalles].codigoProducto, 15);

        if (adrian_existeProducto(detalles[cantidadDetalles].codigoProducto) == false) {
            cout << "El producto no existe.";
        } else {
            cout << "Cantidad comprada: ";
            cin >> detalles[cantidadDetalles].cantidadComprada;
            cout << "Precio de compra unitario: ";
            cin >> detalles[cantidadDetalles].precioCompraUnitario;
            adrian_limpiar();

            if (detalles[cantidadDetalles].cantidadComprada > 0 &&detalles[cantidadDetalles].precioCompraUnitario >= 0) {

                detalles[cantidadDetalles].numeroCompra = c.numeroCompra;
                detalles[cantidadDetalles].subtotal =detalles[cantidadDetalles].cantidadComprada *detalles[cantidadDetalles].precioCompraUnitario;

                c.total = c.total + detalles[cantidadDetalles].subtotal;
                cantidadDetalles++;

                cout << "Producto agregado.\n";
            } else {
                cout << "Cantidad o precio incorrecto.\n";
            }
        }

        if (cantidadDetalles < 50) {
            cout << "Desea agregar otro producto? (S/N): ";
            cin >> respuesta;
            adrian_limpiar();
        } else {
            cout << "Se alcanzo el limite de 50 productos por compra.\n";
            respuesta = 'N';
        }

    } while ((respuesta == 'S' || respuesta == 's') && cantidadDetalles < 50);

    if (cantidadDetalles == 0) {
        cout << "No se registro la compra porque no tiene productos.";
        return;
    }
    ofstream archivoCompra("COMPRAS.BIN", ios::binary | ios::app);
    ofstream archivoDetalle("DETALLECOMPRA.BIN", ios::binary | ios::app);

    if (!archivoCompra || !archivoDetalle) {
        cout << "Error al abrir los archivos de compras.\n";
        return;
    }

    archivoCompra.write((char*)&c, sizeof(Compra));

    for (int i = 0; i < cantidadDetalles; i++) {
        archivoDetalle.write((char*)&detalles[i], sizeof(DetalleCompra));
    }

    archivoCompra.close();
    archivoDetalle.close();


    cout << "Compra registrada correctamente.\n";
    cout << "Numero de compra: " << c.numeroCompra << "\n";
    cout << "Total: Bs " << c.total << "\n";
}

void adrian_listarCompras() {
    Compra c;
    Proveedor p;
    bool encontrado = false;

    ifstream archivo("COMPRAS.BIN", ios::binary);

    cout << "\n--- COMPRAS REGISTRADAS ---\n";

    while (archivo.read((char*)&c, sizeof(Compra))) {
        encontrado = true;
        cout << "\nNumero de compra: " << c.numeroCompra;
        cout << "\nCodigo del proveedor: " << c.codigoProveedor;

        ifstream archivoProveedor("PROVEEDORES.BIN", ios::binary);
        bool proveedorEncontrado = false;
        while (archivoProveedor.read((char*)&p, sizeof(Proveedor)) && proveedorEncontrado == false) {
            if (string(p.codigo) == c.codigoProveedor) {
                cout << "\nProveedor: " << p.nombre;
                proveedorEncontrado = true;
            }
        }

        cout << "\nFecha: " << c.fechaCompra;
        cout << "\nTotal: Bs " << c.total << "\n";
    }

    if (encontrado == false) {
        cout << "No hay compras registradas.\n";
    }
}

void adrian_detalleCompra() {
    int numero;
    Compra c;
    DetalleCompra d;
    Producto p;
    bool existe = false;
    bool encontrado = false;

    cout << "Numero de compra: ";
    cin >> numero;
    adrian_limpiar();

    ifstream archivoCompra("COMPRAS.BIN", ios::binary);
    while (archivoCompra.read((char*)&c, sizeof(Compra)) && existe == false) {
        if (c.numeroCompra == numero) {
            existe = true;
        }
    }

    if (existe == false) {
        cout << "Compra no encontrada.\n";
        return;
    }

    cout << "\n--- DETALLE DE LA COMPRA ---\n";
    ifstream archivoDetalle("DETALLECOMPRA.BIN", ios::binary);

    while (archivoDetalle.read((char*)&d, sizeof(DetalleCompra))) {
        if (d.numeroCompra == numero) {
            encontrado = true;
            cout << "\nCodigo del producto: " << d.codigoProducto;

            ifstream archivoProducto("PRODUCTOS.BIN", ios::binary);
            bool productoEncontrado = false;
            while (archivoProducto.read((char*)&p, sizeof(Producto)) && productoEncontrado == false) {
                if (string(p.codigo) == d.codigoProducto) {
                    cout << "\nNombre: " << p.nombre;
                    productoEncontrado = true;
                }
            }

            cout << "Cantidad: " << d.cantidadComprada;
            cout << "Precio unitario: Bs " << d.precioCompraUnitario;
            cout << "Subtotal: Bs " << d.subtotal << "\n";
        }
    }

    if (encontrado == false) {
        cout << "No se encontraron detalles.";
    }
}

void adrian_menuCompras() {
    int opcion;

    do {
        cout << "\n===== COMPRAS A PROVEEDORES =====\n";
        cout << "1. Registrar compra\n";
        cout << "2. Listar compras\n";
        cout << "3. Consultar detalle de compra\n";
        cout << "0. Volver\n";
        cout << "Opcion: ";
        cin >> opcion;
        adrian_limpiar();

        switch (opcion) {
            case 1: adrian_registrarCompra(); break;
            case 2: adrian_listarCompras(); break;
            case 3: adrian_detalleCompra(); break;
            case 0: break;
            default: cout << "Opcion incorrecta.";
        }
    } while (opcion != 0);
}


#endif
