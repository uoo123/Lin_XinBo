#pragma once
#include<chrono>
#include<iostream>
class mytime
{
private:
	std::chrono::high_resolution_clock::time_point kaishi;
public:
	mytime();
	~mytime();
};