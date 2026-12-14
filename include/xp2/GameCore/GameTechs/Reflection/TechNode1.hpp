#pragma once

#include "xp2/types.hpp"

namespace xp2::GameCore::GameTechs::Reflection {

class TechNode1 {
public:
    // XP2 declaration 0x276a3a0
    ~TechNode1();
    // XP2 declaration 0x276a420
    bool operator==(const GameCore::GameTechs::Reflection::TechNode1 & rhs) const;
    // XP2 declaration 0x276a510
    TechNode1();
    // XP2 declaration 0x276a7b0
    TechNode1(const GameCore::GameTechs::Reflection::TechNode1 &);
    // XP2 declaration 0x276aa30
    TechNode1(GameCore::GameTechs::Reflection::TechNode1 &&);
    // XP2 declaration 0x276aaf0
    GameCore::GameTechs::Reflection::TechNode1 & operator=(GameCore::GameTechs::Reflection::TechNode1 &&);
    // XP2 declaration 0x276ab70
    GameCore::GameTechs::Reflection::TechNode1 & operator=(const GameCore::GameTechs::Reflection::TechNode1 &);
private:
    GameCore::TechTypes m_eType;  // 0x0
    GameCore::FixedPoint m_xCost;  // 0x4
    xp2::Type<"eastl::vector<GameCore::TechTypes, eastl::allocator>"> m_vPrereqs;  // 0x8
};

} // namespace xp2::GameCore::GameTechs::Reflection
