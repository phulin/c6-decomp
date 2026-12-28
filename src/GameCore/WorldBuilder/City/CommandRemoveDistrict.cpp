#include "GameCore/WorldBuilder/City/CommandRemoveDistrict.hpp"

namespace GameCore::WorldBuilder::City {

// Linux XP2 RVA 0x2d59470
const char * CommandRemoveDistrict::GetName() const {
    return "City Remove District";
}

// Linux XP2 RVA 0x2d5a960
uint CommandRemoveDistrict::GetType() const {
    return 0xefc40eea;
}

// Linux XP2 RVA 0x2d59490
bool CommandRemoveDistrict::Redo() {
    return Apply(static_cast<GameCore::WorldBuilder::Command::ApplyTypes>(1));
}

// Linux XP2 RVA 0x2d59580
bool CommandRemoveDistrict::Undo() {
    return Apply(static_cast<GameCore::WorldBuilder::Command::ApplyTypes>(0));
}

} // namespace GameCore::WorldBuilder::City

namespace GameCore::WorldBuilder::City {

} // namespace GameCore::WorldBuilder::City

namespace GameCore::WorldBuilder::City {

// Linux XP2 RVA 0x2d59570
bool CommandRemoveDistrict::CanUndo() const {
    return IsValidPlayer();
}

} // namespace GameCore::WorldBuilder::City
