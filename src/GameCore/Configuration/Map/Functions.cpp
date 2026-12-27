#include "GameCore/Configuration/Map/Functions.hpp"
#include "GameCore/Context/Globals.hpp"
#include "GameCore/Configuration/Game/Instance.hpp"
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
