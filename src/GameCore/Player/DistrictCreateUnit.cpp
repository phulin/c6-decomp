#include "GameCore/Player/DistrictCreateUnit.hpp"
#include "AutoVariableString.hpp"
#include "GameCore/Utilities/Functions.hpp"
#include "au/GameCore/Player/DistrictCreateUnit.cpp.h"

namespace GameCore::Player {

// Linux XP2 RVA 0x2ae4410
DistrictCreateUnit::DistrictCreateUnit()
    : m_eDistrict(static_cast<decltype(m_eDistrict)>(-1)), m_eUnitTypeHash(Utilities::MakeHash("NO_UNIT")) {}

// Linux XP2 RVA 0x2ae48b0
AutoVariableString DistrictCreateUnit::toString() const {
    AutoVariableString text;
    text.reserve(0x100);
    text.sprintf("m_eDistrict=%i, m_eYm_eUnitTypeHashield=%i", m_eDistrict, m_eUnitTypeHash);
    return text;
}

} // namespace GameCore::Player

// Linux XP2 RVA 0x2ae2e70
AutoVariableString & operator<<(AutoVariableString & saveTo, const GameCore::Player::DistrictCreateUnit & readFrom) {
    saveTo += readFrom.toString();
    return saveTo;
}
