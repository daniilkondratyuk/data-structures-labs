#pragma once
#include <vector>

struct Node {
	short number;
	short tin;
	short low;
	std::vector<Node*> next;

	Node(short num) {
		tin = -1;
		low = -1;
		number = num;
	}
};