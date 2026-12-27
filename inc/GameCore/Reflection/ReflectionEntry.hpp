#pragma once

#include "Libraries.hpp"

namespace GameCore::Reflection { class ReflectionWriterType; }
namespace Reflection { struct TypeInfo; }

#include "GameCore/Reflection/ReflectionFieldEntry.hpp"
#include "uint.hpp"

namespace GameCore::Reflection {

struct ReflectionEntry {
    using FieldDataBindings = eastl::vector<GameCore::Reflection::ReflectionFieldEntry, eastl::allocator>;
    uint m_id;
    const ::Reflection::TypeInfo * m_pkReflectionType;
    void * m_pkBuffer;
    GameCore::Reflection::ReflectionWriterType * m_pkWriterType;
    GameCore::Reflection::ReflectionEntry::FieldDataBindings m_aFieldBindings;
    ReflectionEntry();
    ReflectionEntry(uint);
};

} // namespace GameCore::Reflection
