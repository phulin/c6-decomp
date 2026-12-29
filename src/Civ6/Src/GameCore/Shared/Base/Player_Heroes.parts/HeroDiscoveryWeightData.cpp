#include "CivTech/Libs/AutoVariable/FAutoVariableString.h"
#include "Civ6/Src/GameCore/Shared/Base/Player_Heroes.h"
#include "au/GameCore/Player/HeroDiscoveryWeightData.cpp.h"

namespace GameCore::Player {

} // namespace GameCore::Player

// Linux XP2 RVA 0x269dfc0
AutoVariableString & operator<<(AutoVariableString & saveTo, const GameCore::Player::HeroDiscoveryWeightData & readFrom) {
    saveTo += readFrom.toString();
    return saveTo;
}
