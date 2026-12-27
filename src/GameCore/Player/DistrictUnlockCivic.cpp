#include "GameCore/Player/DistrictUnlockCivic.hpp"
#include "AutoVariableString.hpp"
#include "au/GameCore/Player/DistrictUnlockCivic.cpp.h"

namespace GameCore::Player {



// Linux XP2 RVA 0x2ae49d0
AutoVariableString DistrictUnlockCivic::toString() const {
    AutoVariableString text;
    text.reserve(0x100);
    text.sprintf("m_eDistrict=%i, m_eCivic=%i", m_eDistrict, m_eCivic);
    return text;
}

} // namespace GameCore::Player

// Linux XP2 RVA 0x2ae2f60
AutoVariableString & operator<<(AutoVariableString & saveTo, const GameCore::Player::DistrictUnlockCivic & readFrom) {
    saveTo += readFrom.toString();
    return saveTo;
}
