#ifndef NATALIA_H
#define NATALIA_H

#include <fstream>
#include <iostream>
#include <string>
#include <cstring>
#include <cstdio>
#include "estructuras.h"

using namespace std;

void registrarMovimiento(string operacion, string detalle);
void registrarProducto();
void listarProductos();
void buscarProductoPorCodigo(string codigoBuscado);
void buscarProductoPorNombre(string nombreBuscado);
void modificarProducto(string codigoBuscado);
void eliminarProductoLogico(string codigoBuscado);
void eliminarProductoFisico();
void consultarCantidadDisponible(string codigoBuscado);
void consultarFechasVencimiento();
void consultarStockBajo(int limiteStock);
void consultarProximosAVencer(int diaAct, int mesAct, int anioAct, int diasVentana);
void menuProductos();

void escribirBinario(ostream& archivo, Producto& producto) {
    char buffer[sizeof(Producto)];
    memcpy(buffer, &producto, sizeof(Producto));
    archivo.write(buffer, sizeof(Producto));
}

bool leerBinario(istream& archivo, Producto& producto) {
    char buffer[sizeof(Producto)];
    archivo.read(buffer, sizeof(Producto));
    if (archivo.gcount() != sizeof(Producto)) {
        return false;
    }
    memcpy(&producto, buffer, sizeof(Producto));
    return true;
}

void registrarMovimiento(string operacion, string detalle) {
    ofstream archivo("MOVIMIENTOS.TXT", ios::app);
    if (archivo.is_open()) {
        archivo << operacion << "," << detalle << endl;
        archivo.close();
    }
}

string leerLinea(string mensaje) {
    cout << mensaje;
    string texto;
    getline(cin, texto);
    return texto;
}

bool convertirEntero(string texto, int& valor) {
    if (texto.empty()) {
        return false;
    }

    int largo = (int)texto.size();
    int posicion = 0;
    bool negativo = false;

    if (texto[0] == '-') {
        negativo = true;
        posicion = 1;
    }

    if (posicion == largo) {
        return false;
    }

    int numero = 0;
    bool valido = true;

    while (posicion < largo && valido) {
        char caracter = texto[posicion];
        if (caracter < '0' || caracter > '9') {
            valido = false;
        } else {
            numero = numero * 10 + (caracter - '0');
            posicion = posicion + 1;
        }
    }

    if (!valido) {
        return false;
    }

    if (negativo) {
        numero = -numero;
    }

    valor = numero;
    return true;
}

bool convertirFlotante(string texto, float& valor) {
    if (texto.empty()) {
        return false;
    }

    int largo = (int)texto.size();
    int posicion = 0;
    bool negativo = false;

    if (texto[0] == '-') {
        negativo = true;
        posicion = 1;
    }

    if (posicion == largo) {
        return false;
    }

    float numero = 0.0f;
    bool hayDigito = false;

    while (posicion < largo && texto[posicion] >= '0' && texto[posicion] <= '9') {
        numero = numero * 10.0f + (texto[posicion] - '0');
        hayDigito = true;
        posicion = posicion + 1;
    }

    if (posicion < largo && texto[posicion] == '.') {
        posicion = posicion + 1;
        float divisor = 10.0f;
        while (posicion < largo && texto[posicion] >= '0' && texto[posicion] <= '9') {
            numero = numero + (texto[posicion] - '0') / divisor;
            divisor = divisor * 10.0f;
            hayDigito = true;
            posicion = posicion + 1;
        }
    }

    if (hayDigito == false || posicion != largo) {
        return false;
    }

    if (negativo) {
        numero = -numero;
    }

    valor = numero;
    return true;
}

string leerTextoValidado(string mensaje, int maxLongitud, bool obligatorio) {
    string texto;
    bool valido = false;

    while (!valido) {
        texto = leerLinea(mensaje);
        if (obligatorio && texto.empty()) {
            cout << " Campo obligatorio: no puede quedar vacio." << endl;
        } else if ((int)texto.size() > maxLongitud) {
            cout << " Demasiado largo: maximo " << maxLongitud
                 << " caracteres (ingresaste " << texto.size() << ")." << endl;
        } else {
            valido = true;
        }
    }

    return texto;
}

int leerEnteroValidado(string mensaje, int minimo, int maximo) {
    int valor = 0;
    bool valido = false;

    while (!valido) {
        string texto = leerLinea(mensaje);
        if (!convertirEntero(texto, valor)) {
            cout << " Debe ser un numero entero. Intenta otra vez." << endl;
        } else if (valor < minimo || valor > maximo) {
            cout << " Fuera de rango: debe estar entre " << minimo << " y " << maximo << "." << endl;
        } else {
            valido = true;
        }
    }

    return valor;
}

float leerFlotanteValidado(string mensaje, float minimo, float maximo) {
    float valor = 0.0f;
    bool valido = false;

    while (!valido) {
        string texto = leerLinea(mensaje);
        if (!convertirFlotante(texto, valor)) {
            cout << " Debe ser un numero valido con punto decimal." << endl;
        } else if (valor < minimo || valor > maximo) {
            cout << " Fuera de rango: debe estar entre " << minimo << " y " << maximo << "." << endl;
        } else {
            valido = true;
        }
    }

    return valor;
}

bool existeCodigo(string codigo) {
    ifstream archivo("PRODUCTOS.BIN", ios::binary | ios::in);
    if (!archivo.is_open()) {
        return false;
    }

    Producto producto;
    bool existe = false;

    while (!existe && leerBinario(archivo, producto)) {
        if (string(producto.codigo) == codigo) {
            existe = true;
        }
    }

    archivo.close();
    return existe;
}

void registrarProducto() {
    Producto producto;
    producto.eliminado = false;

    cout << endl << "-- NUEVO PRODUCTO --" << endl;

    string codigo;
    bool codigoValido = false;
    while (!codigoValido) {
        codigo = leerTextoValidado("Codigo (max 14): ", sizeof(producto.codigo) - 1, true);
        if (existeCodigo(codigo)) {
            cout << "Ya existe un producto con ese codigo. Usa uno distinto." << endl;
        } else {
            codigoValido = true;
        }
    }

    strncpy(producto.codigo, codigo.c_str(), sizeof(producto.codigo) - 1);
    producto.codigo[sizeof(producto.codigo) - 1] = '\0';

    string nombre = leerTextoValidado("Nombre (max 49): ", sizeof(producto.nombre) - 1, true);
    strncpy(producto.nombre, nombre.c_str(), sizeof(producto.nombre) - 1);
    producto.nombre[sizeof(producto.nombre) - 1] = '\0';

    string categoria = leerTextoValidado("Categoria (max 29): ", sizeof(producto.categoria) - 1, true);
    strncpy(producto.categoria, categoria.c_str(), sizeof(producto.categoria) - 1);
    producto.categoria[sizeof(producto.categoria) - 1] = '\0';

    string descripcion = leerTextoValidado("Descripcion (max 99): ", sizeof(producto.descripcion) - 1, false);
    strncpy(producto.descripcion, descripcion.c_str(), sizeof(producto.descripcion) - 1);
    producto.descripcion[sizeof(producto.descripcion) - 1] = '\0';

    producto.precioCompra = leerFlotanteValidado("Precio de compra: ", 0.0f, 1000000.0f);
    producto.precioVenta = leerFlotanteValidado("Precio de venta: ", 0.0f, 1000000.0f);
    producto.cantidad = leerEnteroValidado("Cantidad disponible: ", 0, 1000000);

    int dia = leerEnteroValidado("Dia de vencimiento (1-31): ", 1, 31);
    int mes = leerEnteroValidado("Mes de vencimiento (1-12): ", 1, 12);
    int anio = leerEnteroValidado("Anio de vencimiento (2000-2100): ", 2000, 2100);


    sprintf(producto.fechaVencimiento, "%04d-%02d-%02d", anio, mes, dia);

    ofstream archivo("PRODUCTOS.BIN", ios::binary | ios::app);
    if (!archivo.is_open()) {
        cout << "No se pudo abrir PRODUCTOS.BIN para guardar el producto." << endl;
    } else {
        escribirBinario(archivo, producto);
        archivo.close();
        registrarMovimiento("Registro", producto.codigo);

        cout << "Producto registrado: " << producto.nombre
             << " (" << producto.codigo << "), stock " << producto.cantidad << "." << endl;
    }
}

void listarProductos() {
    ifstream archivo("PRODUCTOS.BIN", ios::binary | ios::in);
    if (!archivo.is_open()) {
        cout << "No se pudo abrir PRODUCTOS.BIN" << endl;
    } else {
        Producto producto;
        bool hay = false;
        cout << "Codigo\tNombre\tCategoria\tDescripcion\tPrecioCompra\tPrecioVenta\tStock\tVencimiento" << endl;

        while (leerBinario(archivo, producto)) {
            if (!producto.eliminado) {
                hay = true;
                cout << producto.codigo << "\t" << producto.nombre << "\t"
                     << producto.categoria << "\t" << producto.descripcion << "\t"
                     << producto.precioCompra << "\t" << producto.precioVenta << "\t"
                     << producto.cantidad << "\t" << producto.fechaVencimiento << endl;
            }
        }

        archivo.close();
        if (!hay) {
            cout << "No hay productos activos registrados." << endl;
        }
    }
}

void buscarProductoPorCodigo(string codigoBuscado) {
    ifstream archivo("PRODUCTOS.BIN", ios::binary | ios::in);
    if (!archivo.is_open()) {
        cout << "No se pudo abrir PRODUCTOS.BIN" << endl;
    } else {
        Producto producto;
        bool encontrado = false;

        while (!encontrado && leerBinario(archivo, producto)) {
            if (string(producto.codigo) == codigoBuscado && !producto.eliminado) {
                cout << "Producto encontrado: " << producto.nombre
                     << " | PrecioVenta: " << producto.precioVenta
                     << " | Stock: " << producto.cantidad << endl;
                encontrado = true;
            }
        }

        archivo.close();
        if (!encontrado) {
            cout << "Producto no encontrado: " << codigoBuscado << endl;
        }
    }
}

void buscarProductoPorNombre(string nombreBuscado) {
    ifstream archivo("PRODUCTOS.BIN", ios::binary | ios::in);
    if (!archivo.is_open()) {
        cout << "No se pudo abrir PRODUCTOS.BIN" << endl;
    } else {
        Producto producto;
        bool encontrado = false;

        while (!encontrado && leerBinario(archivo, producto)) {
            string nombreProducto(producto.nombre);
            if (!producto.eliminado && !nombreProducto.empty() &&
                nombreProducto.find(nombreBuscado) != string::npos) {
                cout << "Producto encontrado por nombre: " << producto.nombre << endl;
                encontrado = true;
            }
        }

        archivo.close();
        if (!encontrado) {
            cout << "Producto no encontrado por nombre: " << nombreBuscado << endl;
        }
    }
}

void modificarProducto(string codigoBuscado) {
    fstream archivo("PRODUCTOS.BIN", ios::binary | ios::in | ios::out);
    if (!archivo.is_open()) {
        cout << "No se pudo abrir PRODUCTOS.BIN para modificar" << endl;
    } else {
        Producto producto;
        bool encontrado = false;

        while (!encontrado && leerBinario(archivo, producto)) {
            if (string(producto.codigo) == codigoBuscado) {
                encontrado = true;
                if (producto.eliminado) {
                    cout << "El producto " << producto.codigo << " esta eliminado; no se puede modificar." << endl;
                } else {
                    cout << endl << "Producto encontrado: " << producto.nombre << " (" << producto.codigo << ")" << endl;
                    cout << "Actual -> precioCompra=" << producto.precioCompra
                         << ", precioVenta=" << producto.precioVenta
                         << ", stock=" << producto.cantidad << endl;

                    producto.precioCompra = leerFlotanteValidado("Nuevo precio de compra: ", 0.0f, 1000000.0f);
                    producto.precioVenta = leerFlotanteValidado("Nuevo precio de venta: ", 0.0f, 1000000.0f);
                    producto.cantidad = leerEnteroValidado("Nueva cantidad disponible: ", 0, 1000000);

                    archivo.seekp(-(long)sizeof(Producto), ios::cur);
                    escribirBinario(archivo, producto);
                    registrarMovimiento("Modificacion", producto.codigo);
                    cout << "Producto modificado: " << producto.nombre
                         << " (precioCompra " << producto.precioCompra
                         << ", precioVenta " << producto.precioVenta
                         << ", stock " << producto.cantidad << ")." << endl;
                }
            }
        }

        archivo.close();
        if (!encontrado) {
            cout << "Producto no encontrado para modificar: " << codigoBuscado << endl;
        }
    }
}

void eliminarProductoLogico(string codigoBuscado) {
    fstream archivo("PRODUCTOS.BIN", ios::binary | ios::in | ios::out);
    if (!archivo.is_open()) {
        cout << "No se pudo abrir PRODUCTOS.BIN para eliminar logicamente" << endl;
    } else {
        Producto producto;
        bool encontrado = false;

        while (!encontrado && leerBinario(archivo, producto)) {
            if (string(producto.codigo) == codigoBuscado && !producto.eliminado) {
                encontrado = true;
                producto.eliminado = true;
                archivo.seekp(-(long)sizeof(Producto), ios::cur);
                escribirBinario(archivo, producto);
                registrarMovimiento("BajaLogica", producto.codigo);
                cout << "Producto eliminado logicamente: " << producto.codigo << endl;
            }
        }

        archivo.close();
        if (!encontrado) {
            cout << "Producto no encontrado para eliminar: " << codigoBuscado << endl;
        }
    }
}

void eliminarProductoFisico() {
    ifstream original("PRODUCTOS.BIN", ios::binary | ios::in);
    if (!original.is_open()) {
        cout << "No se pudo abrir PRODUCTOS.BIN para compactar" << endl;
    } else {
        ofstream temporal("TEMP.BIN", ios::binary | ios::out | ios::trunc);
        if (!temporal.is_open()) {
            cout << "No se pudo crear TEMP.BIN para compactar" << endl;
            original.close();
        } else {
            Producto producto;
            while (leerBinario(original, producto)) {
                if (!producto.eliminado) {
                    escribirBinario(temporal, producto);
                }
            }

            temporal.close();
            original.close();
            remove("PRODUCTOS.BIN");
            rename("TEMP.BIN", "PRODUCTOS.BIN");
            registrarMovimiento("Compactacion", "PRODUCTOS.BIN");
            cout << "Eliminacion fisica completada" << endl;
        }
    }
}

void consultarCantidadDisponible(string codigoBuscado) {
    ifstream archivo("PRODUCTOS.BIN", ios::binary | ios::in);
    if (!archivo.is_open()) {
        cout << "No se pudo abrir PRODUCTOS.BIN" << endl;
    } else {
        Producto producto;
        bool encontrado = false;

        while (!encontrado && leerBinario(archivo, producto)) {
            if (string(producto.codigo) == codigoBuscado && !producto.eliminado) {
                cout << "Producto: " << producto.nombre
                     << " | Cantidad disponible: " << producto.cantidad << endl;
                encontrado = true;
            }
        }

        archivo.close();
        if (!encontrado) {
            cout << "Producto no encontrado: " << codigoBuscado << endl;
        }
    }
}

void consultarFechasVencimiento() {
    ifstream archivo("PRODUCTOS.BIN", ios::binary | ios::in);
    if (!archivo.is_open()) {
        cout << "No se pudo abrir PRODUCTOS.BIN" << endl;
    } else {
        Producto producto;
        bool hay = false;
        cout << "Codigo\tNombre\tFecha de vencimiento" << endl;

        while (leerBinario(archivo, producto)) {
            if (!producto.eliminado) {
                hay = true;
                cout << producto.codigo << "\t" << producto.nombre << "\t"
                     << producto.fechaVencimiento << endl;
            }
        }

        archivo.close();
        if (!hay) {
            cout << "No hay fechas de vencimiento para mostrar." << endl;
        }
    }
}

void consultarStockBajo(int limiteStock) {
    ifstream archivo("PRODUCTOS.BIN", ios::binary | ios::in);
    if (!archivo.is_open()) {
        cout << "No se pudo abrir PRODUCTOS.BIN" << endl;
    } else {
        Producto producto;
        bool hay = false;

        while (leerBinario(archivo, producto)) {
            if (!producto.eliminado && producto.cantidad <= limiteStock) {
                hay = true;
                cout << "ALERTA STOCK BAJO: " << producto.nombre
                     << " -> " << producto.cantidad << endl;
            }
        }

        archivo.close();
        if (!hay) {
            cout << "No hay productos con stock bajo." << endl;
        }
    }
}

int diasTranscurridos(int dia, int mes, int anio) {
    int diasMes[12] = {31, 28, 31, 30, 31, 30, 31, 31, 30, 31, 30, 31};
    int total = anio * 365;

    for (int m = 1; m < mes; m++) {
        total = total + diasMes[m - 1];
    }

    total = total + dia;
    if (mes > 2) {
        bool bisiesto = (anio % 4 == 0 && anio % 100 != 0) || (anio % 400 == 0);
        if (bisiesto) {
            total = total + 1;
        }
    }

    return total;
}

int diferenciaDias(int dia1, int mes1, int anio1, int dia2, int mes2, int anio2) {
    return diasTranscurridos(dia2, mes2, anio2) - diasTranscurridos(dia1, mes1, anio1);
}

bool convertirFechaTexto(char fecha[], int& dia, int& mes, int& anio) {
    string texto = fecha;
    if (texto.size() != 10 || texto[4] != '-' || texto[7] != '-') {
        return false;
    }

    string textoAnio = texto.substr(0, 4);
    string textoMes = texto.substr(5, 2);
    string textoDia = texto.substr(8, 2);

    if (!convertirEntero(textoAnio, anio) ||
        !convertirEntero(textoMes, mes) ||
        !convertirEntero(textoDia, dia)) {
        return false;
    }

    if (dia < 1 || dia > 31 || mes < 1 || mes > 12 || anio < 2000 || anio > 2100) {
        return false;
    }

    return true;
}

void consultarProximosAVencer(int diaAct, int mesAct, int anioAct, int diasVentana) {
    ifstream archivo("PRODUCTOS.BIN", ios::binary | ios::in);
    if (!archivo.is_open()) {
        cout << "No se pudo abrir PRODUCTOS.BIN" << endl;
    } else {
        Producto producto;
        bool hay = false;

        while (leerBinario(archivo, producto)) {
            if (!producto.eliminado) {
                int dia = 0;
                int mes = 0;
                int anio = 0;

                if (convertirFechaTexto(producto.fechaVencimiento, dia, mes, anio)) {
                    int diferencia = diferenciaDias(diaAct, mesAct, anioAct, dia, mes, anio);
                    if (diferencia >= 0 && diferencia <= diasVentana) {
                        hay = true;
                        cout << "ALERTA PROXIMO A VENCER: " << producto.nombre
                             << " -> " << producto.fechaVencimiento << endl;
                    }
                }
            }
        }

        archivo.close();
        if (!hay) {
            cout << "No hay productos proximos a vencer dentro de ese periodo." << endl;
        }
    }
}

int leerOpcion(string mensaje) {
    int valor = 0;
    bool valido = false;

    while (!valido) {
        string texto = leerLinea(mensaje);
        if (cin.eof() && texto.empty()) {
            return 0;
        }
        if (convertirEntero(texto, valor)) {
            valido = true;
        } else {
            cout << "Entrada invalida. Ingrese un numero entero." << endl;
        }
    }

    return valor;
}

void esperarEnter() {
    cout << endl << "Presione Enter para continuar...";
    string dummy;
    getline(cin, dummy);
}

void ejecutarOpcion(int opcion) {
    switch (opcion) {
        case 1:
            registrarProducto();
            break;
        case 2:
            listarProductos();
            break;
        case 3: {
            int tipo = leerOpcion("Buscar por (1) codigo o (2) nombre: ");
            if (tipo == 1) {
                string codigo = leerLinea("Codigo a buscar: ");
                buscarProductoPorCodigo(codigo);
            } else if (tipo == 2) {
                string nombre = leerLinea("Nombre o parte del nombre: ");
                buscarProductoPorNombre(nombre);
            } else {
                cout << "Opcion de busqueda invalida." << endl;
            }
            break;
        }
        case 4: {
            string codigo = leerLinea("Codigo del producto a modificar: ");
            modificarProducto(codigo);
            break;
        }
        case 5: {
            string codigo = leerLinea("Codigo del producto a eliminar: ");
            eliminarProductoLogico(codigo);
            break;
        }
        case 6: {
            string codigo = leerLinea("Codigo a consultar: ");
            consultarCantidadDisponible(codigo);
            break;
        }
        case 7:
            consultarFechasVencimiento();
            break;
        case 8: {
            int dia = leerOpcion("Dia actual: ");
            int mes = leerOpcion("Mes actual: ");
            int anio = leerOpcion("Anio actual: ");
            int ventana = leerOpcion("Dias de ventana: ");
            consultarProximosAVencer(dia, mes, anio, ventana);
            break;
        }
        case 0:
            cout << "Saliendo..." << endl;
            break;
        default:
            cout << "Opcion invalida. Elija una opcion del menu." << endl;
            break;
    }
}

void menuProductos() {
    int opcion = -1;

    while (opcion != 0) {
        cout << endl << "=========== GESTION DE PRODUCTOS - FARMACIA CHAVEZ ===========" << endl;
        cout << "1. Registrar nuevo producto" << endl;
        cout << "2. Mostrar listado de productos" << endl;
        cout << "3. Buscar producto por codigo o nombre" << endl;
        cout << "4. Modificar informacion de producto" << endl;
        cout << "5. Eliminar producto" << endl;
        cout << "6. Consultar cantidad disponible" << endl;
        cout << "7. Consultar fechas de vencimiento" << endl;
        cout << "8. Identificar productos proximos a vencer" << endl;
        cout << "0. Salir" << endl;

        opcion = leerOpcion("Opcion: ");
        ejecutarOpcion(opcion);
        if (opcion != 0) {
            esperarEnter();
        }
    }
}


#endif
