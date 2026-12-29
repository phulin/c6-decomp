#include "Civ6/Src/GameCore/XP2/Common/Player_Diplomacy.h"
#include "CivTech/Libs/AutoVariable/FAutoVariableString.h"
#include "au/GameCore/Player/CasusBelliData.cpp.h"

namespace GameCore::Player {

} // namespace GameCore::Player

// Linux XP2 RVA 0x2ab14e0
AutoVariableString & operator<<(AutoVariableString & saveTo, const GameCore::Player::CasusBelliData & readFrom) {
    saveTo += readFrom.toString();
    return saveTo;
}
