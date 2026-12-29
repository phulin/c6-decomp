#pragma once

#include "Reconstruction/inc/Libraries.hpp"

#include "CivTech/Libs/Math/Common/Math_FixedPointT.h"
#include "Civ6/Src/GameCore/Interfaces/GameCoreTypes.h"
#include "Civ6/Src/GameCore/Interfaces/GameCore_FixedPoint.h"

namespace GameCore::GameCulture::Reflection {

struct CivicNode1 {
    GameCore::CivicTypes m_eType;
    GameCore::FixedPoint m_xCost;
    eastl::vector<GameCore::CivicTypes, eastl::allocator> m_vPrereqs;
    // XP2 declaration 0x2746910
    bool operator==(const GameCore::GameCulture::Reflection::CivicNode1 & rhs) const;
    bool operator!=(const GameCore::GameCulture::Reflection::CivicNode1 &) const;
};

} // namespace GameCore::GameCulture::Reflection
