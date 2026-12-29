#pragma once
#include "Reconstruction/inc/GameCore/Game/Capabilities/Functions.hpp"
#include "Civ6/Src/GameCore/Core/Common/Game_Capabilities.h"
namespace GameCore::Game::Capabilities {
inline bool HasInstance() {
    return Manager::HasInstance();
}
}
