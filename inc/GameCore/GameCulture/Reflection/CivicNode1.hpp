#pragma once

#include "Libraries.hpp"

#include "FixedPointT.hpp"
#include "GameCore/CivicTypes.hpp"
#include "GameCore/FixedPoint.hpp"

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
