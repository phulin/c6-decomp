#include "GameCore/Player/YieldChangePerEarnedGreatPersonClassOnResourceType.hpp"
#include "AutoVariableString.hpp"

namespace GameCore::Player {

// Linux XP2 RVA 0x2b14890
YieldChangePerEarnedGreatPersonClassOnResourceType::YieldChangePerEarnedGreatPersonClassOnResourceType()
    : m_eYield(YieldTypes(-1)),
      m_eGreatPersonClass(GreatPersonClassTypes(-1)),
      m_eResource(ResourceTypes(-1)),
      m_iAmount(0) {}

// Linux XP2 RVA 0x2b14a30
AutoVariableString YieldChangePerEarnedGreatPersonClassOnResourceType::toString() const {
    AutoVariableString text;
    text.reserve(0x100);
    text.sprintf("m_eYield=%i, m_eGreatPersonClass=%i, m_eResource=%i, m_iAmount=%i",
        m_eYield, m_eGreatPersonClass, m_eResource, m_iAmount);
    return text;
}

} // namespace GameCore::Player

// Linux XP2 RVA 0x2b13880
AutoVariableString & operator<<(AutoVariableString & saveTo, const GameCore::Player::YieldChangePerEarnedGreatPersonClassOnResourceType & readFrom) {
    saveTo += readFrom.toString();
    return saveTo;
}
