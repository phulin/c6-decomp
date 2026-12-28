#include "GameCore/WorldBuilder/City/CommandSetPlotOwner.hpp"
#include "au/GameCore/WorldBuilder/City/CommandSetPlotOwner.cpp.h"

namespace GameCore::WorldBuilder::City {

// Linux XP2 RVA 0x2d58b90
const char * CommandSetPlotOwner::GetName() const {
    return "City Plot Owner";
}



// Linux XP2 RVA 0x2d58bb0
bool CommandSetPlotOwner::Redo() {
    return Apply(static_cast<GameCore::WorldBuilder::Command::ApplyTypes>(1));
}

// Linux XP2 RVA 0x2d58ce0
bool CommandSetPlotOwner::Undo() {
    return Apply(static_cast<GameCore::WorldBuilder::Command::ApplyTypes>(0));
}

} // namespace GameCore::WorldBuilder::City

namespace GameCore::WorldBuilder::City {

} // namespace GameCore::WorldBuilder::City

namespace GameCore::WorldBuilder::City {

} // namespace GameCore::WorldBuilder::City

namespace GameCore::WorldBuilder::City {

// Linux XP2 RVA 0x2d58cd0
bool CommandSetPlotOwner::CanUndo() const {
    return IsValidPlayer();
}

} // namespace GameCore::WorldBuilder::City
