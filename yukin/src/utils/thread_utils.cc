#include<algorithm>
#include<memory>
#include<cstring>
#include<functional>
#include<memory>
#include<thread>
#include<utility>

#if defined(__linux__)
#include<pthread.h>
#include<sys/syscall.h>
#include<unistd.h>
#elif defined(_WIN32)
//删除古老东西
#ifndef WIN32_LEAN_AND_MEAN
#define WIN32_LEAN_AND_MEAN
#endif

#ifndef NOMINMAX
#define NOMINMAX
#endif

#include<windos.h>
#endif

#include"yukin/utils/thread_utils.h"
#include"yukin/utils/string_utils.h"
#include"yukin/macros.h"

namespace yukin{
    namespace{
        #if defined(_WIN32)
        struct LocalFreeDeletor{
            void operator()(wchar_t* value) const noexcept{
                if(value!=nullptr){
                    (void)::LocalFree(value);
                }
            }
        };
        #endif

        [[nodiscard]] std::string GetNativeThreadName() noexcept{
            try{
                #if defined(__linux__)
                    std::array<char,16> native_name{};
                    if(pthread_getname_np(pthread_self(),
                                        native_name.data(),
                                        native_name.size())!=0) {
                        return{};
                    }
                    return std::string(native_name.data());
                #elif defined(_WIN32)
                    PWSTR raw_name=nullptr;
                    if(FAILED(::GetThreadDescription(::GetCurrentThread(),&raw_name))){
                        return {};
                    }
                    const std::unique_ptr<wchar_t,LocalFreeDeleter> native_name(raw_name);
                    if(native_name==nullptr){
                        return {};
                    }
                    return StringUtils::WstringToString(std::wstring_view(native_name.get()));
                #else
                    return {};
                #endif
            }
            catch(...){
                return {};
            }
        }
        
        void SetNativeThreadNmae(std::string_view name) noexcept{
            #if defined(__linux__)
                std::array<char,16> native_name{};
                const std::size_t name_size=std::min(name.size(),native_name.size()-1);
                std::memcpy(native_name.data(),name.data(),name_size);
                (void)pthread_setname_np(pthread_self(),native_name.data());
            #elif defined(_WIN32)
                try{
                    const std::wstring wide_name =StringUtils::StringToWString(name);
                    if(!wide_name.empty()){
                        (void)::SetThreadDescription(::GetCurrentThread(),wide_name.c_str());
                    }
                }
                catch(...){}
            #else
                (void)name;
            #endif
        }
        constexpr std::string_view DEFAULT_THREAD_NAME="UNKOWN";
        thread_local std::string t_thread_name=GetNativeThreadName();
    }
    u64 GetThreadId() noexcept{
        #if defined(__linux__)
            static thread_local const u64 THREAD_ID=static_cast<u64>(::syscall(SYS_gettid));
        #elif defined(_WIN32)
            static thread_local const u64 THREAD_ID=static_cast<u64>(::GetCurrentThreadId());
        #else
            static thread_local const u64 THREAD_ID=static_cast<u64>(std::hash<std::thread::id>{}(std::this_thread::get_id()));
        #endif
            return THREAD_ID;
    }

    void SetThreadName(std::string name){
        if(name.empty()){
            ASSERT_NOEFFECT2(false,"you passed empty thread name");
            std::string native_name=GetNativeThreadName();
            t_thread_name=native_name.empty()?std::string(DEFAULT_THREAD_NAME):std::move(native_name);
            return;
        }
        t_thread_name=std::move(name);
        SetNativeThreadNmae(t_thread_name);
    }

    std::string_view GetThreadName() noexcept{
        return t_thread_name;
    }
}