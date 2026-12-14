#pragma once

#include "xp2/types.hpp"

namespace xp2::GameCore::Map::Reflection {

class Resources1 {
public:
    // XP2 declaration 0x27c40b0
    Resources1();
    // XP2 declaration 0x27c4150
    ~Resources1();
private:
    xp2::Type<"GameCore::Containers::IntVector"> m_aiResourceCount;  // 0x0
    xp2::Type<"GameCore::Containers::IntVector"> m_aiLandResourceCount;  // 0x20
};

} // namespace xp2::GameCore::Map::Reflection
