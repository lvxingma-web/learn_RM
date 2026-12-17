#define _CRT_SECURE_NO_WARNINGS 1 
#include"mymap.hpp"
#include"myset.hpp"

int main()
{
	lv::map<int, int> mm;
	mm.insert({ 1,2 });
	mm.insert({ 12,2 });

	return 0;
}