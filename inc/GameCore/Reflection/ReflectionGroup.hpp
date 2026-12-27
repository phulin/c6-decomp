#pragma once

#include "Libraries.hpp"

#include "GameCore/Reflection/GroupTypes.hpp"
#include "GameCore/Reflection/ReflectionEntry.hpp"
#include "GameCore/Reflection/ReflectionEntryList.hpp"

namespace GameCore::Reflection {

struct ReflectionGroup {
    GameCore::Reflection::GroupTypes m_id;
    GameCore::Reflection::ReflectionEntryList m_kReflectionEntries;
    ReflectionGroup();
    ReflectionGroup(GameCore::Reflection::GroupTypes);
};

} // namespace GameCore::Reflection
