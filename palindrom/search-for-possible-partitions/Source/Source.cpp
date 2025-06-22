#include <iostream>
#include <vector>
#include <string>


bool isPalindrome(const std::string& str) {
    int n = str.length();
    for (int i = 0; i < n / 2; ++i) {
        if (str[i] != str[n - i - 1]) {
            return false;
        }
    }
    return true;
}

// Рекурсивная функция для поиска всех возможных разбиений строки на палиндромы
void partition(const std::string& s, int start, std::vector<std::string>& current_partition, std::vector<std::vector<std::string>>& result) {
    if (start == s.length()) { // Если достигли конца строки
        result.push_back(current_partition);
        return;
    }

    for (int end = start + 1; end <= s.length(); ++end) {
        std::string substr = s.substr(start, end - start); // Выбираем подстроку от start до end

        if (isPalindrome(substr)) { // Проверяем, является ли подстрока палиндромом
            current_partition.push_back(substr);
            partition(s, end, current_partition, result);
            current_partition.pop_back(); // Удаляем последний элемент для следующего рекурсивного вызова
        }
    }
}

// Главная функция для получения всех возможных разбиений строки на палиндромы
std::vector<std::vector<std::string>> getPalindromicPartitions(const std::string& s) {
    std::vector<std::vector<std::string>> result;
    std::vector<std::string> current_partition;
    partition(s, 0, current_partition, result);
    return result;
}


void printPalindromicPartitions(const std::vector<std::vector<std::string>>& partitions) {
    for (const auto& partition : partitions) {
        for (const auto& palindrome : partition) {
            std::cout << palindrome << " ";
        }
        std::cout << "\n";
    }
}

int main() {
    std::string s;
    std::cin >> s;
    std::vector<std::vector<std::string>> partitions = getPalindromicPartitions(s);
    printPalindromicPartitions(partitions);
    return 0;
}
