#pragma once

#include "Libraries.hpp"

class AutoVariableString;

#include "GameCore/HeroClassTypes.hpp"

namespace GameCore::Player {

class HeroDiscoveryWeightData {
public:
    GameCore::HeroClassTypes m_eHeroClass;
    int m_iWeight;
    // XP2 declaration 0x269df00
    AutoVariableString toString() const;
};

} // namespace GameCore::Player
