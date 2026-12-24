#include "Localization/Functions.hpp"

#include <utility>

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

// Linux XP2 RVA 0x241c9a0
template Localization::String& operator<<(Localization::String&, const char*);
// Linux XP2 RVA 0x241ecf0
template Localization::String& operator<<(Localization::String&, Localization::String);
// Linux XP2 RVA 0x241ed50
template Localization::String& operator<<(Localization::String&, float);
// Linux XP2 RVA 0x2421a70
template Localization::String& operator<<(Localization::String&, int);
// Linux XP2 RVA 0x24239f0
template Localization::String& operator<<(Localization::String&, bool);
// Linux XP2 RVA 0x277e9e0
template Localization::String& operator<<(Localization::String&, char*);

// Linux XP2 RVA 0x2bea170
template Localization::String& operator<<(Localization::String&, const char (&)[1]);
// Linux XP2 RVA 0x29651b0
template Localization::String& operator<<(Localization::String&, const char (&)[3]);
// Linux XP2 RVA 0x2965140
template Localization::String& operator<<(Localization::String&, const char (&)[5]);
// Linux XP2 RVA 0x2da5ca0
template Localization::String& operator<<(Localization::String&, const char (&)[15]);
// Linux XP2 RVA 0x2d7d0f0
template Localization::String& operator<<(Localization::String&, const char (&)[20]);
// Linux XP2 RVA 0x2d7d110
template Localization::String& operator<<(Localization::String&, const char (&)[21]);
// Linux XP2 RVA 0x2da5cc0
template Localization::String& operator<<(Localization::String&, const char (&)[23]);
// Linux XP2 RVA 0x2423840
template Localization::String& operator<<(Localization::String&, const char (&)[27]);
// Linux XP2 RVA 0x2d7d0d0
template Localization::String& operator<<(Localization::String&, const char (&)[29]);
// Linux XP2 RVA 0x2423820
template Localization::String& operator<<(Localization::String&, const char (&)[37]);
