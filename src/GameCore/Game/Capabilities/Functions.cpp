#include "GameCore/Game/Capabilities/Functions.hpp"
#include "GameCore/Game/Capabilities/Manager.hpp"
#include "au/GameCore/Game/Capabilities/Functions.cpp.h"

namespace GameCore::Game::Capabilities {

// Linux XP2 RVA 0x2965910
const Manager& Get() {
    return Manager::Get();
}



} // namespace GameCore::Game::Capabilities
