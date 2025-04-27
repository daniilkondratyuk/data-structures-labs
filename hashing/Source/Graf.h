#pragma once
#include "Node.h"
#include <fstream>
typedef Node* pNode;

class Graf {
	int children;
	pNode head;

	void dfs(pNode node, int parent_num, int &timer);

	std::vector<int> critical_points;

public:
	

	Graf() {
		children = 0;
		head = nullptr;
	}
	~Graf() {
		if (head) {
			delete head; head = nullptr;
		}
	}

	void init_graf(std::ifstream& file);

	void search_critical_points();

	void print_critical_points();
};