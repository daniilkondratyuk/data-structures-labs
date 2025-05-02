#include <iostream>
#include <vector>
#include <fstream>
#include "Find_intersection.h"


int main()
{
    std::ifstream file;
    std::string path;
    std::cout << "Enter path to test file: "; std::cin >> path;
    file.open(path);

    if (file.is_open()) {

        int N;
        file >> N;
        std::vector<std::vector<int>> arrays(N);

        fill(arrays, file);

        std::vector<int> result = find_intersection(arrays);

        print_intersection(result);

        file.close();
    }
    else {
        std::cout << "Error to open file:" << path << '\n';
    }
}


/* int N;
std::cout << "Enter the number of arrays: ";
std::cin >> N;

std::vector<std::vector<int>> arrays(N);
for (int i = 0; i < N; ++i) {
    int size;
    std::cout << "Enter the size of array " << i + 1 << ": ";
    std::cin >> size;

    std::cout << "Enter elements of array " << i + 1 << ": ";
    arrays[i].resize(size);
    for (int j = 0; j < size; ++j) {
        std::cin >> arrays[i][j];
    }
}*/