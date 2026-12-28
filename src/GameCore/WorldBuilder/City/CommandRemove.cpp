#include "GameCore/City/Manager.hpp"
#include "GameCore/City/Functions.hpp"
#include "GameCore/WorldBuilder/City/CommandRemove.hpp"

namespace GameCore::WorldBuilder::City {

// Linux XP2 RVA 0x2d58a10
const char * CommandRemove::GetName() const {
    return "Remove City";
}

// Linux XP2 RVA 0x2d5a870
uint CommandRemove::GetType() const {
    return 0xde59ec7f;
}

} // namespace GameCore::WorldBuilder::City

namespace GameCore::WorldBuilder::City {

} // namespace GameCore::WorldBuilder::City

namespace GameCore::WorldBuilder::City {

// Linux XP2 RVA 0x2d58a20
bool CommandRemove::CanRedo() const {
    return IsValidPlayer();
}

// Linux XP2 RVA 0x2d58a50
bool CommandRemove::CanUndo() const {
    return IsValidPlayer();
}

// Linux XP2 RVA 0x2d58a30
bool CommandRemove::Redo() {
    auto* city = GetCity();
    if (city) {
        GameCore::City::Manager::Destroy(city, true);
        return true;
    }
    return false;
}

} // namespace GameCore::WorldBuilder::City
