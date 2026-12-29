#include "CivTech/Libs/String/Common/String_Basic.h"

namespace String::Details {

const char* GetUniversalEmptyBasicString() {
    static const struct {
        BasicStringHeader header;
        char text[8];
    } empty{};
    return empty.text;
}

} // namespace String::Details
