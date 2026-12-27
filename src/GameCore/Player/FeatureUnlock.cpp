#include "GameCore/Player/FeatureUnlock.hpp"
#include "AutoVariableString.hpp"
#include "au/GameCore/Player/FeatureUnlock.cpp.h"

namespace GameCore::Player {



// Linux XP2 RVA 0x2a81be0
AutoVariableString FeatureUnlock::toString() const {
    AutoVariableString text;
    text.reserve(0x100);
    text.sprintf("m_eFeature=%i, m_eCivic=%i", m_eFeature, m_eCivic);
    return text;
}

} // namespace GameCore::Player

// Linux XP2 RVA 0x2a7d020
AutoVariableString & operator<<(AutoVariableString & saveTo, const GameCore::Player::FeatureUnlock & readFrom) {
    saveTo += readFrom.toString();
    return saveTo;
}
