#include "Reconstruction/src/AutoVariable/ToString.inl"
#include "CivTech/Libs/AutoVariable/FAutoVariableString.h"
#include "Civ6/Src/GameCore/XP2/Common/Player_Resources.h"
#include "au/GameCore/Player/CityResource.cpp.h"

namespace GameCore::Player {

} // namespace GameCore::Player

// Linux XP2 RVA 0x2b713f0
AutoVariableString & operator<<(AutoVariableString & saveTo, const GameCore::Player::CityResource & readFrom) {
    saveTo += readFrom.toString();
    return saveTo;
}
