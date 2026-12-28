#include "auto/GameCore/Requirements/Results.inl"
#include "GameCore/WorldBuilder/Command/ApplyTypes.hpp"
#include "GameCore/Functions.hpp"
#include "GameCore/Requirements/Results.hpp"
#include "GameCore/WorldBuilder/City/CommandCreateDistrict.hpp"

namespace GameCore::WorldBuilder::City {

// Linux XP2 RVA 0x2d591f0
const char * CommandCreateDistrict::GetName() const {
    return "City Create District";
}

// Linux XP2 RVA 0x2d5a930
uint CommandCreateDistrict::GetType() const {
    return 0x8d82feb7;
}

} // namespace GameCore::WorldBuilder::City

namespace GameCore::WorldBuilder::City {

} // namespace GameCore::WorldBuilder::City

namespace GameCore::WorldBuilder::City {

// Linux XP2 RVA 0x2d59310
bool CommandCreateDistrict::CanUndo() const {
    return IsValidPlayer();
}

// Linux XP2 RVA 0x2d59210
bool CommandCreateDistrict::Redo() {
    return Apply(static_cast<GameCore::WorldBuilder::Command::ApplyTypes>(1), GameCore::Requirements::Results());
}

// Linux XP2 RVA 0x2d59320
bool CommandCreateDistrict::Undo() {
    return Apply(static_cast<GameCore::WorldBuilder::Command::ApplyTypes>(0), GameCore::Requirements::Results());
}

} // namespace GameCore::WorldBuilder::City
