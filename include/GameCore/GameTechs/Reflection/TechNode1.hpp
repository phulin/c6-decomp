#pragma once

#include "XP2/Types.hpp"

#include <EASTL/vector.h>

namespace GameCore::GameTechs::Reflection {

class TechNode1 {
public:
    // Linux XP2 RVA 0x276a3a0
    ~TechNode1() = default;
    // XP2 declaration 0x276a420
    bool operator==(const GameCore::GameTechs::Reflection::TechNode1 & rhs) const;
    // Linux XP2 RVA 0x276a510
    TechNode1() = default;
    // Linux XP2 RVA 0x276a7b0
    TechNode1(const GameCore::GameTechs::Reflection::TechNode1 &) = default;
    // Linux XP2 RVA 0x276aa30
    TechNode1(GameCore::GameTechs::Reflection::TechNode1 &&) noexcept = default;
    // Linux XP2 RVA 0x276aaf0
    GameCore::GameTechs::Reflection::TechNode1 & operator=(GameCore::GameTechs::Reflection::TechNode1 &&) noexcept = default;
    // Linux XP2 RVA 0x276ab70
    GameCore::GameTechs::Reflection::TechNode1 & operator=(const GameCore::GameTechs::Reflection::TechNode1 &) = default;

    GameCore::TechTypes m_eType;  // 0x0
    GameCore::FixedPoint m_xCost;  // 0x4
    eastl::vector<GameCore::TechTypes> m_vPrereqs{};  // 0x8
};

// XP2 DWARF size is 0x28 (32-byte native eastl::vector vs 24-byte host EASTL 3.27.01).
static_assert(sizeof(TechNode1) == 0x8 + sizeof(eastl::vector<GameCore::TechTypes>));

} // namespace GameCore::GameTechs::Reflection
