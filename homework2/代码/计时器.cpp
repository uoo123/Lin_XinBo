#include"计时器.h"
	mytime::mytime()
	{
		auto kaishi = std::chrono::high_resolution_clock::now();
	}
	mytime::~mytime()
	{
		auto end = std::chrono::high_resolution_clock::now();
		auto duration = std::chrono::duration_cast<std::chrono::microseconds>(end - kaishi).count();
		std::cout << "耗时为" << " " << duration << "ms";
	}