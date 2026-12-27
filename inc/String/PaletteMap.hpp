#pragma once

#include "Libraries.hpp"

#include "String/PaletteT.hpp"
#include "uint.hpp"

namespace String {

template<class TValue, class TAlloc>
class PaletteMap : protected ::String::PaletteT<TAlloc, TValue> {
    class Iterator;
    using PaletteType = ::String::PaletteT<TAlloc, TValue>;
public:
    TValue & operator[](const char *);
    TValue & GetValue(const char *);
    TValue & GetValue(const char *, uint);
    TValue * FindValue(const char *);
    TValue * FindValue(const char *, uint);
    const char * GetPaletteedString(const char *);
    const char * GetPaletteedString(const char *, uint);
    PaletteType & GetStringPalette();
    const PaletteType & GetStringPalette() const;
    Iterator Begin();
    Iterator End();
};

} // namespace String
