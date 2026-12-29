#include "Civ6/Src/GameCore/XP2/Common/Player_Districts.h"
#include "CivTech/Libs/AutoVariable/FAutoVariableString.h"
#include "Reconstruction/inc/GameCore/Utilities/Functions.hpp"
#include "au/GameCore/Player/DistrictCreateUnit.cpp.h"

namespace GameCore::Player {

} // namespace GameCore::Player

// Linux XP2 RVA 0x2ae2e70
AutoVariableString & operator<<(AutoVariableString & saveTo, const GameCore::Player::DistrictCreateUnit & readFrom) {
    saveTo += readFrom.toString();
    return saveTo;
}
