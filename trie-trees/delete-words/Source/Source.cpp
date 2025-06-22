#include <iostream>
#include <fstream>
#include <string>
#include <vector>
#include <unordered_set>
#include "Trie.h"


// Функция загрузки слов из текста
std::vector<std::string> load_words_from_file(const std::string& filename);

// Функция загрузки буквенного множества
std::unordered_set<char> load_letters(const std::string& filename);




int main() {
    Trie trie;
    std::vector<std::string> words = load_words_from_file("input.txt");
    for (size_t i = 0; i < words.size(); ++i) {
        trie.insert(words[i]);
    }

    std::ofstream out_all("all_words.txt");
    trie.print(out_all);

    std::unordered_set<char> letters = load_letters("letters.txt");
    std::ofstream out_removed("removed_words.txt");
    trie.remove_by_letters(letters, out_removed);

    std::ofstream out_after_delete("all_words_after_delete.txt");
    trie.print(out_after_delete);

    return 0;
}



// Функция загрузки слов из текста
std::vector<std::string> load_words_from_file(const std::string& filename) {
    std::ifstream file(filename);
    std::vector<std::string> words;
    std::string word;
    while (file >> word) {
        // удаление не-буквенных символов
        word.erase(remove_if(word.begin(), word.end(), [](char c) { return !isalpha(static_cast<unsigned char>(c)); }), word.end());
        
        // преобразование букв в нижний регистр
        transform(word.begin(), word.end(), word.begin(), ::tolower);

        // если слово осталось непустым -> добавляем в контейнер
        if (!word.empty()) words.push_back(word);
    }
    return words;
}

// Функция загрузки буквенного множества
std::unordered_set<char> load_letters(const std::string& filename) {
    std::unordered_set<char> letters;
    std::ifstream file(filename);
    char ch;
    while (file >> ch) {
        letters.insert(tolower(static_cast<unsigned char>(ch))); // преобразование символов в нижний регистр
    }
    return letters;
}