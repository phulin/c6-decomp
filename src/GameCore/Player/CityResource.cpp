#include "AutoVariable/ToString.inl"
#include "AutoVariableString.hpp"
#include "GameCore/Player/CityResource.hpp"
#include "au/GameCore/Player/CityResource.cpp.h"

namespace GameCore::Player {

// Linux XP2 RVA 0x2b6bd00
AutoVariableString CityResource::toString() const {
    AutoVariableString text;
    text += "m_cityID: ";
    text << m_cityID;
    text += "m_eResource: ";
    text << m_eResource;
    return text;
}

} // namespace GameCore::Player

// Linux XP2 RVA 0x2b713f0
AutoVariableString & operator<<(AutoVariableString & saveTo, const GameCore::Player::CityResource & readFrom) {
    saveTo += readFrom.toString();
    return saveTo;
}
