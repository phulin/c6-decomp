#include "GameCore/Configuration/Game/Functions.hpp"
#include "GameCore/Context/Globals.hpp"

namespace GameCore::Configuration::Game {

// Linux XP2 RVA 0x28e5630
const Instance& GetInstance() {
    return *Context::Globals::GetConfiguration();
}

// Linux XP2 RVA 0x28e5640
Instance& EditInstance() {
    return *Context::Globals::EditConfiguration();
}

} // namespace GameCore::Configuration::Game
