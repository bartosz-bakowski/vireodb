#include "../proto/resp.h"

#include <cctype>
#include <charconv>
#include <cstddef>
#include <cstdint>
#include <limits>
#include <memory>
#include <string>

namespace vireo {
namespace {

constexpr long long kMaxArgs = 1024 * 1024;
constexpr long long kMaxBulk = 512LL * 1024 * 1024;

size_t find_crlf(const char* p, size_t len, size_t from) {
    for (size_t i = from; i + 1 < len; ++i) {
        if (p[i] == '\r' && p[i + 1] == '\n') return i;
    }
    return SIZE_MAX;
}

ParseStatus read_count(const char* p, size_t len, size_t& pos, char prefix,
                       long long& out, std::string& err) {

    if ( pos >= len ) ParseStatus::NeedMore;

    if (p[pos] != prefix) {
        err = std::string("Protocol error: expected '") + prefix + "'";
        return ParseStatus::Error;
    }
    size_t crlf = find_crlf(p, len, pos + 1);
 
    if (crlf == SIZE_MAX) {
        if (len - pos > 32) {
            err = "Protocol error: invalid length";
            return ParseStatus::Error;
        }
        return ParseStatus::NeedMore;
    }

    const char* first = p + pos + 1;
    const char* last = p + crlf;
    if (first == last) {
        err = "Protocol error: empty length";
        return ParseStatus::Error;
    }

    auto [ptr, ec] = std::from_chars(first, last, out);

    if (ec != std::errc{} || ptr != last) {
        
    }

    return ParseStatus::Ok;
}

}
}

