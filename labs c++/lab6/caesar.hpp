#pragma once
#include <cstddef>
#include <string>
#include <vector>
#include <array>

constexpr int ALPHABET = 256;

struct StatItem {
    int srcCount = 0;                         
    std::array<unsigned char, ALPHABET> used{};
};

struct Notebook {
    std::vector<std::string> words;
};

bool loadNotebookWords(const std::string& path, Notebook& nb);

std::vector<unsigned char> readAllBytes(const std::string& path);
bool writeAllBytes(const std::string& path, const std::vector<unsigned char>& data);

void printFileToConsole(const std::string& title, const std::string& path);

unsigned int shiftFromWord(const std::string& word);

void encodeCaesar(const std::vector<unsigned char>& src,
                  const Notebook& nb,
                  std::vector<unsigned char>& encoded,
                  std::array<StatItem, ALPHABET>& stat);

void decodeCaesar(const std::vector<unsigned char>& encoded,
                  const Notebook& nb,
                  std::vector<unsigned char>& decoded);

void printStatsTable(const std::array<StatItem, ALPHABET>& stat,
                     std::size_t sourceLen,
                     std::size_t notebookSize);
