#include <iostream>
#include "Graf.h"
#include <stdexcept>
#include <algorithm>

// Асимптотическая сложность = O(N + V), N - число узлов, V - число рёбер
void Graf::dfs(pNode node, int parent_num, int &timer)
{
	node->tin = timer;
	node->low = timer;
	++timer;
	bool flag = false;

	for (pNode v : node->next) {
		if (v->tin == -1) { // не посещён
			if (node == head)
				++children;
			dfs(v, node->number, timer); // рекурсивно запускаем dfs для соседней точки (потомка)
			if (node->low > v->low) // обновляем low для node
				node->low = v->low;

			if (v->low >= node->tin && node != head) { // если сработало условие на точку сочленения для node и node не корень - добавляем её в рез. массив
				flag = true;
			}
		}
		else if (v->tin != -1 && v->number != parent_num) { // уже посещён и не родитель - обратное ребро
			if (node->low > v->tin) // обновляем low для node
				node->low = v->tin;
		}
	}
	if (flag)
		critical_points.push_back(node->number);
}

void Graf::init_graf(std::ifstream& file) 
{
	int N;
	file >> N;
	Node** array = new Node * [N] {nullptr};
	while (!file.eof()) {

		int num1, num2;
		file >> num1; file >> num2;
		if (array[num1] == nullptr) {
			array[num1] = new Node(num1);
			if (head == nullptr)
				head = array[num1];
		}
		if (array[num2] == nullptr) {
			array[num2] = new Node(num2);
		}
		array[num1]->next.push_back(array[num2]);
		array[num2]->next.push_back(array[num1]);
	}

	/*for (int i = 0; i < N; ++i) {
		for (int j = 0; j < array[i]->next.size(); ++j) {
			std::cout << array[i]->number << " " << array[i]->next[j]->number << "\n";
		}
	}*/
}

void Graf::search_critical_points()
{
	if (head) {
		int timer = 0;
		dfs(head, -1, timer);
		if (children >= 2)
			critical_points.push_back(head->number);
	}
}

void Graf::print_critical_points()
{
	std::cout << "Critical points: ";
	std::sort(critical_points.begin(), critical_points.end());
	for (int point : critical_points) {
		std::cout << point << " ";
	}
	std::cout << "\n\n";
}
