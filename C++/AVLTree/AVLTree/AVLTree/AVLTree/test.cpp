#define _CRT_SECURE_NO_WARNINGS 1 
#include<iostream>
#include<vector>
#include"AVLTree.h"
using namespace std;

void AVLtest()
{
	
		const int N = 100000;
		vector<int> v;
		v.reserve(N);
		srand(time(0));
		for (size_t i = 0; i < N; i++)
		{
			v.push_back(rand() + i);
		}
		
			size_t begin2 = clock();
		AVLTree<int> t;
		for (auto e : v)
		{
			t.Insert(e);
		}
		size_t end2 = clock();
		cout << "Insert:" << end2 - begin2 << endl;
		cout << t.IsBalanceTree() << endl;
		cout << "Height:" << t.Height() << endl;
		
		size_t begin1 = clock();
		// 确定在的值
		/*for (auto e : v)
		{
		t.Find(e);
		}*/
		// 随机值
		for (size_t i = 0; i < N; i++)
		{
			t.Find((rand() + i));
		}
		size_t end1 = clock();
		cout << "Find:" << end1 - begin1 << endl;
	
}

int main()
{
	AVLtest();
	return 0;
}