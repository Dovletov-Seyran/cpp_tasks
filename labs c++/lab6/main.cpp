#include "caesar.hpp"
#include <iostream>
#include <array>

int main() {
    const std::string SOURCE  = "source.txt";
    const std::string KEY     = "key.txt";
    const std::string ENCODED = "encoded.txt";
    const std::string DECODED = "decoded.txt";

    Notebook nb;
    if (!loadNotebookWords(KEY, nb)) {
        std::cout << "Не удалось загрузить key.txt или в нём нет слов.\n";
        return 1;
    }

    auto src = readAllBytes(SOURCE);
    if (src.empty()) {
        std::cout << "Не удалось прочитать source.txt (или он пуст).\n";
        return 1;
    }

    std::vector<unsigned char> encoded, decoded;
    std::array<StatItem, ALPHABET> stat;

    encodeCaesar(src, nb, encoded, stat);
    decodeCaesar(encoded, nb, decoded);

    if (!writeAllBytes(ENCODED, encoded)) std::cout << "Не удалось записать encoded.txt\n";
    if (!writeAllBytes(DECODED, decoded)) std::cout << "Не удалось записать decoded.txt\n";

    printFileToConsole("Содержимое source.txt:", SOURCE);
    printFileToConsole("Содержимое key.txt:", KEY);
    printFileToConsole("Содержимое encoded.txt:", ENCODED);
    printFileToConsole("Содержимое decoded.txt:", DECODED);

    printStatsTable(stat, src.size(), nb.words.size());

    return 0;
}
