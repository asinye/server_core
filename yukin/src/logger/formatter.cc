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
    void Formatter::format(const LogRecordView& record,FormattedRecordBuffer &output) const {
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
        output.append(buffer.data(),static_cast<std::size_t>(result.ptr-buffer.data()));
    } 
    //添加额外内容，例如对日志格式进行加入东西  
    class LiteralFormatItem final:public Formatter::FormatItem{
        public:
        explicit LiteralFormatItem(std::string value):m_value(std::move(value)){
        }

        void format(const LogRecordView&,FormattedRecordBuffer &output) const override {
            output.append(m_value);
        }
        private:
        std::string m_value;
    };
    class MessageFormatItem final:public Formatter::FormatItem{
        public:
        void format(const LogRecordView& record,FormattedRecordBuffer &output) const override{
            output.append(record.m_message);
        }
    };
    class LevelFormatItem final:public Formatter::FormatItem{
        public:
        void format(const LogRecordView& record,FormattedRecordBuffer &output) const override{
            output.append(LogLevel::ToString(record.m_level));
        }
    };
    class ElapsedFormatItem final:public Formatter::FormatItem{
        public:
        void format(const LogRecordView& record,FormattedRecordBuffer &output) const noexcept override{
            //耗时统一使用毫秒
            AppendInteger(output,std::chrono::duration_cast<std::chrono::milliseconds>(
                record.m_elapsed).count());
        }
    };
    class LoggerNameFormatItem final:public Formatter::FormatItem{
        public:
        void format(const LogRecordView& record,FormattedRecordBuffer &output) const noexcept override{
            output.append(record.m_loggername);
        }
    };
    class ThreadIdFormatItem final:public Formatter::FormatItem{
        public:
        void format(const LogRecordView& record,FormattedRecordBuffer &output) const  override{
            AppendInteger(output,record.m_threadID);
        }
    };
    class NewLineFormatItem final:public Formatter::FormatItem{
        public:
        void format(const LogRecordView&,FormattedRecordBuffer &output) const  override{
            output.append('\n');
        }
    };
    class DateTimeFormatItem final:public Formatter::FormatItem{
        public:
        explicit DateTimeFormatItem(std::string_view format):m_format(format.empty()?DEFAULT_DATE_FORMAT:format){}
        //同1s内少调用,这里考虑使用static,进行缓存操作
        void format(const LogRecordView& record,FormattedRecordBuffer &output) const  override{
            static thread_local time_t last_second=0;
            static thread_local char cache_date_time[20]={'\0'};
            const auto duration=record.m_timestamp.time_since_epoch();
            const time_t current_second=static_cast<time_t>(std::chrono::duration_cast<std::chrono::seconds>(duration).count());
            if(current_second!=last_second){
                std::tm buffer{};
                #if defined(_WIN32)
                const errno_t result=localtime_s(&buffer,&current_second);
                ASSERT_RETNONE2(result==0,"failed to convert log time to local time");
                #else
                //现代操作系统取时间会读一块共享内存的内容
                const std::tm *result=localtime_r(&current_second,&buffer);
                ASSERT_RETNONE2(result != nullptr,"failed to convert log time to local time");
                #endif
                const std::size_t size = std::strftime(cache_date_time,sizeof(cache_date_time),m_format.c_str(),&buffer);
                ASSERT_RETNONE2(size !=0,"failed to format log time");
                last_second =current_second;
            }
            output.append(cache_date_time);
        }
        private:
        std::string m_format;
    };
    
    class MicrosecondsFormatItem final:public Formatter::FormatItem{
        public:
        void format(const LogRecordView& record,FormattedRecordBuffer &output) const override{
            const auto total_microseconds=std::chrono::duration_cast<std::chrono::milliseconds>(
                record.m_timestamp.time_since_epoch()).count();
            s64 microseconds = total_microseconds%1000000;
            if(microseconds<0){
                microseconds = microseconds + 1000000;
            }
            auto remain=static_cast<u32>(microseconds);
            std::array<char,MICROSECONDS_WIDTH> digits;
            for (int i = digits.size()-1; i >= 0; i--)
            {
                digits[i]=remain%10;
                remain=remain/10;
            }
            output.append(digits.data(),digits.size());
            
        }
        private:
        static constexpr std::size_t MICROSECONDS_WIDTH = 6;
    };
    
    class FileNameFormatItem final : public Formatter::FormatItem{
        public:
        void format(const LogRecordView& record,FormattedRecordBuffer &output) const override{
            output.append(record.m_fileName);
        }
    };
    
    class LineFormatItem final : public Formatter::FormatItem{
        public:
        void format(const LogRecordView& record,FormattedRecordBuffer &output) const override{
            output.append(record.m_line);
        }
    };
    
    class TabFormatItem final : public Formatter::FormatItem{
        public:
        void format(const LogRecordView&,FormattedRecordBuffer &output) const  override{
            output.append('\t');
        }
    };

    class FiberIdFormatItem final:public Formatter::FormatItem{
        public:
        void format(const LogRecordView& record,FormattedRecordBuffer &output) const  override{
            AppendInteger(output,record.m_fiberID);
        }
    };

    class ThreadNameFormatItem final:public Formatter::FormatItem{
        public:
        void format(const LogRecordView& record,FormattedRecordBuffer &output) const  override{
            output.append(record.m_threadName);
        }
    };

using FormatItemFactory = std::unique_ptr<Formatter::FormatItem>(*)(std::string_view);

template<typename Item>
[[nodiscard]] std::unique_ptr<Formatter::FormatItem> CreateSimpleFormatItem(std::string_view){
    return std::make_unique<Item>();
}

template<typename Item>
[[nodiscard]] std::unique_ptr<Formatter::FormatItem> CreateConfigFormatItem(std::string_view format){
    return std::make_unique<Item>(format);
}

//"%d%T%t%T%F%T%N%T[%p]%T%f:%l%T%m%n"
[[nodiscard]] const std::unordered_map<char,FormatItemFactory>& GetFormatiItemFactories(){
    static const std::unordered_map<char, FormatItemFactory> FORMAT_ITEM_FACTORIES{
        {'m', &CreateSimpleFormatItem<MessageFormatItem>},
        {'p', &CreateSimpleFormatItem<LevelFormatItem>},//代表日志等级
        {'r', &CreateSimpleFormatItem<ElapsedFormatItem>},//r代表Elapsed
        {'c', &CreateSimpleFormatItem<LoggerNameFormatItem>},//代表日志器名称
        {'t', &CreateSimpleFormatItem<ThreadIdFormatItem>},//线程ID
        {'n', &CreateSimpleFormatItem<NewLineFormatItem>},// 换行符
        {'d', &CreateConfigFormatItem<DateTimeFormatItem>},//日期
        {'u', &CreateSimpleFormatItem<MicrosecondsFormatItem>},//毫秒数
        {'f', &CreateSimpleFormatItem<FileNameFormatItem>},//文件名
        {'l', &CreateSimpleFormatItem<LineFormatItem>},//行数
        {'T', &CreateSimpleFormatItem<TabFormatItem>},//制表符
        {'F', &CreateSimpleFormatItem<FiberIdFormatItem>},//协程ID
        {'N', &CreateSimpleFormatItem<ThreadNameFormatItem>},//线程名
    };
    return FORMAT_ITEM_FACTORIES;
}

[[nodiscard]] std::unique_ptr<Formatter::FormatItem> CreateFormatItem(char directive,std::string_view format){
    const auto& factories = GetFormatiItemFactories();
    const auto it = factories.find(directive);
    ASSERT_RETVAL2(it!=factories.end(),nullptr,"unkonw logger format directive:"<<directive);
    return it->second(format);
}
//向里面插入文字或者其他内容
void Formatter::addLiteral(std::string& literal){
    if(literal.empty()) return;
    m_items.push_back(std::make_unique<LiteralFormatItem>(std::move(literal)));
    literal.clear();
}
//解析格式
int Formatter::parse(){
    std::string literal;
    for(std::size_t i=0;i<m_pattern.size();++i){
        if(m_pattern[i]!='%'){
            literal.push_back(m_pattern[i]);
            continue;
        }
        ASSERT_RETVAL2(i+1<m_pattern.size(),-1,"logger format pattern ends with an in complete directive");
        const char directive=m_pattern[++i];
        if(directive=='%'){
            literal.push_back('%');
            continue;
        }
        addLiteral(literal);
        std::string_view item_format;
        if(i+1<m_pattern.size()&&m_pattern[i+1]=='{'){
            const std::size_t closing_brace=m_pattern.find('}',i+2);
            ASSERT_RETVAL2(closing_brace!=std::string::npos&&closing_brace!=(i+2),-2,"missing a closing brace or empty");
            item_format=std::string_view(m_pattern).substr(i+2,closing_brace-i-2);
            i=closing_brace;
        }
        m_items.push_back(CreateFormatItem(directive,item_format));
    }
    addLiteral(literal);
    for(const auto& item:m_items){
        ASSERT_RETVAL2(item!=nullptr,-3,"logger formmater contains a null format item");
    }
    return 0;
}
}
