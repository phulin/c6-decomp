#pragma once

#include "Libraries.hpp"

#include "FixedPointT.hpp"
#include "GameCore/FixedPoint.hpp"
#include "GameCore/TechTypes.hpp"

namespace GameCore::GameTechs::Reflection {

struct TechNode1 {
    GameCore::TechTypes m_eType;
    GameCore::FixedPoint m_xCost;
    eastl::vector<GameCore::TechTypes, eastl::allocator> m_vPrereqs;
    // XP2 declaration 0x276a420
    bool operator==(const GameCore::GameTechs::Reflection::TechNode1 & rhs) const;
    bool operator!=(const GameCore::GameTechs::Reflection::TechNode1 &) const;
};

} // namespace GameCore::GameTechs::Reflection
