#pragma once

#include "xp2/types.hpp"

#include <EASTL/vector.h>

namespace GameCore::GameCulture::Reflection {

class CivicNode1 {
public:
    // XP2 declaration 0x2746870
    ~CivicNode1();
    // XP2 declaration 0x2746910
    bool operator==(const GameCore::GameCulture::Reflection::CivicNode1 & rhs) const;
    // XP2 declaration 0x2746a00
    CivicNode1();
    // XP2 declaration 0x2746ca0
    CivicNode1(const GameCore::GameCulture::Reflection::CivicNode1 &);
    // XP2 declaration 0x2746f20
    CivicNode1(GameCore::GameCulture::Reflection::CivicNode1 &&);
    // XP2 declaration 0x2746fe0
    GameCore::GameCulture::Reflection::CivicNode1 & operator=(GameCore::GameCulture::Reflection::CivicNode1 &&);
    // XP2 declaration 0x2747060
    GameCore::GameCulture::Reflection::CivicNode1 & operator=(const GameCore::GameCulture::Reflection::CivicNode1 &);
private:
    GameCore::CivicTypes m_eType;  // 0x0
    GameCore::FixedPoint m_xCost;  // 0x4
    eastl::vector<GameCore::CivicTypes> m_vPrereqs;  // 0x8
};

} // namespace GameCore::GameCulture::Reflection
