#pragma once
#include <iostream>
#include <fstream>
#include <string>
#include <vector>
#include <unordered_set>
#include <unordered_map>
#include <algorithm>
#include "TrieNode.h"


class Trie {
private:
    TrieNode* root;


protected:


    // вспомогательная функция удаления, удаляет слово и возвращает true если текущий узел можно удалить за ненадобностью
    bool remove_helper(TrieNode* node, const std::string& word, int depth) {


        // был передан nullptr -> выходим из функции с false
        if (!node) return false;


        // текущая глубина совпадает с длиной слова (обрабатываем последнюю букву слова: word[depth-1])
        if ((size_t)depth == word.size()) {
            if (!node->is_end_of_word) // слова word в дереве нет - оно лишь входит в состав другого ->
                return false; // -> выходим из функции с false

            if (--node->count == 0) // word встречается в дереве только один раз -> 
                node->is_end_of_word = false; // -> сбрасываем count и устанавливаем false
            

            // если потомков нет и буква не конец слова -> возвращаем true - узел не нужен
            return !node->is_end_of_word && node->children.empty();


            // если удаление слова предполагает удаление сразу всех дубликатов
            /*node->count = 0;
            node->is_end_of_word = false;
            return node->children.empty();*/
        }


        // находимся внутри слова word
        char ch = word[depth]; // определяем узел потомка
        if (node->children.find(ch) != node->children.end()) { // нашёлся узел ch

            // выяснилось, что следующий потомок - ненужный -> 
            if (remove_helper(node->children[ch], word, depth + 1)) {
                delete node->children[ch]; // -> освобождаем память из под указателя на узел потомка
                node->children.erase(ch); // -> удаляем пару {ch, node->children[ch]} из контейнера children

                // если потомков нет и буква не конец слова -> возвращаем true - узел не нужен
                return !node->is_end_of_word && node->children.empty();
            }
        }

        // в любой неопределённой ситуации возвращаем false
        return false;
    }





    // вспомогательная функция для печати всех текущих слов с числом дубликатов в файл
    void print_helper(TrieNode* node, std::string& prefix, std::ostream& out) {
        if (node->is_end_of_word) { // дошли до конца некоторого слова
            out << prefix; // печатаем в файл

            if (node->count > 1) // если есть дублткаты ->
                out << " (" << node->count << ")"; // -> печатаем число дубликатов
            out << '\n';
        }

        // перебираем всех потомков текущего узла
        for (std::unordered_map<char, TrieNode*>::iterator it = node->children.begin(); it != node->children.end(); ++it) {

            prefix.push_back(it->first); // добавляем новый символ
            print_helper(it->second, prefix, out); // заходим глубже в рекурсию
            prefix.pop_back(); // при выходе из рекурсии сбрасываем символ (backtracking)
        } 
    }




    // функция поиска числа всех слов в дереве
    void count_words(TrieNode* node, int& total) {
        if (node->is_end_of_word) { // если текущий символ - конец некоторого слова ->
            total += node->count; // -> добавляем к сумме число его дубликатов
        }

        // перебираем потомков
        for (auto it = node->children.begin(); it != node->children.end(); ++it) {
            count_words(it->second, total); // заходим в рекурсию
        }
    }



    /*void collect_words_to_remove(TrieNode* node, std::string& word, const std::unordered_set<char>& letters, std::vector<std::string>& words_to_remove) {
        if (!node) return;

        bool only_from_set = true;
        for (size_t i = 0; i < word.size(); ++i) {
            if (letters.find(word[i]) == letters.end()) {
                only_from_set = false;
                break;
            }
        }

        if (node->is_end_of_word && only_from_set) {
            words_to_remove.push_back(word);
        }

        for (std::unordered_map<char, TrieNode*>::iterator it = node->children.begin(); it != node->children.end(); ++it) {
            word.push_back(it->first);
            collect_words_to_remove(it->second, word, letters, words_to_remove);
            word.pop_back();
        }
    }*/


    // функция для сбора слов на удаление
    void collect_words_to_remove(TrieNode* node, std::string& word, const std::unordered_set<char>& letters, std::unordered_set<std::string>& removed_words) {
        if (!node) return; // передан nullptr -> выходим из функции

        bool only_from_set = true; // флаг = true, если слово подлежит удалению

        // перебор индексов
        for (size_t i = 0; i < word.size(); ++i) {
            if (letters.find(word[i]) == letters.end()) { // текушего символа нет в letters ->
                only_from_set = false; // -> флаг = false
                break; // досрочно выходим из цикла
            }
        }

        // если текущий символ - конец слова и состоит только из символов в letters ->
        if (node->is_end_of_word && only_from_set) {
            removed_words.insert(word); // -> добавляем слово в таблицу
        }

        // перебираем потомков
        for (std::unordered_map<char, TrieNode*>::iterator it = node->children.begin(); it != node->children.end(); ++it) {
            word.push_back(it->first); // добавляем новый символ
            collect_words_to_remove(it->second, word, letters, removed_words); // заходим с увеличенным словом в рекурсию
            word.pop_back(); // при выходе из рекурсии сбрасываем символ (backtracking)
        }
    }







public:
    Trie() { root = new TrieNode(); }
    ~Trie() { delete root; }




    // функция добавления слова
    void insert(const std::string& word) {
        TrieNode* node = root; // временный указатель - изначально указывает на корень 
        for (size_t i = 0; i < word.length(); ++i) { // перебираем индексы
            char ch = word[i]; // получаем очередной символ

            // среди потомков узла node не нашёлся узел с таким символом ->
            if (node->children.find(ch) == node->children.end())
                node->children[ch] = new TrieNode(); // -> создаём его

            node = node->children[ch]; // идём дальше от узла к потомкам пока не закончится word
        }
        node->is_end_of_word = true; // обновляем флаг
        node->count++; // увеличиваем количество вхождений данного слова
    }






    // функция поиска слова
    bool search(const std::string& word) {
        TrieNode* node = root; // временный указатель - изначально указывает на корень
        for (size_t i = 0; i < word.length(); ++i) { // перебираем индексы
            char ch = word[i]; // получаем очередной символ

            // если следующий символ не найден среди потомков текущего узла -> слова точно нет в дереве -> возвращаем false
            if (node->children.find(ch) == node->children.end()) return false;

            // если символ найден, переходим к узлу, соответствующему этому символу
            node = node->children[ch];
        }

        // находимся на последнем символе искомого слова -> возвращаем флаг - явл-ся ли символ концом слова
        return node->is_end_of_word;
    }



    
    // функция удаления слова
    bool remove(const std::string& word) {
        return remove_helper(root, word, 0); // вызываем вспомогательную функцию remove_helper
    }




    // функция печати всех слов с количеством дубликатов в файл out
    void print(std::ostream& out) {
        std::string prefix; // вспомогательная строковая переменная
        int total = 0; // счётчик всех слов
        count_words(root, total); // записываем количество всех слов в счётчик total
        out << "Total words: " << total << '\n'; // печатаем общее кол-во слов в файл
        print_helper(root, prefix, out); // вызываем вспомогательную функцию print_helper
    }


    //void remove_by_letters(const std::unordered_set<char>& letters, std::ostream& out) {
    //    std::string word; // вспомогательная строковая переменная
    //    std::vector<std::string> words_to_remove; // контейнер для сбора всех слов, которые нужно удалить
    //
    //    // записываем все такие слова в words_to_remove с помощью защищённой функции collect_words_to_remove
    //    collect_words_to_remove(root, word, letters, words_to_remove);
    //
    //    std::cout << "Count removed words: " << words_to_remove.size() << "\n";
    //    for (const std::string& w : words_to_remove) {
    //        if (removed_words.find(w) == removed_words.end()) {
    //            removed_words.insert(w);
    //            out << w << '\n';
    //            std::cout << w << '\n';
    //        }
    //        remove(w);
    //    }
    //}


    // функция удаления слов, состоящих из символов переданного множества
    void remove_by_letters(const std::unordered_set<char>& letters, std::ostream& out) {
        std::string word; // вспомогательная строковая переменная
        std::unordered_set<std::string> removed_words; // контейнер для сбора всех слов, которые нужно удалить

        // записываем все такие слова в removed_words с помощью защищённой функции collect_words_to_remove
        collect_words_to_remove(root, word, letters, removed_words);

        std::cout << "Count removed words: " << removed_words.size() << "\n"; // выводим кол-ыо таких слов в консоль

        // перебираем все слова в removed_words
        for (const std::string& w : removed_words) {
            out << w << '\n'; // печатаем слово в файл
            std::cout << w << '\n'; // печатаем слово в консоль
            remove(w); // удаляем слово
        }
    }
};