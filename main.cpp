#include <iostream>
#include <fstream>
#include <sstream>
#include <vector>
#include <string>

using namespace std;

struct SignalInfo {
    string dat_file;
    int num_samples;
    int num_channels;
    int sample_rate;
    int format; // Bits por muestra (e.g., 16)
    double gain; // Ganancia para convertir a unidades físicas
    double offset; // Offset
};

SignalInfo readHeader(const string& hea_file) {
    SignalInfo info;
    ifstream file(hea_file);
    string line;

    // Leer la primera línea del archivo .hea
    if (getline(file, line)) {
        istringstream iss(line);
        string record_name;
        iss >> record_name >> info.num_channels >> info.num_samples >> info.sample_rate;
    }

    // Leer la segunda línea para el nombre del archivo .dat y otros parámetros
    if (getline(file, line)) {
        istringstream iss(line);
        iss >> info.dat_file >> info.format >> info.gain >> info.offset;
    }

    file.close();
    return info;
}

// Función para leer el archivo .dat
vector<int16_t> readSignal(const string& dat_file, int num_samples, int num_channels) {
    vector<int16_t> signal;
    ifstream file(dat_file, ios::binary);

    if (!file.is_open()) {
        cerr << "No se pudo abrir el archivo .dat: " << dat_file << endl;
        return signal;
    }

    // Reservar espacio para los datos
    signal.resize(num_samples * num_channels);

    // Leer los datos binarios (suponiendo formato de 16 bits)
    file.read(reinterpret_cast<char*>(signal.data()), num_samples * num_channels * sizeof(int16_t));

    file.close();
    return signal;
}

int main() {
    string hea_file = "00008_lr.hea"; // Cambia por tu archivo .hea
    string base_path = "./"; // Directorio donde están los archivos

    // Leer el archivo .hea
    SignalInfo info = readHeader(base_path + hea_file);
    cout << "Archivo .dat: " << info.dat_file << endl;
    cout << "Muestras: " << info.num_samples << ", Canales: " << info.num_channels
              << ", Frecuencia: " << info.sample_rate << " Hz" << endl;
    cout << "Formato: " << info.format << " bits, Ganancia: " << info.gain
              << ", Offset: " << info.offset << endl;

    // Leer el archivo .dat
    vector<int16_t> signal = readSignal(base_path + info.dat_file, info.num_samples, info.num_channels);

    // Convertir a unidades físicas (si es necesario)
    vector<double> physical_signal(signal.size());
    for (size_t i = 0; i < signal.size(); ++i) {
        physical_signal[i] = (signal[i] - info.offset) / info.gain;
    }

    // Imprimir algunas muestras como ejemplo
    for (size_t i = 0; i < 10 && i < physical_signal.size(); ++i) {
        cout << "Muestra " << i << ": " << physical_signal[i] << endl;
    }

    return 0;
}