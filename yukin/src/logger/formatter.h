/*控制日期输出的格式,根据日志记录信息组装成一条完整的记录*/
#ifndef YUKIN_SRC_LOGGER_FORMATTER_H
#define YUKIN_SRC_LOGGER_FORMATTER_H

#include <memory>
#include <string>
#include <vector>

#include "buffer.h"
#include "buffer_config.h"
#include "log_record.h"

namespace yukin::detail{
using FormattedRecordBuffer = InlineBuffer<FORMTTED_RECORD_INLINE_CAPACITY>;

class Formatter final{
    public:
    class FormatItem
    {
    public:
        virtual ~FormatItem()=default;
        virtual void format(const LogRecordView& record,FormattedRecordBuffer &output) const =0;
    };

    explicit Formatter(std::string_view pattern);
    void format(const LogRecordView& record,FormattedRecordBuffer &output) const ;
    [[nodiscard]] const std::string &getPattern() const noexcept{ return m_pattern;}
    private:
    int parse() ;
    void addLiteral(std::string & literal) ;
    //控制格式
    std::string m_pattern = "";
    std::vector<std::unique_ptr<FormatItem>> m_items;
};

}

#endif