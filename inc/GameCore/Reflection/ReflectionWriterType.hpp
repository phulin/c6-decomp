#pragma once

#include "Libraries.hpp"

#include "GameCore/Reflection/ReflectionFieldWriter.hpp"
#include "GameCore/Reflection/ReflectionSourceLookup.hpp"
#include "Platform/StaticHeapAllocator.hpp"
#include "String/PaletteAllocator.hpp"
#include "String/PaletteMap.hpp"
#include "fastdelegate/FastDelegate3.hpp"
#include "fastdelegate/FastDelegate4.hpp"

namespace GameCore::Reflection {

class ReflectionWriterType {
    struct FieldWriterEntry;
    using FieldWriterMap = ::String::PaletteMap<GameCore::Reflection::ReflectionWriterType::FieldWriterEntry, ::String::PaletteAllocator<128, ::Platform::StaticHeapAllocator<5, 0> > >;
    struct FieldWriterEntry {
        GameCore::Reflection::ReflectionFieldWriter m_kWriter;
    };
    GameCore::Reflection::ReflectionWriterType::FieldWriterMap m_kWriters;
    GameCore::Reflection::ReflectionSourceLookup m_kSourceLookup;
public:
    GameCore::Reflection::ReflectionFieldWriter GetFieldWriter(const char *);
    void AddFieldWriter(const char *, GameCore::Reflection::ReflectionFieldWriter);
    void SetSourceLookup(GameCore::Reflection::ReflectionSourceLookup);
    GameCore::Reflection::ReflectionSourceLookup GetSourceLookup();
};

} // namespace GameCore::Reflection
