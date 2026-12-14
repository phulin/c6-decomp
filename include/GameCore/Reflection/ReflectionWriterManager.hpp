#pragma once

#include "String/Palette.hpp"
#include "XP2/Types.hpp"

namespace GameCore::Reflection {

class ReflectionWriterManager {
public:
    // XP2 declaration 0x290d850
    ReflectionWriterManager();
    // XP2 declaration 0x290d860
    ~ReflectionWriterManager();
private:
    using WriterMap = ::String::PaletteMap<ReflectionWriterType,
        ::String::PaletteAllocator<128, Platform::StaticHeapAllocator<5, 0>>>;
    static_assert(sizeof(WriterMap) == 0xcc0);
    WriterMap m_kWriters;  // 0x0
};

} // namespace GameCore::Reflection
