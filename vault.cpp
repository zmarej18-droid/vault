#include <iostream>
#include <fstream>
#include <vector>

int main() {
    const char *inputFile = "vault.dat";
    const char *outputFile = "message.dat";

    // Här väljer vi en nyckel. Testa olika om du inte vet den.
    unsigned char key = 0x42;

    // Öppna inputfilen i binärt läge
    std::ifstream in(inputFile, std::ios::binary);
    if (!in) {
        std::cerr << "Kunde inte öppna " << inputFile << "\n";
        return 1;
    }

    // Läs hela filen till minne
    std::vector<unsigned char> buffer(
        (std::istreambuf_iterator<char>(in)),
        std::istreambuf_iterator<char>()
    );

    in.close();

    // XOR-dekryptera
    for (auto &c : buffer) {
        c ^= key;
    }

    // Skriv ut resultatet
    std::ofstream out(outputFile, std::ios::binary);
    if (!out) {
        std::cerr << "Kunde inte skriva till " << outputFile << "\n";
        return 1;
    }
    out.write(reinterpret_cast<char*>(buffer.data()), buffer.size());
    out.close();

    std::cout << "Dekryptering klar! Meddelandet finns i " << outputFile << "\n";
    return 0;
}
