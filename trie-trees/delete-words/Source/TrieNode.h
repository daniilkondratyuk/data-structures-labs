#pragma once
#include <unordered_map>


class TrieNode {
public:
    std::unordered_map<char, TrieNode*> children; // хеш-таблица дл€ записи потомков узла
    int count = 0; //  оличество дублей слова
    bool is_end_of_word = false; // флаг дл€ указани€, €вл€етс€ ли буква концом какого-либо слова


    // деструктор дл€ удалени€ узла
    ~TrieNode() {
        // проходимс€ по указател€м на узлы потомков и очищаем пам€ть
        for (auto it = children.begin(); it != children.end(); ++it) {
            delete it->second;
        }
    }
};