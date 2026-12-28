#include "auto/GameCore/Requirements/Results.inl"
#include "GameCore/WorldBuilder/Command/ApplyTypes.hpp"
#include "GameCore/Functions.hpp"
#include "GameCore/Requirements/Results.hpp"
#include "GameCore/WorldBuilder/City/CommandCreateBuilding.hpp"
#include "au/GameCore/WorldBuilder/City/CommandCreateBuilding.cpp.h"

namespace GameCore::WorldBuilder::City {

// Linux XP2 RVA 0x2d58d90
const char * CommandCreateBuilding::GetName() const {
    return "City Create Building";
}



} // namespace GameCore::WorldBuilder::City

namespace GameCore::WorldBuilder::City {

} // namespace GameCore::WorldBuilder::City

namespace GameCore::WorldBuilder::City {

// Linux XP2 RVA 0x2d58eb0
bool CommandCreateBuilding::CanUndo() const {
    return IsValidPlayer();
}

// Linux XP2 RVA 0x2d58db0
bool CommandCreateBuilding::Redo() {
    return Apply(static_cast<GameCore::WorldBuilder::Command::ApplyTypes>(1), GameCore::Requirements::Results());
}

// Linux XP2 RVA 0x2d58ec0
bool CommandCreateBuilding::Undo() {
    return Apply(static_cast<GameCore::WorldBuilder::Command::ApplyTypes>(0), GameCore::Requirements::Results());
}

} // namespace GameCore::WorldBuilder::City
