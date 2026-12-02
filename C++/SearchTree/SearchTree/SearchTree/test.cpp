#define _CRT_SECURE_NO_WARNINGS 1 
#include"SearchTree.hpp"
#include<vector>

int main()
{
	std::vector<int> v1 = { 1,3,6,5,7,10 };
	BSTree<int> t1;
	for (const auto& c : v1)
	{
		t1.Insert(c);
	}
	t1.InOrder();

	if (t1.Find(4) != nullptr)
	{
		std::cout << "找到了" << std::endl;
	}
	else {
		std::cout << "没找到" << std::endl;
	}

	t1.Erase(3);
	t1.InOrder();
	
	return 0;
}