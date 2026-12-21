#ifndef YUKIN_SRC_LOGGER_BUFFER_H
#define YUKIN_SRC_LOGGER_BUFFER_H

#include <algorithm>
#include <array>
#include <cstddef>
#include <cstring>
#include <streambuf>
#include <string_view>
#include <vector>
#include "buffer_config.h"
/*控制日志缓冲区内存空间分布在栈上还是堆上？小的在栈上，大的在堆上*/
namespace yukin::detail{
template<std::size_t INLINE_CAPCITY>
class InlineBuffer{
public:
    void append(const char *data,std::size_t len){
        if(len== 0)
            return;
        if(m_overflow.empty() && m_size+len<=INLINE_CAPCITY){
           std::memcpy(m_line.data()+m_size,data,len);
           m_size+=len;
           return; 
        }
        if(m_overflow.empty()){
            const std::size_t required_capacity=m_size+len;
            m_overflow.reserve(std::max(INLINE_CAPCITY<<1,required_capacity));
            m_overflow.insert(m_overflow.end(),m_line.data(),m_line.data()+m_size);
        }

        m_overflow.insert(m_overflow.end(),data,data+len);
        m_size=m_overflow.size();
    }
    void append(std::string_view value){
        append(value.data(),value.size());
    }
    void append(char c){
        append(&c,1);
    }
    [[nodiscard]] const char* data() const noexcept{
        return m_overflow.empty()?m_line.data():m_overflow.data();
    }
    [[nodiscard]] std::size_t size() const noexcept{
        return m_size;
    }

    [[nodiscard]] std::string_view view() const noexcept{
        return {data(),size()};
    }
private:
    /*存储短日志*/
    std::array<char,INLINE_CAPCITY> m_line{};
    /*长日志*/
    std::vector<char> m_overflow;
    std::size_t m_size=0;
};  
//适配器模式，适配streambuf，优点是可以使用streambuf里面的成员函数，同时可以随时看到缓冲区的内容
template<std::size_t INLINE_CAPACITY>
class SmallStreamBuffer final: public std::streambuf
{
private:
    InlineBuffer<INLINE_CAPACITY>& m_buffer; 
public:
    explicit SmallStreamBuffer(InlineBuffer<INLINE_CAPACITY>& m_buffer) noexcept
    :m_buffer(m_buffer){}
protected:
    std::streamsize xsputn(const char *data,std::streamsize size) override{
        if(size<=0) return 0;
        m_buffer.append(data,size);
        return size;
    }

    int_type overflow(int_type character) override{
        /*文件终止值*/
        if(traits_type::eq_int_type(character,traits_type::eof()))
            return traits_type::not_eof(character);
        m_buffer.append(traits_type::to_char_type(character));
        return character;
    }
};
}
#endif