#include "Reconstruction/inc/GameCore/Configuration/Map/Functions.hpp"
#include "Civ6/Src/GameCore/Core/Common/Context_Globals.h"
#include "Civ6/Src/GameCore/XP2/Common/Configuration_Game.h"
#include "au/GameCore/Configuration/Map/Functions.cpp.h"

namespace GameCore::Configuration::Map {

// Linux XP2 RVA 0x28eaa30
const Instance& GetInstance() {
    return Context::Globals::GetConfiguration()->GetMapConfiguration();
}

// Linux XP2 RVA 0x28eaa40
Instance& EditInstance() {
    return Context::Globals::EditConfiguration()->EditMapConfiguration();
}

} // namespace GameCore::Configuration::Map
