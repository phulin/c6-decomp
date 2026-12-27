#pragma once

#include "Libraries.hpp"

namespace Reflection { class Field; }

#include "GameCore/Reflection/ReflectionFieldWriter.hpp"
#include "fastdelegate/FastDelegate4.hpp"

namespace GameCore::Reflection {

struct ReflectionFieldEntry {
    const ::Reflection::Field * m_pkField;
    GameCore::Reflection::ReflectionFieldWriter m_kWriter;
    ReflectionFieldEntry(const ::Reflection::Field *, GameCore::Reflection::ReflectionFieldWriter);
};

} // namespace GameCore::Reflection
