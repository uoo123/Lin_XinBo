#include "tim.hpp"
#include "imitateSTL.hpp"

int main()
{
    /************************模拟栈**************************/

    custom::Vector<int> vec;
    std::cout << "Vector_imitateSTL"<<std::endl<<std::endl;

    /**************************入栈**************************/

    {
        custom::Timer timer;
        for(int i=0;i<10000;i++)
        {
            vec.push_back(i);
        }
    }
    std::cout << "Push complete!"<<std::endl<<std::endl;

   /**************************更改**************************/

    {
        custom::Timer timer;
        for (int i=0;i<10000;i++)
        {
            vec[i] += 1;
        }
    }
    std::cout << "Modify complete!"<<std::endl<<std::endl;

    /**************************出栈**************************/

    {
        custom::Timer timer;
        for (int i=0;i<10000; i++)
        {
            vec.pop_back();
        }   
    }
    std::cout << "Delete complete!"<<std::endl<<std::endl;

    std::cout << "The current size of vector is "<<vec.size() <<std::endl;
    if(vec.empty())     std::cout << "Empty!" << std::endl;
    else                std::cout << "Not empty!" << std::endl;

    std::cout<< std::endl<<std::endl ;
    std::cout<< "**************************************************"<<std::endl;
    
    /************************模拟数组**************************/

    custom::Array<int, 10000>arr;
    std::cout<< "Array_imitateSTL"<<std::endl<<std::endl;

    /**************************更改**************************/

    {
        custom::Timer timer;
        for(int i=0;i<10000;i++)
        {
            arr[i] += i;
        }
    }
    std::cout << "Modify complete!"<<std::endl<<std::endl;

    /*************************越界检测*************************/

    try{
        arr.at(1000000);
        } catch (const std::exception& ex) {
        std::cout <<ex.what() << std::endl<<std::endl;
        }
    std::cout << "The current size of vector is "<<arr.size()<<std::endl;

    /**************************遍历**************************/

    {
        custom::Timer timer;
        for (int&num:arr)
        {
            num += 1;
        }
    }  

    std::cout << "Traverse complete!"<<std::endl<<std::endl;

    /*************************深度拷贝*************************/

    custom::Array<int, 10000> other_arr;
    {
        custom::Timer timer;
        other_arr = arr;
    }
    std::cout << "Deep copy complete!"<<std::endl<<std::endl;
}