#pragma once

#include "xp2/types.hpp"

namespace GameCore::Reflection {

class ReflectionGroup {
public:
    // XP2 declaration 0x290dcf0
    ~ReflectionGroup();
private:
    GameCore::Reflection::GroupTypes m_id;  // 0x0
    GameCore::Reflection::ReflectionEntryList m_kReflectionEntries;  // 0x8
};

} // namespace GameCore::Reflection
