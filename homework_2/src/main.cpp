#include"Myvector.cpp"
#include"Timer.cpp"
int main()
{
    custom::Myvector<int>v;
    {
       custom::Timer timer;
       for(int i=0;i<10000;i++)
       {
        v.push_back(i);
       }
    }
    std::cout<<"插入完成"<<std::endl;
    {
        custom::Timer timer;
        for (int i=0;i<10000; i++)
        {
           v.pop_back();
        }
    }
    std::cout<<"删除完成"<<std::endl;
    std::cout << "大小为："<<v.size() <<std::endl;
    if(v.empty())   //empty函数通常在容器为空时返回1
    {
        
        std::cout<<" empty"<<std::endl;
    }
    else {
    {
        std::cout<<" no empty"<<std::endl;
    }
    }
}
