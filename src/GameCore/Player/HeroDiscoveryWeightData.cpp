#include "AutoVariableString.hpp"
#include "GameCore/Player/HeroDiscoveryWeightData.hpp"
#include "au/GameCore/Player/HeroDiscoveryWeightData.cpp.h"

namespace GameCore::Player {

// Linux XP2 RVA 0x269df00
AutoVariableString HeroDiscoveryWeightData::toString() const {
    AutoVariableString text;
    text.reserve(0x200);
    text.sprintf("m_eHeroClass = %i, m_uiWeight = %i", m_eHeroClass, m_iWeight);
    return text;
}

} // namespace GameCore::Player

// Linux XP2 RVA 0x269dfc0
AutoVariableString & operator<<(AutoVariableString & saveTo, const GameCore::Player::HeroDiscoveryWeightData & readFrom) {
    saveTo += readFrom.toString();
    return saveTo;
}
