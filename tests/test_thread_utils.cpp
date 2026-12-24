#include<string>
#include<thread>
#include<iostream>
#include"yukin/utils/thread_utils.h"

#if defined(__linux__)
#include<pthread.h>
#endif

int main(){
    std::cout<<"1:main thread id:"<<yukin::GetThreadId()<<std::endl;
    std::cout<<"2:mian thread name: "<<yukin::GetThreadName()<<std::endl;
    sleep(30);//top -H -p
    yukin::SetThreadName("mianthread");
    std::cout<<"3:mian thread name: "<<yukin::GetThreadName()<<std::endl;
    sleep(10);
    yukin::SetThreadName("希耶尔老师");
    std::cout<<"4:mian thread name: "<<yukin::GetThreadName()<<std::endl;
    sleep(10);
    yukin::SetThreadName("希耶尔老师,教教我吧，呵呵");
    std::cout<<"5:mian thread name: "<<yukin::GetThreadName()<<std::endl;
    std::thread worker([](){
        std::cout<<"6:subthread id: "<<yukin::GetThreadId()<<std::endl;
        std::cout<<"7: subthread name: "<<yukin::GetThreadName()<<std::endl;
        sleep(10);
        yukin::SetThreadName("YUKIN ASUNA link start");    
        std::cout<<"8: subthread name: "<<yukin::GetThreadName()<<std::endl;
        sleep(10);
        yukin::SetThreadName("");
        std::cout<<"9: subthread name: "<<yukin::GetThreadName()<<std::endl;
    });
    worker.join();
}