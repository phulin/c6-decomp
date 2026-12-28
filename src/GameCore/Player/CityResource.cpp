#include "AutoVariable/ToString.inl"
#include "AutoVariableString.hpp"
#include "GameCore/Player/CityResource.hpp"
#include "au/GameCore/Player/CityResource.cpp.h"

namespace GameCore::Player {



} // namespace GameCore::Player

// Linux XP2 RVA 0x2b713f0
AutoVariableString & operator<<(AutoVariableString & saveTo, const GameCore::Player::CityResource & readFrom) {
    saveTo += readFrom.toString();
    return saveTo;
}
