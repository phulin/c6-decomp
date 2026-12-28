#include "GameCore/WorldBuilder/City/CommandRemoveBuilding.hpp"

namespace GameCore::WorldBuilder::City {

// Linux XP2 RVA 0x2d59020
const char * CommandRemoveBuilding::GetName() const {
    return "City Remove Building";
}

// Linux XP2 RVA 0x2d5a900
uint CommandRemoveBuilding::GetType() const {
    return 0x3f6a3bb9;
}

// Linux XP2 RVA 0x2d59040
bool CommandRemoveBuilding::Redo() {
    return Apply(static_cast<GameCore::WorldBuilder::Command::ApplyTypes>(1));
}

// Linux XP2 RVA 0x2d59140
bool CommandRemoveBuilding::Undo() {
    return Apply(static_cast<GameCore::WorldBuilder::Command::ApplyTypes>(0));
}

} // namespace GameCore::WorldBuilder::City

namespace GameCore::WorldBuilder::City {

} // namespace GameCore::WorldBuilder::City

namespace GameCore::WorldBuilder::City {

// Linux XP2 RVA 0x2d59130
bool CommandRemoveBuilding::CanUndo() const {
    return IsValidPlayer();
}

} // namespace GameCore::WorldBuilder::City
