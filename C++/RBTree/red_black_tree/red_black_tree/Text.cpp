#define _CRT_SECURE_NO_WARNINGS 1 
#include"RBTree.h"

void text01()
{
	RBTree<int, int> t;
	for (int i = 0; i < 10000; ++i)
	{
		int x = rand();
		t.Insert(std::make_pair(x, x));
	}
	std::cout << t.IsBalance() << std::endl;   // Ó¦Êä³ö 1
}

int main()
{
	RBTree<int, int> rb;
	rb.Insert({ 1,2 });
	rb.Insert({ 3,2 });
	rb.Insert({ 2,2 });

	text01();


	return 0;
}