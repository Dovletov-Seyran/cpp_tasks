#include "caesar.hpp"

#include <fstream>
#include <iostream>
#include <sstream>
#include <random>
#include <ctime>
#include <iomanip>
#include <cctype>

std::vector<unsigned char> readAllBytes(const std::string& path) {
    std::ifstream in(path, std::ios::binary);
    if (!in) return {};

    in.seekg(0, std::ios::end);
    std::streamoff sz = in.tellg();
    if (sz < 0) return {};
    in.seekg(0, std::ios::beg);

    std::vector<unsigned char> data(static_cast<std::size_t>(sz));
    in.read(reinterpret_cast<char*>(data.data()), sz);
    data.resize(static_cast<std::size_t>(in.gcount()));
    return data;
}

bool writeAllBytes(const std::string& path, const std::vector<unsigned char>& data) {
    std::ofstream out(path, std::ios::binary);
    if (!out) return false;
    out.write(reinterpret_cast<const char*>(data.data()),
              static_cast<std::streamsize>(data.size()));
    return static_cast<bool>(out);
}

void printFileToConsole(const std::string& title, const std::string& path) {
    std::cout << title << "\n";
    std::ifstream in(path, std::ios::binary);
    if (!in) {
        std::cout << "(не удалось открыть файл)\n\n";
        return;
    }
    char ch;
    while (in.get(ch)) std::cout << ch;
    std::cout << "\n\n";
}

bool loadNotebookWords(const std::string& path, Notebook& nb) {
    nb.words.clear();
    std::ifstream in(path, std::ios::binary);
    if (!in) return false;

    std::string line;
    while (std::getline(in, line)) {
        std::istringstream iss(line);
        std::string w;
        while (iss >> w) nb.words.push_back(w);
    }
    return !nb.words.empty();
}

unsigned int shiftFromWord(const std::string& word) {
    unsigned int sum = 0;
    for (unsigned char b : word) sum += static_cast<unsigned int>(b);
    return sum % ALPHABET;
}

void encodeCaesar(const std::vector<unsigned char>& src,
                  const Notebook& nb,
                  std::vector<unsigned char>& encoded,
                  std::array<StatItem, ALPHABET>& stat) {
    encoded.resize(src.size());

    for (auto& s : stat) {
        s.srcCount = 0;
        s.used.fill(0);
    }

    const std::size_t nwords = nb.words.size();

    for (std::size_t i = 0; i < src.size(); ++i) {
        unsigned char s = src[i];
        unsigned int sh = shiftFromWord(nb.words[i % nwords]);

        unsigned char e = static_cast<unsigned char>((static_cast<unsigned int>(s) + sh) % ALPHABET);
        encoded[i] = e;

        stat[s].srcCount++;
        stat[s].used[e] = 1;
    }
}

void decodeCaesar(const std::vector<unsigned char>& encoded,
                  const Notebook& nb,
                  std::vector<unsigned char>& decoded) {
    decoded.resize(encoded.size());
    const std::size_t nwords = nb.words.size();

    for (std::size_t i = 0; i < encoded.size(); ++i) {
        unsigned char e = encoded[i];
        unsigned int sh = shiftFromWord(nb.words[i % nwords]);

        unsigned int val = (static_cast<unsigned int>(e) + ALPHABET - (sh % ALPHABET)) % ALPHABET;
        decoded[i] = static_cast<unsigned char>(val);
    }
}

static int countVariants(const StatItem& item) {
    int v = 0;
    for (int i = 0; i < ALPHABET; ++i) v += (item.used[i] != 0);
    return v;
}

void printStatsTable(const std::array<StatItem, ALPHABET>& stat,
                     std::size_t sourceLen,
                     std::size_t notebookSize) {
    std::vector<int> present;
    present.reserve(ALPHABET);
    for (int c = 0; c < ALPHABET; ++c) {
        if (stat[c].srcCount > 0) present.push_back(c);
    }

    std::cout << "Исследование зависимости символов в закодированном тексте от кодового блокнота и длины исходного текста\n";
    std::cout << "| символ | кол-во в исх-ом | кол-во в вар-ов | размер блокнота | длина исх-ый |\n";
    std::cout << "|--------|------------------|----------------|----------------|--------------|\n";

    if (present.empty()) {
        std::cout << "|   -    | 0                | 0              | "
                  << notebookSize << "             | " << sourceLen << " |\n\n";
        return;
    }

    std::mt19937 rng(static_cast<unsigned int>(std::time(nullptr)));
    std::shuffle(present.begin(), present.end(), rng);

    int take = static_cast<int>(present.size() < 5 ? present.size() : 5);

    for (int k = 0; k < take; ++k) {
        int c = present[k];
        int v = countVariants(stat[c]);

        if (c >= 32 && c <= 126) {
            std::cout << "|   " << static_cast<char>(c) << "    | "
                      << std::setw(16) << stat[c].srcCount << " | "
                      << std::setw(14) << v << " | "
                      << std::setw(14) << notebookSize << " | "
                      << std::setw(12) << sourceLen << " |\n";
        } else {
            std::cout << "| 0x" << std::hex << std::uppercase << std::setw(2) << std::setfill('0')
                      << c << std::dec << std::setfill(' ') << " | "
                      << std::setw(16) << stat[c].srcCount << " | "
                      << std::setw(14) << v << " | "
                      << std::setw(14) << notebookSize << " | "
                      << std::setw(12) << sourceLen << " |\n";
        }
    }
    std::cout << "\n";
}
