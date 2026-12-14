#pragma once

#include "xp2/types.hpp"

namespace xp2::GameCore::Map {

class StartPosInfo {
public:
    // XP2 declaration 0x2d134e0
    static GameCore::Map::StartPosInfo None();
    // XP2 declaration 0x2d14250
    StartPosInfo();
private:
    GameCore::Map::StartPosType m_eType;  // 0x0
    // GameCore::Map::StartPosInfo::union  /* anonymous */;
};

} // namespace xp2::GameCore::Map
