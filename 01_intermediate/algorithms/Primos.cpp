#include <iostream>
using namespace std;

bool esPrimo(int numero) {
    if (numero < 2) return false;
    for (int i = 2; i <= numero / 2; i++) {
        if (numero % i == 0)
            return false;
    }
    return true;
}

void buscarNumeroPrimo(int n) {
    int contador = 0;
    int numero = 1;

    while (contador < n) {
        numero++;
        if (esPrimo(numero)) { 
            contador++;
        }
    }
    cout << "El " << n << "° número primo es: " << numero << endl;
}

int main() {
    int n = -1; 

    cout << "Ingrese el número de orden del primo que quiere encontrar.\n";
    cout << "(Ingrese 0 para salir)" << endl;

    while (true) {
        cout << "\n→ Ingrese un número: ";
        cin >> n;

        if (!cin) { 
            cin.clear();
            cin.ignore(10000, '\n');
            cout << "Entrada invalida. Por favor ingrese un número entero." << endl;
            continue;
        }

        if (n == 0) {
            cout << "Goodbye!" << endl;
            break;
        }

        if (n < 0) {
            cout << "El numero debe ser positivo." << endl;
            continue;
        }

        buscarNumeroPrimo(n);
    }

    return 0;
}
