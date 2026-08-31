#pragma once

#include <string>
#include <string_view>
#include <vector>

#include "../base/buffer.h"

namespace vireo {

    enum class ParseStatus { Ok, NeedMore, Error };

    struct Command {
        std::vector<std::string> args;
    };

    ParseStatus parse_command(Buffer& in, Command& out, std::string& err);

    std::string encode_simple(std::string_view s);
    std::string encode_error(std::string_view s);
    std::string encode_integer(long long  i);
    std::string encode_bulk(std::string_view s);
    std::string encode_null_bulk(std::string_view s);

    bool iequals(std::string_view a, std::string_view b);
}

