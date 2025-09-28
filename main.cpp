#include <iostream>
#include <fstream>
#include <sstream>
#include <string>
#include <map>
#include <iomanip>


int main(int argc, char* argv[]) {
    if (argc < 2) {
        std::cerr << "Usage: main.exe <file.coy>\n";
        return 1;
    }

    std::ifstream file(argv[1]);
    if (!file.is_open()) {
        std::cerr << "Tidak bisa membuka file\n";
        return 1;
    }

    bool paketUtamaSudahAda = false;
    std::map<std::string, std::string> variables;

    std::string line;
    int lineNumber = 0;

    while (std::getline(file, line)) {
        lineNumber++;
        std::istringstream iss(line);
        std::string keyword;
        iss >> keyword;

        if (keyword == "paket") {
            std::string tipe;
            iss >> tipe;
            if (tipe == "utama") {
                if (paketUtamaSudahAda) {
                    std::cerr << "Error di baris " << lineNumber 
                              << ": paket utama sudah didefinisikan\n";
                    return 1;
                }
                paketUtamaSudahAda = true;
                std::cout << "[INFO] Paket utama didefinisikan\n";
            } else if (tipe == "bebas") {
                std::cout << "[INFO] Paket bebas didefinisikan\n";
            } else {
                std::cerr << "Error di baris " << lineNumber 
                          << ": tipe paket tidak dikenal\n";
                return 1;
            }
        }
        else if (keyword == "tetapkan") {
            std::string varname, eq, value;
            iss >> varname >> eq >> std::ws;
            std::getline(iss, value, ';');

            if (eq != "=") {
                std::cerr << "Error di baris " << lineNumber 
                          << ": expected '=' setelah " << varname << "\n";
                return 1;
            }

            // hilangkan spasi depan
            if (!value.empty() && value[0] == ' ') value.erase(0, 1);

            // hilangkan tanda kutip kalau ada
            if (!value.empty() && value.front() == '"' && value.back() == '"') {
                value = value.substr(1, value.size() - 2);
            }

            variables[varname] = value;
            std::cout << "[SET] " << varname << " = " << value << "\n";
        }
        else if (keyword.empty()) {
            continue; 
        }
        else {
            std::cerr << "Error di baris " << lineNumber 
                      << ": keyword tidak dikenal -> " << keyword << "\n";
            return 1;
        }
    }

    return 0;
}
