#include <iostream>
#include "Graf.h"

int main()
{
    std::string indicator = "";
    int n_test = 1;
    while (indicator != "no") {
        std::string path = "";
        std::cout << "Give path to file for initialize graf: ";
        std::cin >> path;
        std::cout << "\n";
        std::ifstream file(path);
        if (file.is_open()) {
            std::cout << "Test " << n_test << ".\n"; ++n_test;

            Graf* graf_for_search_cp = new Graf;

            graf_for_search_cp->init_graf(file);
            graf_for_search_cp->search_critical_points();
            graf_for_search_cp->print_critical_points();
        }
        else {
            std::cout << "You`ve specified an incorrect file!\n";
            std::cout << "\n";
        }

        std::cout << "Do you want to continue? (yes/no)\n";
        std::cin >> indicator;
        std::cout << "\n";
    }
}