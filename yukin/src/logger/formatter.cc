#include "formatter.h"
#include <unordered_map>
#include <charconv>

namespace yukin::detail{
    constexpr std::string_view DEFAULT_DATE_FORMAT = "%Y-%m-%d %H:%M:%S";
    Formatter::Formatter(std::string_view pattern):m_pattern(pattern) {
        if(parse()){
            throw std::invalid_argument("invalid log format, parse failed.");
        }
    }
    void Formatter::format(const LogRecordView& record,FormattedRecordBuffer &output) const noexcept{
        for(const auto &a:m_items){
            a->format(record,output);
        }
    }
    //使用栈上分配，减少内存分配
   template<typename T>
   void AppendInteger(FormattedRecordBuffer &output,T value)noexcept {
        std::array<char,24> buffer{};
        const auto result=std::to_chars(buffer.data(),buffer.data()+buffer.size(),value);
        ASSERT_RETNONE2(result.ec==std::errc{},"trans "<<value<<" to chars failed.");
        output.append(buffer.data(),result.ptr-buffer.data());
    } 

    class LiteralFormatItem final:public Formatter::FormatItem{
        public:
        explicit LiteralFormatItem(std::string value):m_value(value){

        }

        void format(const LogRecordView& record,FormattedRecordBuffer &output) const noexcept{
            output.append(m_value);
        }
        private:
        std::string m_value;
    };
    class MessageFormatItem final:public Formatter::FormatItem{
        public:
        void format(const LogRecordView& record,FormattedRecordBuffer &output) const noexcept{
            output.append(record.m_message);
        }
    };
    class LevelFormatItem final:public Formatter::FormatItem{
        public:
        void format(const LogRecordView& record,FormattedRecordBuffer &output) const noexcept{
            output.append(LogLevel::ToString(record.m_level));
        }
    };
}