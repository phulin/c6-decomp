#pragma once

#include "XP2/Types.hpp"
#include "fastdelegate/FastDelegate4.hpp"

#include <EASTL/vector.h>

namespace Reflection {
class TypeInfo;
class Field;
}

namespace GameCore::Reflection {

class ReflectionEntry;
struct ReflectionFieldEntry;
using ReflectionFieldWriter = fastdelegate::FastDelegate4<
    ReflectionEntry*, ReflectionFieldEntry*, void*, void*, void>;

struct ReflectionFieldEntry {
    const ::Reflection::Field* m_pkField;
    ReflectionFieldWriter m_kWriter;
};
static_assert(sizeof(ReflectionFieldEntry) == 0x20);

class ReflectionEntry {
public:
    // XP2 declaration 0x290dd80
    ~ReflectionEntry();
private:
    using FieldDataBindings = eastl::vector<ReflectionFieldEntry>;
    unsigned int m_id;  // 0x0
    const ::Reflection::TypeInfo* m_pkReflectionType;  // 0x8
    void * m_pkBuffer;  // 0x10
    GameCore::Reflection::ReflectionWriterType * m_pkWriterType;  // 0x18
    FieldDataBindings m_aFieldBindings;  // 0x20
};

} // namespace GameCore::Reflection
