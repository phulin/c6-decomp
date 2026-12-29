#pragma once

#include "Reconstruction/inc/Localization/String.hpp"
#include <utility>

namespace Localization {

// Imported from the host at XP2 PLT 0x1efe2d0.
__declspec(dllimport) String Lookup(const char* key);

} // namespace Localization

// XP2 passes values by copy (0x241c9a0) and preserves literal sizes
// for the length-aware PushArgument overload (0x2da5ca0).
template<class T>
Localization::String& operator<<(Localization::String& text, T value) {
    text.PushArgument(std::move(value));
    return text;
}

template<unsigned int N>
Localization::String& operator<<(Localization::String& text, const char (&value)[N]) {
    text.PushArgument(value, N - 1);
    return text;
}
