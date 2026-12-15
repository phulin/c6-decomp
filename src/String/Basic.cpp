#include "String/Basic.hpp"

namespace String::Details {

const char* GetUniversalEmptyBasicString() noexcept {
    static const struct {
        BasicStringHeader header;
        char text[8];
    } empty{};
    return empty.text;
}

} // namespace String::Details
