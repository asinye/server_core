#include "yukin/macros.h"
#include <type_traits>
#include <limits>

static_assert(sizeof(u8) == 1 && std::is_unsigned_v<u8>);
static_assert(sizeof(s8) == 1 && std::is_signed_v<s8>);
static_assert(sizeof(u16) == 2 && std::is_unsigned_v<u16>);
static_assert(sizeof(s16) == 2 && std::is_signed_v<s16>);
static_assert(sizeof(u32) == 4 && std::is_unsigned_v<u32>);
static_assert(sizeof(s32) == 4 && std::is_signed_v<s32>);
static_assert(sizeof(u64) == 8 && std::is_unsigned_v<u64>);
static_assert(sizeof(s64) == 8 && std::is_signed_v<s64>);

static_assert(MAX_UB == std::numeric_limits<u8>::max());
static_assert(MAX_U16 == std::numeric_limits<u16>::max());
static_assert(MAX_U32 == std::numeric_limits<u32>::max());
static_assert(MAX_U64 == std::numeric_limits<u64>::max());

void test_types_and_constants()
{
    ASSERT_NOEFFECT(sizeof(u8) == 1 && std::is_unsigned_v<u8>);
    ASSERT_NOEFFECT(sizeof(s8) == 1 && std::is_signed_v<s8>);
    ASSERT_NOEFFECT(sizeof(s16) == 2 && std::is_signed_v<s16>);
    ASSERT_NOEFFECT(sizeof(u16) == 2 && std::is_unsigned_v<u16>);
    ASSERT_NOEFFECT(sizeof(u32) == 4 && std::is_unsigned_v<u32>);
    ASSERT_NOEFFECT(sizeof(s32) == 4 && std::is_signed_v<s32>);
    ASSERT_NOEFFECT(sizeof(u64) == 8 && std::is_unsigned_v<u64>);
    ASSERT_NOEFFECT(sizeof(s64) == 8 && std::is_signed_v<s64>);

    ASSERT_RETNONE(MAX_UB == std::numeric_limits<u8>::max());
    ASSERT_RETNONE(MAX_U16 == std::numeric_limits<u16>::max());
    ASSERT_RETNONE2(MAX_U32 == std::numeric_limits<u32>::max(), "this is test for2");
    ASSERT_RETNONE2(MAX_U64 == std::numeric_limits<u64>::max(), "this is test for2");
}

[[nodiscard]] int test_asser_retval(){
    ASSERT_RETVAL(false,-1);
    return 0;
}

[[nodiscard]] int test_asser_retval2(){
    ASSERT_RETVAL2(false,-2,"test retval2");
    return 0;
}

void test_assert_macros(){
    ASSERT_NOEFFECT2(true,"this is not trigger an assertion.");
    int never_reached =5;
    int i=0;
    for(i=0;i<10;++i){
        ASSERT_CONTINUE(i!=never_reached);
        std::cout<<"A------"<<i<<std::endl;
    }
    std::cout<<"A--------------------------------------"<<i<<std::endl;
    
    for(i=0;i<10;++i){
        ASSERT_CONTINUE2(i!=never_reached,"loop id should not be"<<i);
        std::cout<<"B------"<<i<<std::endl;
    }
    std::cout<<"B--------------------------------------"<<i<<std::endl;
    
    for(i=0;i<10;++i){
        ASSERT_BREAK(i!=never_reached);
        std::cout<<"C------"<<i<<std::endl;
    }
    std::cout<<"C--------------------------------------"<<i<<std::endl;
    
    for(i=0;i<10;++i){
        ASSERT_BREAK2(i!=never_reached,"loop id should not be"<<i);
        std::cout<<"D------"<<i<<std::endl;
    }
    std::cout<<"D--------------------------------------"<<i<<std::endl;
    
    for(i=0;i<10;++i){
        ASSERT_NOEFFECT(i!=never_reached);
        std::cout<<"E------"<<i<<std::endl;
    }
    std::cout<<"E--------------------------------------"<<i<<std::endl;
    for(i=0;i<10;++i){
        ASSERT_NOEFFECT2(i!=never_reached,"loop id should not be"<<i);
        std::cout<<"F------"<<i<<std::endl;
    }
    std::cout<<"F--------------------------------------"<<i<<std::endl;
}

int main(){
#ifdef YUKIN_DEBUG
    std::cout<<"DEBUG MODE"<<std::endl;
#endif
#ifdef NDEBUG
    std::cout<<"NDEBUG MODE"<<std::endl;
#endif
    test_types_and_constants();
    test_assert_macros();
    auto i=test_asser_retval();
    auto j=test_asser_retval2();
    std::cout<<i<<"+++++"<<j<<std::endl;
    return EXIT_SUCCESS;
}