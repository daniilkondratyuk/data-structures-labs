#pragma once

#include <iostream>
#include <vector>
#include <unordered_set>
#include <algorithm>
#include <fstream>


// ‘ункци€ ищет пересечение, использу€ unordered_set
std::vector<int> find_intersection(const std::vector<std::vector<int>>& arrays)
{
    if (arrays.empty()) return {};

    std::unordered_set<int> intersection(arrays[0].begin(), arrays[0].end());

    for (size_t i = 1; i < arrays.size(); ++i) {
        std::unordered_set<int> current_set(arrays[i].begin(), arrays[i].end());

        auto ptr = intersection.begin();
        while (ptr != intersection.end()) {
            if (!current_set.count(*ptr)) {
                ptr = intersection.erase(ptr);
            }
            else {
                ++ptr;
            }
        }
        if (intersection.empty())
            break;
    }

    return std::vector<int>(intersection.begin(), intersection.end());
}


// ‘ункци€ заполн€ет вектор векторов
void fill(std::vector<std::vector<int>>& arrays, std::ifstream &file) {
    int N = arrays.size();
    for (int i = 0; i < N; ++i) {

        int size;
        file >> size;
        arrays[i].resize(size);

        for (int j = 0; j < size; ++j) {
            file >> arrays[i][j];
        }
    }
}


// ‘ункци€ печатает пересечение
void print_intersection(const std::vector<int>& intersection) {
    if (intersection.empty())
        std::cout << "Intersection is empty\n";
    else {
        std::cout << "Intersection: ";
        for (int num : intersection) {
            std::cout << num << " ";
        }
        std::cout << '\n';
    }
}