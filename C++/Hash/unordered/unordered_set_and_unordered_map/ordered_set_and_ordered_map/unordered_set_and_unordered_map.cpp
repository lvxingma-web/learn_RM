#define _CRT_SECURE_NO_WARNINGS 1 
#include<iostream>
#include<unordered_set>
#include<unordered_map>

int main()
{
	int array[] = { 1,3,7,4,6,7,8 };
	std::vector<std::pair<int, int>> v1;
	//v1.insert(pos,data);
	for(int i = 0; i < 10 ; i++)
	{
		v1.push_back({ i,i });
	}
	std::unordered_map<int,int> um;
	for (auto& v : v1)
	{
		um.insert(v);
	}
	std::unordered_set<int> us;
	for (auto& c : array)
	{
		us.insert(c);
	}

	for (auto& c : us)
	{
		std::cout << c << ' ';
	}
	std::cout << std::endl;

	for (auto& c : um)
	{
		std::cout << c.first << ':' << c.second << ' ';
	}
	std::cout << std::endl;

	um.erase(5);
	um[3] = 4;

	for (auto& c : um)
	{
		std::cout << c.first << ':' << c.second << ' ';
	}
	std::cout << std::endl;



	std::unordered_set<int>::iterator i = us.find(3);
	std::cout << *i << std::endl;
	return 0;
}