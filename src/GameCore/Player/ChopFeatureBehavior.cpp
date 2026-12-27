#include "AutoVariableString.hpp"
#include "GameCore/Player/ChopFeatureBehavior.hpp"
#include "au/GameCore/Player/ChopFeatureBehavior.cpp.h"

namespace GameCore::Player {

// Linux XP2 RVA 0x2b35a90
AutoVariableString ChopFeatureBehavior::toString() const {
    AutoVariableString text;
    text.reserve(0x100);
    text.sprintf("m_eFeatureType=%i , m_bBan=%i, m_eYield=%i , m_iAmount=%i",
        m_eFeatureType, m_bBan, m_eYield, m_iAmount);
    return text;
}

} // namespace GameCore::Player

// Linux XP2 RVA 0x2b32e80
AutoVariableString & operator<<(AutoVariableString & saveTo, const GameCore::Player::ChopFeatureBehavior & readFrom) {
    saveTo += readFrom.toString();
    return saveTo;
}
