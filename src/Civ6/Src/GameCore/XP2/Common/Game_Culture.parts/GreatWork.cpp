#include "CivTech/Libs/AutoVariable/FAutoVariableString.h"
#include "Civ6/Src/GameCore/Core/Common/Context_Globals.h"
#include "Civ6/Src/GameCore/Shared/Base/Game_Instance.h"
#include "Civ6/Src/GameCore/XP2/Common/Game_Culture.h"
#include "au/GameCore/Game/GreatWork.cpp.h"

namespace GameCore::Game {

} // namespace GameCore::Game

// Linux XP2 RVA 0x2979870
AutoVariableString & operator<<(AutoVariableString & saveTo, const GameCore::Game::GreatWork & readFrom) {
    saveTo += readFrom.toString();
    return saveTo;
}
