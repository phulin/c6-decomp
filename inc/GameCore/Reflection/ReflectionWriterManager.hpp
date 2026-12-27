#pragma once

#include "Libraries.hpp"

namespace GameCore::Reflection { class ReflectionWriterType; }

#include "Platform/StaticHeapAllocator.hpp"
#include "String/PaletteAllocator.hpp"
#include "String/PaletteMap.hpp"

namespace GameCore::Reflection {

class ReflectionWriterManager {
    using WriterMap = ::String::PaletteMap<GameCore::Reflection::ReflectionWriterType, ::String::PaletteAllocator<128, ::Platform::StaticHeapAllocator<5, 0> > >;
public:
    GameCore::Reflection::ReflectionWriterManager::WriterMap m_kWriters;
    GameCore::Reflection::ReflectionWriterType * GetWriter(const char *);
    GameCore::Reflection::ReflectionWriterType & AddWriter(const char *);
};

} // namespace GameCore::Reflection
