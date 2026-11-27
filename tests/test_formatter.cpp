//测试每次通过localtime_r获取日期时间和重用内存获取内存
#include<iostream>
#include<chrono>
#include<sys/time.h>
void test(std::size_t nums){
    auto empty_loop_begin = std::chrono::steady_clock::now();
    for(std::size_t i=0;i<nums;i++){
        time_t time0;
        time(&time0);
    }
    auto empty_loop_end = std::chrono::steady_clock::now();
    auto result_empty=std::chrono::duration_cast<std::chrono::microseconds>(empty_loop_end-empty_loop_begin);

    auto repeat_loop_begin = std::chrono::steady_clock::now();
    std::tm time_result;
    for(std::size_t i=0;i<nums;i++){
        time_t time0;
        time(&time0);
        std::tm *tmp=localtime_r(&time0,&time_result);
    }
    auto repeat_loop_end = std::chrono::steady_clock::now();
    auto result_repeat=std::chrono::duration_cast<std::chrono::microseconds>(repeat_loop_end-repeat_loop_begin);
    
    auto _loop_begin = std::chrono::steady_clock::now();
    for(std::size_t i=0;i<nums;i++){
        static time_t tmp_cache=0;
        time_t time0;
        time(&time0);
        if(tmp_cache!=time0){
            std::tm *tmp=localtime_r(&time0,&time_result);
            tmp_cache=time0;
        }
    }
    auto _loop_end = std::chrono::steady_clock::now();
    auto result=std::chrono::duration_cast<std::chrono::microseconds>(_loop_end-_loop_begin);
    
    std::cout<<"空循环操作耗时:"<<result_empty.count()<<" us\n";
    std::cout<<"无忧化循环操作耗时:"<<result_repeat.count()<<" us\n";
    std::cout<<"优化操作耗时:"<<result.count()<<" us\n";
}

int main(int arg,char **args){
    if(arg!=2){
        return -1;
    }
    test(std::atol(args[1]));
}