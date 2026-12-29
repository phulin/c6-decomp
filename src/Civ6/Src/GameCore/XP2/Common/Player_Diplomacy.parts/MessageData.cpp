#include "Civ6/Src/GameCore/XP2/Common/Player_Diplomacy.h"
#include "CivTech/Libs/AutoVariable/FAutoVariableString.h"
#include "au/GameCore/Player/MessageData.cpp.h"

namespace GameCore::Player {

} // namespace GameCore::Player

// Linux XP2 RVA 0x2ab13f0
AutoVariableString & operator<<(AutoVariableString & saveTo, const GameCore::Player::MessageData & readFrom) {
    saveTo += readFrom.toString();
    return saveTo;
}
