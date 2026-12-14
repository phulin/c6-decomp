#pragma once

#include "String/Palette.hpp"
#include "XP2/Types.hpp"

namespace GameCore::Reflection {

class ReflectionWriterManager {
public:
    ReflectionWriterManager();
    ~ReflectionWriterManager();
private:
    friend struct ::String::PaletteLifetimeTest;
    using WriterMap = ::String::PaletteMap<ReflectionWriterType,
        ::String::PaletteAllocator<128, Platform::StaticHeapAllocator<5, 0>>>;
    static_assert(sizeof(WriterMap) == 0xcc0);
    WriterMap m_kWriters;  // 0x0
};

} // namespace GameCore::Reflection
