#ifndef YUKIN_INCLUDE_YUKIN_MACROS_H
#define YUKIN_INCLUDE_YUKIN_MACROS_H

#include <cassert>
#include <iostream>
#include <cstdint>
/*编写assert宏，使得在生成环境中也能够产生信息，这样避免大规模的if返回语句,注意不要直接使用YUKIN_ASSERT*/
#define YUKIN_ASSERT(x) \
    if(!(x)) [[unlikely]]\
    { \
        std::cerr<<__FILE__<<":"<<__LINE__<< " ASEERT FAILED " << #x <<"\nStacktrace: to do\n";\
        assert(x);\
    }
#define YUKIN_ASSERT2(x,info) \
    if(!(x)) [[unlikely]]\
    { \
        std::cerr<<__FILE__<<":"<<__LINE__<< " ASEERT "<<#x<< " FAILED.["<<info<<"].\nStacktrace: to do\n";\
        assert(x);\
    }
/*处理函数里面需要返回的*/
#define ASSERT_RETVAL(x,val) \
    do{ if(x) [[likely]] break; \
        YUKIN_ASSERT(x);    \
        return  val;    \
    }while(0)

#define ASSERT_RETVAL2(x,val,info) \
    do{ if(x) [[likely]] break; \
        YUKIN_ASSERT2(x,info);    \
        return  val;    \
    }while(0)

#define ASSERT_RETNONE(x) \
    do{ if(x) [[likely]] break; \
        YUKIN_ASSERT(x);    \
        return;    \
    }while(0)

#define ASSERT_RETNONE2(x,info) \
    do{ if(x) [[likely]] break; \
        YUKIN_ASSERT2(x,info);    \
        return;    \
    }while(0)
/*处理不需要做什么*/
#define ASSERT_NOEFFECT(x) \
    do{ if(x) [[likely]] break; \
        YUKIN_ASSERT(x);    \
    }while(0)

#define ASSERT_NOEFFECT2(x,info) \
    do{ if(x) [[likely]] break; \
        YUKIN_ASSERT2(x,info);    \
    }while(0)

/*处理循环体内部需要提前退出的*/
#define ASSERT_BREAK(x) \
    if(!(x)) [[unlikely]]  { \
        YUKIN_ASSERT(x); \
        break;\
    }else{}

#define ASSERT_BREAK2(x,info) \
    if(!(x)) [[unlikely]]  { \
        YUKIN_ASSERT2(x,info); \
        break;\
    }else{}

#define ASSERT_CONTINUE(x) \
    if(!(x)) [[unlikely]]  { \
        YUKIN_ASSERT(x); \
        continue;\
    }else{}

#define ASSERT_CONTINUE2(x,info) \
    if(!(x)) [[unlikely]]  { \
        YUKIN_ASSERT2(x,info); \
        continue;\
    }else{}

/*定义一些非法值*/
#define INVALID64 (~0ULL)
#define INVALID32 0xFFFFFFFF
#define INVALID16 0xFFFF
#define INVALID8  0xFF

#define MAX_UB 0xFF
#define MAX_U16 0xFFFF
#define MAX_U32 0xFFFFFFFF
#define MAX_U64 (~0ULL)

using u8=std::uint8_t;
using s8=std::int8_t;
using u16=std::uint16_t;
using s16=std::int16_t;
using u32=std::uint32_t;
using s32=std::int32_t;
using u64=std::uint64_t;
using s64=std::int64_t;

#endif
