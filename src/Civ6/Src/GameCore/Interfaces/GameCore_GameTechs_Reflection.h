#pragma once

#include "Reconstruction/inc/Libraries.hpp"

#include "CivTech/Libs/Math/Common/Math_FixedPointT.h"
#include "Civ6/Src/GameCore/Interfaces/GameCore_FixedPoint.h"
#include "Civ6/Src/GameCore/Interfaces/GameCoreTypes.h"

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

#ifdef _MSC_VER
inline bool GameCore::GameTechs::Reflection::TechNode1::operator==(const TechNode1& rhs) const {
    return m_eType == rhs.m_eType && m_xCost == rhs.m_xCost && m_vPrereqs == rhs.m_vPrereqs;
}
#endif
