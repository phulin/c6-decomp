#include "Reconstruction/inc/GameCore/Game/Functions.hpp"
#include "Civ6/Src/GameCore/Core/Common/Context_Globals.h"
#include "Civ6/Src/GameCore/Shared/Base/Game_Instance.h"
#include "au/GameCore/Game/Functions.cpp.h"

namespace GameCore::Game {

// Linux XP2 RVA 0x2660660
bool IsInstanced() {
    return Context::Globals::GetGame() != nullptr;
}

// Linux XP2 RVA 0x2660650
GameCore::Game::Instance & GetInstance() {
    return *Context::Globals::GetGame();
}

} // namespace GameCore::Game
