#ifndef LUIS_H
#define LUIS_H

#include <iostream>
#include <fstream>
#include <iomanip>
#include "estructuras.h"

using namespace std;





struct ItemCarrito {
    char codigoProducto[20];
    char nombreProducto[60];
    int cantidad;
    double precioUnitario;
    double subtotal;
};

struct DatoRanking {
    char codigo[20];
    char nombre[60];
    int unidades;
    double ingresos;
};

const int LUIS_MAX_CARRITO = 100;
const int LUIS_MAX_RANKING = 500;





bool luis_mismosTextos(char a[], char b[]) {
    int i = 0;
    while (a[i] != '\0' && b[i] != '\0') {
        if (a[i] != b[i]) {
            return false;
        }
        i++;
    }
    return a[i] == '\0' && b[i] == '\0';
}

bool luis_buscarTextoParcial(char texto[], char buscado[]) {
    if (buscado[0] == '\0') {
        return true;
    }

    int i = 0;
    while (texto[i] != '\0') {
        int j = 0;
        while (buscado[j] != '\0' && texto[i + j] != '\0' && texto[i + j] == buscado[j]) {
            j++;
        }
        if (buscado[j] == '\0') {
            return true;
        }
        i++;
    }
    return false;
}

void luis_copiarTexto(char destino[], const char origen[], int tamMax) {
    int i = 0;
    while (origen[i] != '\0' && i < tamMax - 1) {
        destino[i] = origen[i];
        i++;
    }
    destino[i] = '\0';
}

int luis_compararFechas(char fechaA[], char fechaB[]) {
    int i = 0;
    while (fechaA[i] != '\0' && fechaB[i] != '\0' && fechaA[i] == fechaB[i]) {
        i++;
    }
    if (fechaA[i] < fechaB[i]) {
        return -1;
    }
    if (fechaA[i] > fechaB[i]) {
        return 1;
    }
    return 0;
}

void luis_registrarMovimiento(const char tipo[], const char dato[]) {
    ofstream archivo("MOVIMIENTOS.TXT", ios::app);
    if (archivo.is_open()) {
        archivo << "[" << tipo << "] " << dato << endl;
        archivo.close();
    }
}





bool luis_buscarProductoActivo(char codigo[], Producto &productoEncontrado) {
    ifstream archivo("PRODUCTOS.BIN", ios::binary);
    if (!archivo.is_open()) {
        return false;
    }

    Producto p;
    bool encontrado = false;
    while (!encontrado && archivo.read((char*)&p, sizeof(Producto))) {
        if (luis_mismosTextos(p.codigo, codigo) && p.eliminado == false) {
            productoEncontrado = p;
            encontrado = true;
        }
    }
    archivo.close();
    return encontrado;
}

bool luis_buscarClienteActivo(char ci[], Cliente &clienteEncontrado) {
    ifstream archivo("CLIENTES.BIN", ios::binary);
    if (!archivo.is_open()) {
        return false;
    }

    Cliente c;
    bool encontrado = false;
    while (!encontrado && archivo.read((char*)&c, sizeof(Cliente))) {
        if (luis_mismosTextos(c.ci, ci) && c.eliminado == false) {
            clienteEncontrado = c;
            encontrado = true;
        }
    }
    archivo.close();
    return encontrado;
}

int luis_mostrarProductosCoincidentes(char criterio[]) {
    ifstream archivo("PRODUCTOS.BIN", ios::binary);
    if (!archivo.is_open()) {
        cout << "No se pudo abrir PRODUCTOS.BIN." << endl;
        return 0;
    }

    Producto p;
    int encontrados = 0;
    while (archivo.read((char*)&p, sizeof(Producto))) {
        if (p.eliminado == false &&
            (luis_mismosTextos(p.codigo, criterio) || luis_buscarTextoParcial(p.nombre, criterio))) {
            cout << "Codigo: " << p.codigo
                 << " | Nombre: " << p.nombre
                 << " | Precio: Bs " << p.precioVenta
                 << " | Stock: " << p.cantidad << endl;
            encontrados++;
        }
    }
    archivo.close();
    return encontrados;
}




bool luis_actualizarStockPorCompra(char codigoProducto[], int cantidadComprada,
                                   double precioCompraUnitario) {
    if (cantidadComprada <= 0) {
        return false;
    }

    fstream archivo("PRODUCTOS.BIN", ios::binary | ios::in | ios::out);
    if (!archivo.is_open()) {
        return false;
    }

    Producto p;
    bool encontrado = false;
    while (!encontrado && archivo.read((char*)&p, sizeof(Producto))) {
        if (luis_mismosTextos(p.codigo, codigoProducto) && p.eliminado == false) {
            p.cantidad = p.cantidad + cantidadComprada;
            p.precioCompra = precioCompraUnitario;
            archivo.seekp(-(int)sizeof(Producto), ios::cur);
            archivo.write((char*)&p, sizeof(Producto));
            encontrado = true;
        }
    }
    archivo.close();

    if (encontrado) {
        luis_registrarMovimiento("ACTUALIZAR_STOCK_COMPRA", codigoProducto);
    }
    return encontrado;
}

bool luis_descontarStockPorVenta(ItemCarrito carrito[], int cantidadItems) {
    bool todosActualizados = true;

    for (int i = 0; i < cantidadItems; i++) {
        fstream archivo("PRODUCTOS.BIN", ios::binary | ios::in | ios::out);
        if (!archivo.is_open()) {
            todosActualizados = false;
        } else {
            Producto p;
            bool encontrado = false;
            while (!encontrado && archivo.read((char*)&p, sizeof(Producto))) {
                if (luis_mismosTextos(p.codigo, carrito[i].codigoProducto) && p.eliminado == false) {
                    if (p.cantidad >= carrito[i].cantidad) {
                        p.cantidad = p.cantidad - carrito[i].cantidad;
                        archivo.seekp(-(int)sizeof(Producto), ios::cur);
                        archivo.write((char*)&p, sizeof(Producto));
                        encontrado = true;
                    } else {
                        todosActualizados = false;
                        encontrado = true;
                    }
                }
            }
            archivo.close();
            if (!encontrado) {
                todosActualizados = false;
            }
        }
    }

    if (todosActualizados) {
        luis_registrarMovimiento("ACTUALIZAR_STOCK_VENTA", "INVENTARIO_ACTUALIZADO");
    }
    return todosActualizados;
}




int luis_siguienteNumeroVenta() {
    ifstream archivo("VENTAS.BIN", ios::binary);
    if (!archivo.is_open()) {
        return 1;
    }

    Venta v;
    int mayor = 0;
    while (archivo.read((char*)&v, sizeof(Venta))) {
        if (v.numeroVenta > mayor) {
            mayor = v.numeroVenta;
        }
    }
    archivo.close();
    return mayor + 1;
}

int luis_buscarEnCarrito(ItemCarrito carrito[], int cantidadItems, char codigo[]) {
    int posicion = -1;
    int i = 0;
    while (i < cantidadItems && posicion == -1) {
        if (luis_mismosTextos(carrito[i].codigoProducto, codigo)) {
            posicion = i;
        }
        i++;
    }
    return posicion;
}

double luis_mostrarCarrito(ItemCarrito carrito[], int cantidadItems) {
    double total = 0.0;
    cout << "--- CARRITO DE COMPRAS ---" << endl;

    if (cantidadItems == 0) {
        cout << "El carrito esta vacio." << endl;
        return 0.0;
    }

    for (int i = 0; i < cantidadItems; i++) {
        cout << (i + 1) << ". [" << carrito[i].codigoProducto << "] "
             << carrito[i].nombreProducto
             << " | Cant: " << carrito[i].cantidad
             << " | P.Unit: Bs " << carrito[i].precioUnitario
             << " | Subtotal: Bs " << carrito[i].subtotal << endl;
        total = total + carrito[i].subtotal;
    }
    cout << "Total actual: Bs " << total << endl;
    return total;
}




void luis_generarFacturaTXT(Venta &venta, Cliente &cliente,
                            ItemCarrito carrito[], int cantidadItems) {
    char nombreArchivo[60];
    char digitos[15];
    char temporal[15];
    int numero = venta.numeroVenta;
    int longitud = 0;
    int t = 0;

    if (numero == 0) {
        digitos[longitud] = '0';
        longitud++;
    } else {
        while (numero > 0 && t < 14) {
            temporal[t] = (char)('0' + (numero % 10));
            numero = numero / 10;
            t++;
        }
        while (t > 0) {
            t--;
            digitos[longitud] = temporal[t];
            longitud++;
        }
    }
    digitos[longitud] = '\0';

    char prefijo[] = "FACTURA_";
    char sufijo[] = ".TXT";
    int pos = 0;
    for (int i = 0; prefijo[i] != '\0'; i++) {
        nombreArchivo[pos] = prefijo[i];
        pos++;
    }
    for (int i = 0; i < longitud; i++) {
        nombreArchivo[pos] = digitos[i];
        pos++;
    }
    for (int i = 0; sufijo[i] != '\0'; i++) {
        nombreArchivo[pos] = sufijo[i];
        pos++;
    }
    nombreArchivo[pos] = '\0';

    ofstream factura(nombreArchivo);
    if (!factura.is_open()) {
        cout << "No se pudo generar la factura en archivo de texto." << endl;
    }
    else{
            factura << "========================================" << endl;
        factura << "             FARMACIA CHAVEZ            " << endl;
        factura << "========================================" << endl;
        factura << "Factura Nro: " << venta.numeroVenta << endl;
        factura << "Fecha:       " << venta.fechaVenta << endl;
        factura << "Metodo Pago: " << venta.metodoPago << endl;
        factura << "Cliente:     " << cliente.nombres << " " << cliente.apellidos << endl;
        factura << "CI Cliente:  " << cliente.ci << endl;
        factura << "----------------------------------------" << endl;

        for (int i = 0; i < cantidadItems; i++) {
            factura << carrito[i].codigoProducto << " - " << carrito[i].nombreProducto << endl;
            factura << "   " << carrito[i].cantidad << " x " << carrito[i].precioUnitario
                    << " = " << carrito[i].subtotal << endl;
        }

        factura << "----------------------------------------" << endl;
        factura << "TOTAL A PAGAR: Bs " << venta.totalVenta << endl;
        factura << "========================================" << endl;
        factura.close();

        cout << "Factura generada en: " << nombreArchivo << endl;
    }
}




void luis_registrarVenta() {
    Cliente cliente;
    bool puedeRegistrar = true;

    ifstream archivoClientes("CLIENTES.BIN", ios::binary);

    if (!archivoClientes.is_open()) {
        cout << "Debe haber clientes registrados para realizar una venta." << endl;
        puedeRegistrar = false;
    } else {
        cout << "--- CLIENTES DISPONIBLES ---" << endl;
        Cliente c;
        int cantidadClientes = 0;

        while (archivoClientes.read((char*)&c, sizeof(Cliente))) {
            if (c.eliminado == false) {
                cout << "CI: " << c.ci << " | Nombre: " << c.nombres << " " << c.apellidos << endl;
                cantidadClientes++;
            }
        }
        archivoClientes.close();

        if (cantidadClientes == 0) {
            cout << "No hay clientes activos registrados." << endl;
            puedeRegistrar = false;
        }
    }

    if (puedeRegistrar) {
        char ciCliente[30];
        cout << "Ingrese la cedula del cliente: ";
        cin >> ciCliente;

        if (!luis_buscarClienteActivo(ciCliente, cliente)) {
            cout << "Cliente no encontrado o eliminado." << endl;
            puedeRegistrar = false;
        }
    }

    if (puedeRegistrar) {
        ItemCarrito carrito[LUIS_MAX_CARRITO];
        int cantidadItems = 0;
        int opcion = 0;
        bool cancelarVenta = false;

        do {
            cout << endl;
            cout << "--- CARRITO DE COMPRAS ---" << endl;
            cout << "1. Buscar y agregar producto" << endl;
            cout << "2. Ver carrito y total" << endl;
            cout << "3. Finalizar venta" << endl;
            cout << "4. Cancelar venta" << endl;
            cout << "Seleccione una opcion: ";
            cin >> opcion;

            if (opcion == 1) {
                if (cantidadItems >= LUIS_MAX_CARRITO) {
                    cout << "Carrito lleno." << endl;
                } else {
                    char criterio[60];
                    cout << "Ingrese codigo o nombre del producto: ";
                    cin >> criterio;

                    int hallados = luis_mostrarProductosCoincidentes(criterio);
                    if (hallados == 0) {
                        cout << "No se encontraron productos." << endl;
                    } else {
                        char codElegido[30];
                        cout << "Ingrese el codigo exacto del producto: ";
                        cin >> codElegido;

                        Producto producto;
                        if (!luis_buscarProductoActivo(codElegido, producto)) {
                            cout << "Codigo de producto no valido." << endl;
                        } else {
                            int cantidad;
                            cout << "Cantidad a vender: ";
                            cin >> cantidad;

                            int posicionCarrito = luis_buscarEnCarrito(carrito, cantidadItems, codElegido);
                            int cantidadYaEnCarrito = 0;

                            if (posicionCarrito != -1) {
                                cantidadYaEnCarrito = carrito[posicionCarrito].cantidad;
                            }

                            if (cantidad <= 0) {
                                cout << "Cantidad invalida." << endl;
                            } else if (cantidad + cantidadYaEnCarrito > producto.cantidad) {
                                cout << "Stock insuficiente. Disponible: "
                                     << (producto.cantidad - cantidadYaEnCarrito) << endl;
                            } else {
                                if (posicionCarrito != -1) {
                                    carrito[posicionCarrito].cantidad = carrito[posicionCarrito].cantidad + cantidad;
                                    carrito[posicionCarrito].subtotal =
                                        carrito[posicionCarrito].cantidad * carrito[posicionCarrito].precioUnitario;
                                } else {
                                    luis_copiarTexto(carrito[cantidadItems].codigoProducto,
                                                     producto.codigo, sizeof(carrito[cantidadItems].codigoProducto));
                                    luis_copiarTexto(carrito[cantidadItems].nombreProducto,
                                                     producto.nombre, sizeof(carrito[cantidadItems].nombreProducto));
                                    carrito[cantidadItems].cantidad = cantidad;
                                    carrito[cantidadItems].precioUnitario = producto.precioVenta;
                                    carrito[cantidadItems].subtotal = cantidad * producto.precioVenta;
                                    cantidadItems++;
                                }
                                cout << "Producto agregado al carrito." << endl;
                            }
                        }
                    }
                }
            } else if (opcion == 2) {
                luis_mostrarCarrito(carrito, cantidadItems);
            } else if (opcion == 3) {
                if (cantidadItems == 0) {
                    cout << "No se puede finalizar una venta sin productos en el carrito." << endl;
                    opcion = 0;
                }
            } else if (opcion == 4) {
                cout << "Venta cancelada." << endl;
                cancelarVenta = true;
            } else {
                cout << "Opcion invalida." << endl;
            }
        } while (opcion != 3 && cancelarVenta == false);

        if (cancelarVenta == false) {
            double totalVenta = luis_mostrarCarrito(carrito, cantidadItems);

            Venta venta;
            venta.numeroVenta = luis_siguienteNumeroVenta();
            luis_copiarTexto(venta.ciCliente, cliente.ci, sizeof(venta.ciCliente));
            cout << "Fecha de venta (AAAA-MM-DD): ";
            cin >> venta.fechaVenta;
            cout << "Metodo de pago: ";
            cin >> venta.metodoPago;
            venta.totalVenta = totalVenta;

            ofstream archivoVenta("VENTAS.BIN", ios::binary | ios::app);
            ofstream archivoDetalle("DETALLEVENTA.BIN", ios::binary | ios::app);

            if (!archivoVenta.is_open() || !archivoDetalle.is_open()) {
                cout << "No se pudieron abrir los archivos para guardar la venta." << endl;
                archivoVenta.close();
                archivoDetalle.close();
            } else {
                if (!luis_descontarStockPorVenta(carrito, cantidadItems)) {
                    cout << "No se pudo actualizar el inventario. La venta no fue guardada." << endl;
                    archivoVenta.close();
                    archivoDetalle.close();
                } else {
                    archivoVenta.write((char*)&venta, sizeof(Venta));

                    for (int i = 0; i < cantidadItems; i++) {
                        DetalleVenta dv;
                        dv.numeroVenta = venta.numeroVenta;
                        luis_copiarTexto(dv.codigoProducto, carrito[i].codigoProducto, sizeof(dv.codigoProducto));
                        dv.cantidadVendida = carrito[i].cantidad;
                        dv.precioUnitario = carrito[i].precioUnitario;
                        dv.subtotal = carrito[i].subtotal;
                        archivoDetalle.write((char*)&dv, sizeof(DetalleVenta));
                    }

                    archivoVenta.close();
                    archivoDetalle.close();

                    luis_generarFacturaTXT(venta, cliente, carrito, cantidadItems);
                    luis_registrarMovimiento("VENTA_REGISTRADA", venta.ciCliente);
                    cout << "Venta #" << venta.numeroVenta << " registrada con exito." << endl;
                }
            }
        }
    }
}



void luis_reporteGeneralInventario() {
    ifstream archivo("PRODUCTOS.BIN", ios::binary);
    cout << "=== REPORTE GENERAL DE INVENTARIO ===" << endl;

    if (!archivo.is_open()) {
        cout << "No se pudo abrir PRODUCTOS.BIN." << endl;
    } else {
        Producto p;
        bool hay = false;

        while (archivo.read((char*)&p, sizeof(Producto))) {
            if (p.eliminado == false) {
                hay = true;
                cout << "Codigo: " << p.codigo
                     << " | Nombre: " << p.nombre
                     << " | Precio: Bs " << p.precioVenta
                     << " | Stock: " << p.cantidad << endl;
            }
        }
        archivo.close();

        if (!hay) {
            cout << "No hay productos activos registrados." << endl;
        }
    }
}

void luis_reporteBajoStock() {
    ifstream archivo("PRODUCTOS.BIN", ios::binary);

    if (!archivo.is_open()) {
        cout << "No se pudo abrir PRODUCTOS.BIN." << endl;
    } else {
        int limite;
        cout << "Ingrese el limite de stock bajo: ";
        cin >> limite;

        cout << "=== REPORTE DE PRODUCTOS CON BAJO STOCK ===" << endl;
        bool hay = false;
        Producto p;

        while (archivo.read((char*)&p, sizeof(Producto))) {
            if (p.eliminado == false && p.cantidad <= limite) {
                hay = true;
                cout << "Codigo: " << p.codigo
                     << " | Nombre: " << p.nombre
                     << " | Stock: " << p.cantidad << endl;
            }
        }
        archivo.close();

        if (!hay) {
            cout << "No hay productos en o por debajo de ese limite." << endl;
        }
    }
}

void luis_reporteProximosVencer() {
    ifstream archivo("PRODUCTOS.BIN", ios::binary);

    if (!archivo.is_open()) {
        cout << "No se pudo abrir PRODUCTOS.BIN." << endl;
    } else {
        char fechaLimite[15];
        cout << "Ingrese fecha limite (AAAA-MM-DD): ";
        cin >> fechaLimite;

        cout << "=== REPORTE DE PRODUCTOS PROXIMOS A VENCER ===" << endl;
        bool hay = false;
        Producto p;

        while (archivo.read((char*)&p, sizeof(Producto))) {
            if (p.eliminado == false && luis_compararFechas(p.fechaVencimiento, fechaLimite) <= 0) {
                hay = true;
                cout << "Codigo: " << p.codigo
                     << " | Nombre: " << p.nombre
                     << " | Vence: " << p.fechaVencimiento
                     << " | Stock: " << p.cantidad << endl;
            }
        }
        archivo.close();

        if (!hay) {
            cout << "No hay productos proximos a vencer en esa fecha." << endl;
        }
    }
}

void luis_reporteVentasRealizadas() {
    ifstream archivo("VENTAS.BIN", ios::binary);
    cout << "=== REPORTE DE VENTAS REALIZADAS ===" << endl;

    if (!archivo.is_open()) {
        cout << "No hay ventas registradas." << endl;
    } else {
        Venta v;
        bool hay = false;

        while (archivo.read((char*)&v, sizeof(Venta))) {
            hay = true;
            cout << "Venta #" << v.numeroVenta
                 << " | Cliente CI: " << v.ciCliente
                 << " | Fecha: " << v.fechaVenta
                 << " | Pago: " << v.metodoPago
                 << " | Total: Bs " << v.totalVenta << endl;
        }
        archivo.close();

        if (!hay) {
            cout << "No hay ventas registradas." << endl;
        }
    }
}

void luis_reporteProductosMasVendidos() {
    DatoRanking ranking[LUIS_MAX_RANKING];
    int cantidadRanking = 0;

    ifstream archivoProductos("PRODUCTOS.BIN", ios::binary);
    if (archivoProductos.is_open()) {
        Producto p;
        while (archivoProductos.read((char*)&p, sizeof(Producto))) {
            if (p.eliminado == false && cantidadRanking < LUIS_MAX_RANKING) {
                luis_copiarTexto(ranking[cantidadRanking].codigo, p.codigo,
                                 sizeof(ranking[cantidadRanking].codigo));
                luis_copiarTexto(ranking[cantidadRanking].nombre, p.nombre,
                                 sizeof(ranking[cantidadRanking].nombre));
                ranking[cantidadRanking].unidades = 0;
                ranking[cantidadRanking].ingresos = 0.0;
                cantidadRanking++;
            }
        }
        archivoProductos.close();
    }

    ifstream archivoDetalle("DETALLEVENTA.BIN", ios::binary);
    if (archivoDetalle.is_open()) {
        DetalleVenta dv;
        while (archivoDetalle.read((char*)&dv, sizeof(DetalleVenta))) {
            bool hallado = false;
            int i = 0;

            while (i < cantidadRanking && !hallado) {
                if (luis_mismosTextos(ranking[i].codigo, dv.codigoProducto)) {
                    ranking[i].unidades = ranking[i].unidades + dv.cantidadVendida;
                    ranking[i].ingresos = ranking[i].ingresos + dv.subtotal;
                    hallado = true;
                }
                i++;
            }

            if (!hallado && cantidadRanking < LUIS_MAX_RANKING) {
                luis_copiarTexto(ranking[cantidadRanking].codigo, dv.codigoProducto,
                                 sizeof(ranking[cantidadRanking].codigo));
                luis_copiarTexto(ranking[cantidadRanking].nombre, "Producto_Registrado",
                                 sizeof(ranking[cantidadRanking].nombre));
                ranking[cantidadRanking].unidades = dv.cantidadVendida;
                ranking[cantidadRanking].ingresos = dv.subtotal;
                cantidadRanking++;
            }
        }
        archivoDetalle.close();
    }

    for (int i = 0; i < cantidadRanking - 1; i++) {
        for (int j = 0; j < cantidadRanking - 1 - i; j++) {
            if (ranking[j].unidades < ranking[j + 1].unidades) {
                DatoRanking auxiliar = ranking[j];
                ranking[j] = ranking[j + 1];
                ranking[j + 1] = auxiliar;
            }
        }
    }

    cout << "=== REPORTE DE PRODUCTOS MAS VENDIDOS ===" << endl;

    if (cantidadRanking == 0) {
        cout << "No hay ventas registradas." << endl;
    } else {
        for (int i = 0; i < cantidadRanking; i++) {
            cout << (i + 1) << ". [" << ranking[i].codigo << "] " << ranking[i].nombre
                 << " | Unidades vendidas: " << ranking[i].unidades
                 << " | Ingresos: Bs " << ranking[i].ingresos << endl;
        }
    }
}

void luis_reporteBusqueda() {
    int opcion;
    cout << "Buscar: 1. Producto por codigo | 2. Cliente por CI | 3. Venta por numero: ";
    cin >> opcion;

    if (opcion == 1) {
        char codigo[30];
        Producto p;
        cout << "Codigo del producto: ";
        cin >> codigo;
        if (luis_buscarProductoActivo(codigo, p)) {
            cout << "Producto: " << p.nombre
                 << " | Stock: " << p.cantidad
                 << " | Precio: Bs " << p.precioVenta << endl;
        } else {
            cout << "Producto no encontrado." << endl;
        }
    } else if (opcion == 2) {
        char ci[30];
        Cliente c;
        cout << "CI del cliente: ";
        cin >> ci;
        if (luis_buscarClienteActivo(ci, c)) {
            cout << "Cliente: " << c.nombres << " " << c.apellidos
                 << " | Tel: " << c.telefono << endl;
        } else {
            cout << "Cliente no encontrado." << endl;
        }
    } else if (opcion == 3) {
        int numero;
        cout << "Numero de venta: ";
        cin >> numero;

        ifstream archivoVenta("VENTAS.BIN", ios::binary);
        bool hallada = false;
        Venta v;
        if (archivoVenta.is_open()) {
            while (!hallada && archivoVenta.read((char*)&v, sizeof(Venta))) {
                if (v.numeroVenta == numero) {
                    hallada = true;
                    cout << "Venta #" << v.numeroVenta
                         << " | CI: " << v.ciCliente
                         << " | Fecha: " << v.fechaVenta
                         << " | Pago: " << v.metodoPago
                         << " | Total: Bs " << v.totalVenta << endl;
                }
            }
            archivoVenta.close();
        }

        if (!hallada) {
            cout << "Venta no encontrada." << endl;
        } else {
            ifstream archivoDetalle("DETALLEVENTA.BIN", ios::binary);
            if (archivoDetalle.is_open()) {
                DetalleVenta dv;
                while (archivoDetalle.read((char*)&dv, sizeof(DetalleVenta))) {
                    if (dv.numeroVenta == numero) {
                        cout << "   Producto: " << dv.codigoProducto
                             << " | Cant: " << dv.cantidadVendida
                             << " | Precio: Bs " << dv.precioUnitario
                             << " | Subtotal: Bs " << dv.subtotal << endl;
                    }
                }
                archivoDetalle.close();
            }
        }
    } else {
        cout << "Opcion invalida." << endl;
    }
}

void luis_reporteComprasRealizadas() {
    ifstream archivoCompras("COMPRAS.BIN", ios::binary);
    cout << "=== REPORTE DE COMPRAS REALIZADAS ===" << endl;

    if (!archivoCompras.is_open()) {
        cout << "No hay compras registradas." << endl;
    } else {
        Compra c;
        bool hay = false;

        while (archivoCompras.read((char*)&c, sizeof(Compra))) {
            hay = true;
            cout << "Compra #" << c.numeroCompra
                 << " | Proveedor: " << c.codigoProveedor
                 << " | Fecha: " << c.fechaCompra
                 << " | Total: Bs " << c.total << endl;

            ifstream archivoDetalle("DETALLECOMPRA.BIN", ios::binary);
            if (archivoDetalle.is_open()) {
                DetalleCompra dc;
                while (archivoDetalle.read((char*)&dc, sizeof(DetalleCompra))) {
                    if (dc.numeroCompra == c.numeroCompra) {
                        cout << "   Producto: " << dc.codigoProducto
                             << " | Cant: " << dc.cantidadComprada
                             << " | P.Compra: Bs " << dc.precioCompraUnitario
                             << " | Subtotal: Bs " << dc.subtotal << endl;
                    }
                }
                archivoDetalle.close();
            }
        }
        archivoCompras.close();

        if (!hay) {
            cout << "No hay compras registradas." << endl;
        }
    }
}

void luis_menuReportes() {
    int opcion = 0;
    do {
        cout << endl;
        cout << "=== MODULO DE REPORTES ===" << endl;
        cout << "1. Reporte general de inventario" << endl;
        cout << "2. Reporte de productos con bajo stock" << endl;
        cout << "3. Reporte de productos proximos a vencer" << endl;
        cout << "4. Reporte de ventas realizadas" << endl;
        cout << "5. Reporte de productos mas vendidos" << endl;
        cout << "6. Reporte de busqueda" << endl;
        cout << "7. Reporte de compras realizadas" << endl;
        cout << "0. Volver" << endl;
        cout << "Seleccione una opcion: ";
        cin >> opcion;

        if (opcion == 1) {
            luis_reporteGeneralInventario();
        } else if (opcion == 2) {
            luis_reporteBajoStock();
        } else if (opcion == 3) {
            luis_reporteProximosVencer();
        } else if (opcion == 4) {
            luis_reporteVentasRealizadas();
        } else if (opcion == 5) {
            luis_reporteProductosMasVendidos();
        } else if (opcion == 6) {
            luis_reporteBusqueda();
        } else if (opcion == 7) {
            luis_reporteComprasRealizadas();
        } else if (opcion == 0) {
            cout << "Volviendo al menu principal..." << endl;
        } else {
            cout << "Opcion invalida." << endl;
        }
    } while (opcion != 0);
}

#endif