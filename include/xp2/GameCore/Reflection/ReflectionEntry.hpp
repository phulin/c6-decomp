#pragma once

#include "xp2/types.hpp"

namespace xp2::GameCore::Reflection {

class ReflectionEntry {
public:
    // XP2 declaration 0x290dd80
    ~ReflectionEntry();
private:
    unsigned int m_id;  // 0x0
    const xp2::Type<"Reflection::TypeInfo"> * m_pkReflectionType;  // 0x8
    void * m_pkBuffer;  // 0x10
    GameCore::Reflection::ReflectionWriterType * m_pkWriterType;  // 0x18
    xp2::Type<"GameCore::Reflection::ReflectionEntry::FieldDataBindings"> m_aFieldBindings;  // 0x20
};

} // namespace xp2::GameCore::Reflection
