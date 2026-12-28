#include "GameCore/WorldBuilder/Unit/CommandRemove.hpp"
#include "au/GameCore/WorldBuilder/Unit/CommandRemove.cpp.h"

namespace GameCore::WorldBuilder::Unit {

// Linux XP2 RVA 0x2d73ef0
const char * CommandRemove::GetName() const {
    return "Remove Unit";
}



} // namespace GameCore::WorldBuilder::Unit

namespace GameCore::WorldBuilder::Unit {

} // namespace GameCore::WorldBuilder::Unit

namespace GameCore::WorldBuilder::Unit {

} // namespace GameCore::WorldBuilder::Unit

namespace GameCore::WorldBuilder::Unit {

// Linux XP2 RVA 0x2d73f00
bool CommandRemove::CanRedo() const {
    return IsValidPlayer();
}

// Linux XP2 RVA 0x2d73f40
bool CommandRemove::CanUndo() const {
    return IsValidPlayer();
}

} // namespace GameCore::WorldBuilder::Unit
