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
    PaletteMap::PaletteType & GetStringPalette();
    const PaletteMap::PaletteType & GetStringPalette() const;
    PaletteMap::Iterator Begin();
    PaletteMap::Iterator End();
};

} // namespace String
