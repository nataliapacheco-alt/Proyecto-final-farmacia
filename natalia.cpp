#include "natalia.h"

#include <fstream>
#include <iostream>
#include <string>
#include <cstring>
#include <cstdio>

using namespace std;

void escribirBinario(ostream& archivo, const Producto& producto){
    char buffer[sizeof(Producto)];
    memcpy(buffer, &producto, sizeof(Producto));
    archivo.write(buffer, sizeof(Producto));
}

bool leerBinario(istream& archivo, Producto& producto){
    char buffer[sizeof(Producto)];
    archivo.read(buffer, sizeof(Producto));
    if(archivo.gcount() != sizeof(Producto)){
        return false;
    }
    memcpy(&producto, buffer, sizeof(Producto));
    return true;
}

void registrarMovimiento(const string& operacion, const string& detalle){
    ofstream archivo("MOVIMIENTOS.TXT", ios::app);
    if(archivo.is_open()){
        archivo << operacion << "," << detalle << endl;
        archivo.close();
    }
}

string leerLinea(const string& mensaje){
    cout << mensaje;
    string texto;
    getline(cin, texto);
    return texto;
}

bool convertirEntero(const string& texto, int& valor){
    if(texto.empty()){
        return false;
    }
    int largo = (int)texto.size();
    int posicion = 0;
    bool negativo = false;
    if(texto[0] == '-'){
        negativo = true;
        posicion = 1;
    }
    if(posicion == largo){
        return false;
    }
    int numero = 0;
    bool valido = true;
    while(posicion < largo && valido){
        char caracter = texto[posicion];
        if(caracter < '0' || caracter > '9'){
            valido = false;
        }else{
            numero = numero * 10 + (caracter - '0');
            posicion = posicion + 1;
        }
    }
    if(!valido){
        return false;
    }
    if(negativo){
        numero = -numero;
    }
    valor = numero;
    return true;
}

bool convertirFlotante(const string& texto, float& valor){
    if(texto.empty()){
        return false;
    }
    int largo = (int)texto.size();
    int posicion = 0;
    bool negativo = false;
    if(texto[0] == '-'){
        negativo = true;
        posicion = 1;
    }
    if(posicion == largo){
        return false;
    }
    float numero = 0.0f;
    bool hayDigito = false;
    while(posicion < largo && texto[posicion] >= '0' && texto[posicion] <= '9'){
        numero = numero * 10.0f + (texto[posicion] - '0');
        hayDigito = true;
        posicion = posicion + 1;
    }
    if(posicion < largo && texto[posicion] == '.'){
        posicion = posicion + 1;
        float divisor = 10.0f;
        while(posicion < largo && texto[posicion] >= '0' && texto[posicion] <= '9'){
            numero = numero + (texto[posicion] - '0') / divisor;
            divisor = divisor * 10.0f;
            hayDigito = true;
            posicion = posicion + 1;
        }
    }
    if(hayDigito == false || posicion != largo){
        return false;
    }
    if(negativo){
        numero = -numero;
    }
    valor = numero;
    return true;
}

string leerTextoValidado(const string& mensaje, int maxLongitud, bool obligatorio){
    string texto;
    bool valido = false;
    while(!valido){
        texto = leerLinea(mensaje);
        if(obligatorio && texto.empty()){
            cout << " Campo obligatorio: no puede quedar vacio.\n";
        }else if((int)texto.size() > maxLongitud){
            cout << "  Demasiado largo: maximo " << maxLongitud
                 << " caracteres (ingresaste " << texto.size() << ").\n";
        }else{
            valido = true;
        }
    }
    return texto;
}

int leerEnteroValidado(const string& mensaje, int minimo, int maximo){
    int valor = 0;
    bool valido = false;
    while(!valido){
        string texto = leerLinea(mensaje);
        if(!convertirEntero(texto, valor)){
            cout << "  [!] Debe ser un numero entero (mira el ejemplo del mensaje). Intenta otra vez.\n";
        }else if(valor < minimo || valor > maximo){
            cout << "  [!] Fuera de rango: debe estar entre " << minimo << " y " << maximo << ".\n";
        }else{
            valido = true;
        }
    }
    return valor;
}

float leerFlotanteValidado(const string& mensaje, float minimo, float maximo){
    float valor = 0.0f;
    bool valido = false;
    while(!valido){
        string texto = leerLinea(mensaje);
        if(!convertirFlotante(texto, valor)){
            cout << "  [!] Debe ser un numero valido con punto decimal (mira el ejemplo del mensaje).\n";
        }else if(valor < minimo || valor > maximo){
            cout << "  [!] Fuera de rango: debe estar entre " << (int)minimo
                 << " y " << (int)maximo << ".\n";
        }else{
            valido = true;
        }
    }
    return valor;
}

bool existeCodigo(const string& codigo){
    ifstream archivo("PRODUCTOS.BIN", ios::binary | ios::in);
    if(!archivo.is_open()){
        return false;
    }
    Producto producto;
    bool existe = false;
    while(!existe && leerBinario(archivo, producto)){
        if(string(producto.codigo) == codigo){
            existe = true;
        }
    }
    archivo.close();
    return existe;
}

void registrarProducto(){
    Producto producto;
    producto.eliminado = false;

    cout << "\n-- Nuevo producto (los ejemplos entre parentesis son solo una guia) --\n";

    string codigo;
    bool codigoValido = false;
    while(!codigoValido){
        codigo = leerTextoValidado("Codigo (max 4, ej. P004): ", sizeof(producto.codigo) - 1, true);
        if(existeCodigo(codigo)){
            cout << "  [!] Ya existe un producto con el codigo '" << codigo << "'. Usa uno distinto.\n";
        }else{
            codigoValido = true;
        }
    }
    strncpy(producto.codigo, codigo.c_str(), sizeof(producto.codigo) - 1);
    producto.codigo[sizeof(producto.codigo) - 1] = '\0';

    string nombre = leerTextoValidado("Nombre (max 29, ej. Paracetamol): ", sizeof(producto.nombre) - 1, true);
    strncpy(producto.nombre, nombre.c_str(), sizeof(producto.nombre) - 1);
    producto.nombre[sizeof(producto.nombre) - 1] = '\0';

    string categoria = leerTextoValidado("Categoria (max 5, ej. Analg): ", sizeof(producto.categoria) - 1, true);
    strncpy(producto.categoria, categoria.c_str(), sizeof(producto.categoria) - 1);
    producto.categoria[sizeof(producto.categoria) - 1] = '\0';

    string descripcion = leerTextoValidado("Descripcion (max 49, ej. Dolor de cabeza): ", sizeof(producto.descripcion) - 1, false);
    strncpy(producto.descripcion, descripcion.c_str(), sizeof(producto.descripcion) - 1);
    producto.descripcion[sizeof(producto.descripcion) - 1] = '\0';

    producto.precioCompra = leerFlotanteValidado("PrecioCompra (ej. 10.5): ", 0.0f, 1000000.0f);
    producto.precioVenta = leerFlotanteValidado("PrecioVenta (ej. 15.5): ", 0.0f, 1000000.0f);
    producto.cantidadDisponible = leerEnteroValidado("CantidadDisponible (ej. 20): ", 0, 1000000);

    producto.fechaVencimiento.dia = leerEnteroValidado("DiaVencimiento (1-31, ej. 10): ", 1, 31);
    producto.fechaVencimiento.mes = leerEnteroValidado("MesVencimiento (1-12, ej. 12): ", 1, 12);
    producto.fechaVencimiento.anio = leerEnteroValidado("AnioVencimiento (2000-2100, ej. 2027): ", 2000, 2100);

    ofstream archivo("PRODUCTOS.BIN", ios::binary | ios::app);
    if(!archivo.is_open()){
        cout << " No se pudo abrir PRODUCTOS.BIN para guardar el producto.\n";
        return;
    }
    escribirBinario(archivo, producto);
    archivo.close();
    registrarMovimiento("Registro", producto.codigo);
    cout << " Producto registrado: " << producto.nombre
         << " (" << producto.codigo << "), stock " << producto.cantidadDisponible << ".\n";
}

void listarProductos(){
    ifstream archivo("PRODUCTOS.BIN", ios::binary | ios::in);
    if(!archivo.is_open()){
        cout << "No se pudo abrir PRODUCTOS.BIN\n";
        return;
    }
    Producto producto;
    cout << "Codigo\tNombre\tCategoria\tDescripcion\tPrecioCompra\tPrecioVenta\tStock\tVencimiento\n";
    while(leerBinario(archivo, producto)){
        if(!producto.eliminado){
            cout << producto.codigo << "\t" << producto.nombre << "\t" << producto.categoria << "\t"
                 << producto.descripcion << "\t" << producto.precioCompra << "\t" << producto.precioVenta << "\t"
                 << producto.cantidadDisponible << "\t" << producto.fechaVencimiento.dia << "/"
                 << producto.fechaVencimiento.mes << "/" << producto.fechaVencimiento.anio << "\n";
        }
    }
    archivo.close();
}

void buscarProductoPorCodigo(const string& codigoBuscado){
    ifstream archivo("PRODUCTOS.BIN", ios::binary | ios::in);
    if(!archivo.is_open()){
        cout << "No se pudo abrir PRODUCTOS.BIN\n";
        return;
    }
    Producto producto;
    bool encontrado = false;
    while(!encontrado && leerBinario(archivo, producto)){
        if(string(producto.codigo) == codigoBuscado){
            cout << "Producto encontrado: " << producto.nombre << " | PrecioVenta: " << producto.precioVenta << "\n";
            encontrado = true;
        }
    }
    archivo.close();
    if(!encontrado){
        cout << "Producto no encontrado: " << codigoBuscado << "\n";
    }
}

void buscarProductoPorNombre(const string& nombreBuscado){
    ifstream archivo("PRODUCTOS.BIN", ios::binary | ios::in);
    if(!archivo.is_open()){
        cout << "No se pudo abrir PRODUCTOS.BIN\n";
        return;
    }
    Producto producto;
    bool encontrado = false;
    while(!encontrado && leerBinario(archivo, producto)){
        string nombreProducto(producto.nombre);
        if(!nombreProducto.empty() && nombreProducto.find(nombreBuscado) != string::npos){
            cout << "Producto encontrado por nombre: " << producto.nombre << "\n";
            encontrado = true;
        }
    }
    archivo.close();
    if(!encontrado){
        cout << "Producto no encontrado por nombre: " << nombreBuscado << "\n";
    }
}

void modificarProducto(const string& codigoBuscado){
    fstream archivo("PRODUCTOS.BIN", ios::binary | ios::in | ios::out);
    if(!archivo.is_open()){
        cout << "No se pudo abrir PRODUCTOS.BIN para modificar\n";
        return;
    }
    Producto producto;
    bool encontrado = false;
    while(!encontrado && leerBinario(archivo, producto)){
        if(string(producto.codigo) == codigoBuscado){
            encontrado = true;
            if(producto.eliminado){
                cout << " El producto '" << producto.codigo << "' esta eliminado; no se puede modificar.\n";
            }else{
                cout << "\nProducto encontrado: " << producto.nombre << " (" << producto.codigo << ")\n";
                cout << "  Actual -> precioCompra=" << producto.precioCompra
                     << ", precioVenta=" << producto.precioVenta
                     << ", stock=" << producto.cantidadDisponible << "\n";
                producto.precioCompra = leerFlotanteValidado("Nuevo PrecioCompra (ej. 11.0): ", 0.0f, 1000000.0f);
                producto.precioVenta = leerFlotanteValidado("Nuevo PrecioVenta (ej. 16.0): ", 0.0f, 1000000.0f);
                producto.cantidadDisponible = leerEnteroValidado("Nueva CantidadDisponible (ej. 25): ", 0, 1000000);
                archivo.seekp(-(long)sizeof(Producto), ios::cur);
                escribirBinario(archivo, producto);
                registrarMovimiento("Modificacion", producto.codigo);
                cout << "  [OK] Producto modificado: " << producto.nombre
                     << " (precioCompra " << producto.precioCompra
                     << ", precioVenta " << producto.precioVenta
                     << ", stock " << producto.cantidadDisponible << ").\n";
            }
        }
    }
    archivo.close();
    if(!encontrado){
        cout << "Producto no encontrado para modificar: " << codigoBuscado << "\n";
    }
}

void eliminarProductoLogico(const string& codigoBuscado){
    fstream archivo("PRODUCTOS.BIN", ios::binary | ios::in | ios::out);
    if(!archivo.is_open()){
        cout << "No se pudo abrir PRODUCTOS.BIN para eliminar logico\n";
        return;
    }
    Producto producto;
    bool encontrado = false;
    while(!encontrado && leerBinario(archivo, producto)){
        if(string(producto.codigo) == codigoBuscado){
            encontrado = true;
            producto.eliminado = true;
            archivo.seekp(-(long)sizeof(Producto), ios::cur);
            escribirBinario(archivo, producto);
            registrarMovimiento("BajaLogica", producto.codigo);
            cout << "Producto eliminado logico: " << producto.codigo << "\n";
        }
    }
    archivo.close();
    if(!encontrado){
        cout << "Producto no encontrado para eliminar: " << codigoBuscado << "\n";
    }
}

void eliminarProductoFisico(){
    ifstream orig("PRODUCTOS.BIN", ios::binary | ios::in);
    if(!orig.is_open()){
        cout << "No se pudo abrir PRODUCTOS.BIN para compactar\n";
        return;
    }
    ofstream temp("TEMP.BIN", ios::binary | ios::out | ios::trunc);
    if(!temp.is_open()){
        cout << "No se pudo crear TEMP.BIN para compactar\n";
        orig.close();
        return;
    }
    Producto producto;
    while(leerBinario(orig, producto)){
        if(!producto.eliminado){
            escribirBinario(temp, producto);
        }
    }
    temp.close();
    orig.close();
    remove("PRODUCTOS.BIN");
    rename("TEMP.BIN", "PRODUCTOS.BIN");
    registrarMovimiento("Compactacion", "PRODUCTOS.BIN");
    cout << "Eliminacion fisica completada\n";
}

void consultarCantidadDisponible(const string& codigoBuscado){
    ifstream archivo("PRODUCTOS.BIN", ios::binary | ios::in);
    if(!archivo.is_open()){
        cout << "No se pudo abrir PRODUCTOS.BIN\n";
        return;
    }
    Producto producto;
    bool encontrado = false;
    while(!encontrado && leerBinario(archivo, producto)){
        if(string(producto.codigo) == codigoBuscado){
            cout << "Producto: " << producto.nombre << " | Cantidad disponible: " << producto.cantidadDisponible << "\n";
            encontrado = true;
        }
    }
    archivo.close();
    if(!encontrado){
        cout << "Producto no encontrado: " << codigoBuscado << "\n";
    }
}

void consultarFechasVencimiento(){
    ifstream archivo("PRODUCTOS.BIN", ios::binary | ios::in);
    if(!archivo.is_open()){
        cout << "No se pudo abrir PRODUCTOS.BIN\n";
        return;
    }
    Producto producto;
    cout << "Codigo Nombre FechaVencimiento";
    while(leerBinario(archivo, producto)){
        if(!producto.eliminado){
            cout << producto.codigo << producto.nombre <<
                 << producto.fechaVencimiento.dia << << producto.fechaVencimiento.mes << "/"
                 << producto.fechaVencimiento.anio <<;
        }
    }
    archivo.close();
}

void consultarStockBajo(int limiteStock){
    ifstream archivo("PRODUCTOS.BIN", ios::binary | ios::in);
    if(!archivo.is_open()){
        cout << "No se pudo abrir PRODUCTOS.BIN\n";
        return;
    }
    Producto producto;
    while(leerBinario(archivo, producto)){
        if(!producto.eliminado && producto.cantidadDisponible <= limiteStock){
            cout << "ALERTA STOCK BAJO: " << producto.nombre << " -> " << producto.cantidadDisponible << "\n";
        }
    }
    archivo.close();
}

int diasTranscurridos(int dia, int mes, int anio){
    const int diasMes[12] = {31, 28, 31, 30, 31, 30, 31, 31, 30, 31, 30, 31};
    int total = anio * 365;
    for(int m = 1; m < mes; m++){
        total = total + diasMes[m - 1];
    }
    total = total + dia;
    if(mes > 2){
        bool bisiesto = (anio % 4 == 0 && anio % 100 != 0) || (anio % 400 == 0);
        if(bisiesto){
            total = total + 1;
        }
    }
    return total;
}

int diferenciaDias(int dia1, int mes1, int anio1, int dia2, int mes2, int anio2){
    return diasTranscurridos(dia2, mes2, anio2) - diasTranscurridos(dia1, mes1, anio1);
}

void consultarProximosAVencer(int diaAct, int mesAct, int anioAct, int diasVentana){
    ifstream archivo("PRODUCTOS.BIN", ios::binary | ios::in);
    if(!archivo.is_open()){
        cout << "No se pudo abrir PRODUCTOS.BIN\n";
        return;
    }
    Producto producto;
    while(leerBinario(archivo, producto)){
        if(!producto.eliminado){
            int diff = diferenciaDias(diaAct, mesAct, anioAct, producto.fechaVencimiento.dia, producto.fechaVencimiento.mes, producto.fechaVencimiento.anio);
            if(diff >= 0 && diff <= diasVentana){
                cout << "ALERTA PROXIMO A VENCER: " << producto.nombre << " -> " << producto.fechaVencimiento.dia << "/" << producto.fechaVencimiento.mes << "/" << producto.fechaVencimiento.anio << "\n";
            }
        }
    }
    archivo.close();
}

int leerOpcion(const string& mensaje){
    int valor = 0;
    bool valido = false;
    while(!valido){
        string texto = leerLinea(mensaje);
        if(cin.eof() && texto.empty()){
            return 0;
        }
        if(convertirEntero(texto, valor)){
            valido = true;
        }else{
            cout << "  Entrada invalida. Ingrese un numero entero (ej. 1).\n";
        }
    }
    return valor;
}

void esperarEnter(){
    cout << "\nPresione Enter para continuar...";
    string dummy;
    getline(cin, dummy);
}

void ejecutarOpcion(int opcion){
    switch(opcion){
        case 1:
            registrarProducto();
            break;
        case 2:
            listarProductos();
            break;
        case 3:{
            int tipo = leerOpcion("Buscar por (1) codigo o (2) nombre: ");
            if(tipo == 1){
                string codigo = leerLinea("Codigo a buscar (ej. P001): ");
                buscarProductoPorCodigo(codigo);
            }else if(tipo == 2){
                string nombre = leerLinea("Nombre o parte del nombre (ej. Para): ");
                buscarProductoPorNombre(nombre);
            }else{
                cout << "  Opcion de busqueda invalida.\n";
            }
            break;
        }
        case 4:{
            string codigo = leerLinea("Codigo del producto a modificar (ej. P001): ");
            modificarProducto(codigo);
            break;
        }
        case 5:{
            string codigo = leerLinea("Codigo del producto a eliminar (ej. P001): ");
            eliminarProductoLogico(codigo);
            break;
        }
        case 6:{
            string codigo = leerLinea("Codigo a consultar (ej. P001): ");
            consultarCantidadDisponible(codigo);
            return;
        }
        case 7:
            consultarFechasVencimiento();
            break;
        case 8:{
            int dia = leerOpcion("Dia actual (ej. 6): ");
            int mes = leerOpcion("Mes actual (ej. 12): ");
            int anio = leerOpcion("Anio actual (ej. 2026): ");
            int ventana = leerOpcion("Dias de ventana (ej. 30): ");
            consultarProximosAVencer(dia, mes, anio, ventana);
            return;
        }
        case 0:
            cout << "Saliendo...\n";
            break;
        default:
            cout << "  Opcion invalida. Elija una opcion del menu.\n";
            break;
    }
}

void menuProductos(){
    int opcion = -1;
    while(opcion != 0){
        cout << "\n=========== GESTION DE PRODUCTOS - FARMACIA CHAVEZ ===========\n";
        cout << "1. Registrar nuevo producto\n";
        cout << "2. Mostrar listado de productos\n";
        cout << "3. Buscar producto por codigo o nombre\n";
        cout << "4. Modificar informacion de producto\n";
        cout << "5. Eliminar producto\n";
        cout << "6. Consultar cantidad disponible\n";
        cout << "7. Consultar fechas de vencimiento\n";
        cout << "8. Identificar productos proximos a vencer\n";
        cout << "0. Salir\n";
        opcion = leerOpcion("Opcion: ");
        ejecutarOpcion(opcion);
        if(opcion != 0){
            esperarEnter();
        }
    }
}
