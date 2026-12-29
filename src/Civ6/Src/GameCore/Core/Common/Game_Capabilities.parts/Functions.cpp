#include "Reconstruction/inc/GameCore/Game/Capabilities/Functions.hpp"
#include "Civ6/Src/GameCore/Core/Common/Game_Capabilities.h"
#include "au/GameCore/Game/Capabilities/Functions.cpp.h"

namespace GameCore::Game::Capabilities {

// Linux XP2 RVA 0x2965910
const Manager& Get() {
    return Manager::Get();
}

} // namespace GameCore::Game::Capabilities
