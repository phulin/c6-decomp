#include "GameCore/Player/DistrictUnlockTech.hpp"
#include "AutoVariableString.hpp"
#include "au/GameCore/Player/DistrictUnlockTech.cpp.h"

namespace GameCore::Player {



// Linux XP2 RVA 0x2ae4970
AutoVariableString DistrictUnlockTech::toString() const {
    AutoVariableString text;
    text.reserve(0x100);
    text.sprintf("m_eDistrict=%i, m_eTechnology=%i", m_eDistrict, m_eTechnology);
    return text;
}

} // namespace GameCore::Player

// Linux XP2 RVA 0x2ae2f10
AutoVariableString & operator<<(AutoVariableString & saveTo, const GameCore::Player::DistrictUnlockTech & readFrom) {
    saveTo += readFrom.toString();
    return saveTo;
}
