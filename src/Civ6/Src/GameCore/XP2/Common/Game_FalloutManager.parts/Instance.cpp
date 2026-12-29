#include "CivTech/Libs/AutoVariable/FAutoVariableString.h"
#include "Civ6/Src/GameCore/XP2/Common/Game_FalloutManager.h"
#include "au/GameCore/Game/Fallout/Instance.cpp.h"

namespace GameCore::Game::Fallout {

} // namespace GameCore::Game::Fallout

// Linux XP2 RVA 0x29aa570
AutoVariableString & operator<<(AutoVariableString & saveTo, const GameCore::Game::Fallout::Instance & readFrom) {
    saveTo += readFrom.toString();
    return saveTo;
}
