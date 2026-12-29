#pragma once

namespace String {

// Linux XP2 RVA 0x2a00970
static bool IsNullOrEmpty(const char * text) {
    return !text || !*text;
}

} // namespace String
