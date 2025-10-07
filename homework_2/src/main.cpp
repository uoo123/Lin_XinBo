#include "tim.hpp"
#include "imitate_vector.hpp"

int main()
{
    /************************模拟栈**************************/

    custom::Vector<int> vec;

    /**************************入栈**************************/

    custom::Timer timer_1;
    for(int i=0;i<10000;i++)
    {
        vec.push_back(i);
    }
    std::cout<<"It costs "<<timer_1.elapsed()<<" ms"<<std::endl;
    std::cout << "Push complete!"<<std::endl<<std::endl;

   /**************************更改**************************/

    custom::Timer timer_2;
    for (int i=0;i<10000;i++)
    {
    vec[i] += 1;
    }
    std::cout<<"It costs "<<timer_2.elapsed()<<" ms"<<std::endl;
    std::cout << "Modify complete!"<<std::endl<<std::endl;

    /**************************出栈**************************/

    custom::Timer timer_3;
    for (int i=0;i<10000; i++)
    {
    vec.pop_back();
    }

    std::cout<<"It costs "<<timer_3.elapsed()<<" ms"<<std::endl;
    std::cout << "Delete complete!"<<std::endl<<std::endl;
    std::cout << "The current size of vector is "<<vec.size() <<std::endl;
    if(vec.empty())     std::cout << "Empty!" << std::endl;
    else                std::cout << "Not empty!" << std::endl;
}