#include <iostream>
#include <vector>
#include <string>
#include <numeric>
#include <cmath>
#include <iomanip>
#include <algorithm>
#include <limits> 

using namespace std;

const double CAPITAL_INICIAL = 850000.0;
const int NUM_ANOS_HISTORIA = 3;
const vector<string> NOMBRES_BANCOS = {"Banco Provincia", "Banco Nacion", "Banco Hipotecario"};

vector<double> solicitar_tasas(const string& nombre_banco) {
    vector<double> tasas(NUM_ANOS_HISTORIA);
    cout << "\n--- Ingreso de Tasas Anuales para " << nombre_banco << " ---" << endl;

    for (int i = 0; i < NUM_ANOS_HISTORIA; ++i) {
        double tasa_porcentaje;
        bool entrada_valida = false;

        while (!entrada_valida) {
            cout << "  > Ingrese Tasa Anual del Anio " << i + 1 << " (en %): ";

            if (cin >> tasa_porcentaje) {
                if (tasa_porcentaje >= 0.0) {
                    tasas[i] = tasa_porcentaje / 100.0;
                    entrada_valida = true;
                } else {
                    cout << "    [ERROR] La tasa no puede ser negativa. Intente de nuevo.\n";
                }
            } else {
                cout << "    [ERROR] Entrada invalida. Por favor, ingrese un valor numerico (ej. 35.0 o 42.75).\n";
                cin.clear(); 
                cin.ignore(numeric_limits<streamsize>::max(), '\n');
            }
        }
    }
    return tasas;
}

double calcular_promedio(const vector<double>& tasas) {
    double suma = accumulate(tasas.begin(), tasas.end(), 0.0);
    return suma / tasas.size();
}

double evaluar_inversion(double capital, double tasa_anual_promedio, int periodos_por_anio) {
    double tasa_periodo = tasa_anual_promedio / periodos_por_anio;
    int num_periodos = periodos_por_anio;
    double capital_final = capital * pow((1.0 + tasa_periodo), num_periodos);

    return capital_final;
}

void mostrar_resultados(const string& banco, const string& modalidad, double rendimiento_total) {
    cout << "\n=======================================================" << endl;
    cout << "--- RECOMENDACION FINAL Y OPCION OPTIMA ---" << endl;

    if (rendimiento_total > 0) {
        cout << "La opcion mas rentable es:" << endl;
        cout << "   > BANCO: " << banco << endl;
        cout << "   > MODALIDAD: " << modalidad << endl;
        cout << "   > RENDIMIENTO TOTAL ESTIMADO: $" << rendimiento_total << endl;
        cout << "   > CAPITAL FINAL ESTIMADO: $" << (CAPITAL_INICIAL + rendimiento_total) << endl;
    } else {
        cout << "No se pudo determinar una opcion rentable valida (rendimiento <= $0.00)." << endl;
    }
    cout << "=======================================================" << endl;
}

void analizar_inversion() {
    cout << "=======================================================" << endl;
    cout << "--- ANALIZADOR DE INVERSIONES A PLAZO FIJO (C++) ---" << endl;
    cout << "Capital a Invertir: $" << CAPITAL_INICIAL << endl;
    cout << "Evaluacion basada en los ultimos " << NUM_ANOS_HISTORIA << " anios.\n" << endl;

    string mejor_banco = "N/A";
    string mejor_modalidad = "N/A";
    double mejor_rendimiento = -1.0;

    for (const string& nombre_banco : NOMBRES_BANCOS) {
        vector<double> tasas = solicitar_tasas(nombre_banco);
        double promedio_anual = calcular_promedio(tasas);

        cout << "\n=== Rendimientos para " << nombre_banco << " ===" << endl;
        cout << "Tasa Anual Promedio (TAP): " << (promedio_anual * 100.0) << "%\n" << endl;

        struct Modalidad { string nombre; int periodos; };
        vector<Modalidad> modalidades = {
            {"ANUAL", 1},
            {"TRIMESTRAL (Reinv.)", 4},
            {"MENSUAL (Reinv.)", 12}
        };

        for (const auto& mod : modalidades) {
            double capital_final = evaluar_inversion(CAPITAL_INICIAL, promedio_anual, mod.periodos);
            double rendimiento_actual = capital_final - CAPITAL_INICIAL;
            
            cout << "  [" << mod.periodos << "] Modalidad " << mod.nombre << ":\t $" << rendimiento_actual << endl;

            if (rendimiento_actual > mejor_rendimiento) {
                mejor_banco = nombre_banco;
                mejor_modalidad = mod.nombre;
                mejor_rendimiento = rendimiento_actual;
            }
        }
    }
    mostrar_resultados(mejor_banco, mejor_modalidad, mejor_rendimiento);
}

int main() {
    analizar_inversion();
    return 0;
}