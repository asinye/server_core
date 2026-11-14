#include <array>
#include <atomic>
#include <cstddef>
#include <cstdint>
#include <iomanip>
#include <iostream>
#include <sstream>
#include  <string>
#include <string_view>
#include <chrono>
#include "logger/buffer.h"

constexpr int RUNS=7;
std::uint64_t g_target=8;
//防止编译器优化测试逻辑
std::atomic<std::uint64_t> BECHMARK_SINK{0};

std::uint64_t Observe(std::string_view value) noexcept{
    return static_cast<std::uint64_t>(value.size()) +
           static_cast<unsigned char>(value.front()) +
           static_cast<unsigned char>(value[value.size()/2]) +
           static_cast<unsigned char>(value.back());
}

std::uint64_t WrtieWithSmallStreamBuffer(std::string_view message){
    yukin::detail::InlineBuffer<yukin::detail::LOG_MESSAGE_INLINE_CAPACITY> buffer;
    yukin::detail::SmallStreamBuffer<yukin::detail::LOG_MESSAGE_INLINE_CAPACITY> stream_buffer(buffer);
    std::ostream stream(&stream_buffer);
    stream << message;
    return Observe(buffer.view());
}

std::uint64_t WriteWithStringStream(std::string_view message){
    std::stringstream stream;
    stream<<message;
    return Observe(stream.view());
}

template<typename Opeartion>
std::chrono::nanoseconds BechmarkWrites(Opeartion &&operation){
    std::uint64_t checksum=0;
    const auto begin=std::chrono::steady_clock::now();
    for(std::uint64_t iter=0;iter<g_target;iter++){
        checksum+=operation();
    }
    const auto end=std::chrono::steady_clock::now();
    BECHMARK_SINK.fetch_xor(checksum,std::memory_order_relaxed);
    return std::chrono::duration_cast<std::chrono::nanoseconds>(end-begin);
}


template<typename Bechmark>
double Run(Bechmark&& bechmark){
    long double total_nanoseconds=0.0L;
    for(int run=0;run<RUNS;++run){
        total_nanoseconds +=static_cast<long double>(bechmark().count());
    }
    return static_cast<double>(total_nanoseconds/RUNS);
}

void PrintResult(std::string_view name,double total_nanoseconds){
    const double nanoseconds_per_operations= total_nanoseconds / static_cast<double>(g_target);
    std::cout<<std::left<<std::setw(14)<<name<<std::right
            <<total_nanoseconds<<" ns \ttotal,"
            <<nanoseconds_per_operations<< "ns/op\n";
}

int main(int argc,char **argv){
    if(argc!=2){
        std::cerr << "Usage: ./test_log_buffer count\n";
        return 1;
    }

    g_target=std::stoull(argv[1]);
    std::cout<<std::fixed<<std::setprecision(2);
    std::cout<<"OPERATOIN:"<<g_target<<",average of"<<RUNS <<"runs\n\n";
    constexpr std::array<std::size_t,6> MESSAGE_SIZES={50,100,200,500,1000,2048};
    for(const auto & message_size:MESSAGE_SIZES){
        const std::string messge(message_size,'x');
        const double small_stream_buffer_nanoseconds=Run([&](){
            return BechmarkWrites([&](){return WrtieWithSmallStreamBuffer(messge);});
        });
        const double stringstream_buffer_nanoseconds=Run([&](){
            return BechmarkWrites([&](){return WriteWithStringStream(messge);});
        });
        std::cout <<"message:"<<message_size<<"characters"<<std::endl;
        PrintResult("SmallStreamBuffer",small_stream_buffer_nanoseconds);
        PrintResult("StringStream",stringstream_buffer_nanoseconds);
        std::cout<<"sppedup:"<<stringstream_buffer_nanoseconds/small_stream_buffer_nanoseconds<<"x\n\n";
    }
    return 0;
}