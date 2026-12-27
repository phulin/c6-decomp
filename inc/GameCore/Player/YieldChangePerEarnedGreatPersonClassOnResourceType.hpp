#pragma once

#include "Libraries.hpp"

class AutoVariableString;

#include "GameCore/GreatPersonClassTypes.hpp"
#include "GameCore/ResourceTypes.hpp"
#include "GameCore/YieldTypes.hpp"

namespace GameCore::Player {

struct YieldChangePerEarnedGreatPersonClassOnResourceType {
    GameCore::YieldTypes m_eYield;
    GameCore::GreatPersonClassTypes m_eGreatPersonClass;
    GameCore::ResourceTypes m_eResource;
    int m_iAmount;
    // XP2 declaration 0x2b14a30
    AutoVariableString toString() const;
    // XP2 declaration 0x2b14890
    YieldChangePerEarnedGreatPersonClassOnResourceType();
};

} // namespace GameCore::Player
