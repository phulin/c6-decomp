#include "CivTech/Libs/AutoVariable/FAutoVariableString.h"
#include "Civ6/Src/GameCore/XP2/Common/Game_Diplomacy.h"
#include "au/GameCore/Game/GrievanceLogItem.cpp.h"

namespace GameCore::Game {

} // namespace GameCore::Game

// Linux XP2 RVA 0x29867e0
AutoVariableString & operator<<(AutoVariableString & saveTo, const GameCore::Game::GrievanceLogItem & readFrom) {
    saveTo += readFrom.toString();
    return saveTo;
}
