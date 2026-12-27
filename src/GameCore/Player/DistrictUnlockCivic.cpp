#include "GameCore/Player/DistrictUnlockCivic.hpp"
#include "AutoVariableString.hpp"

namespace GameCore::Player {

// Linux XP2 RVA 0x2ae45d0
DistrictUnlockCivic::DistrictUnlockCivic()
    : m_eDistrict(static_cast<decltype(m_eDistrict)>(-1)), m_eCivic(static_cast<decltype(m_eCivic)>(-1)) {}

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
