#include"test.h"
void test1()
{
	std:: vector<int>v;
	mytime t;
	for (int i = 0; i < 10000000; i++)
	{
		v.push_back(i);
	}
}
void test2()
{
	std::vector<int>v;
	v.resize(10000);
	mytime t;
	for (int i = 0; i < 10000; i++)
	{
		v[i] += 1;
	}
}
void test3()
{
	std::vector<int>v;
	for (int i = 0; i < 10000000; i++)
	{
		v.push_back(i);
	}
	mytime t;
	for (int i = 0; i < 10000; i++)
	{
		v.pop_back();
	}
}