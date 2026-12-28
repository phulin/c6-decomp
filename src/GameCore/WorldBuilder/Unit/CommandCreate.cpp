#include "GameCore/WorldBuilder/Unit/CommandCreate.hpp"

namespace GameCore::WorldBuilder::Unit {

// Linux XP2 RVA 0x2d73d20
const char * CommandCreate::GetName() const {
    return "Create Unit";
}

// Linux XP2 RVA 0x2d743b0
uint CommandCreate::GetType() const {
    return 0x7b055aac;
}

} // namespace GameCore::WorldBuilder::Unit

namespace GameCore::WorldBuilder::Unit {

} // namespace GameCore::WorldBuilder::Unit

namespace GameCore::WorldBuilder::Unit {

// Linux XP2 RVA 0x2d73d30
bool CommandCreate::CanRedo() const {
    return IsValidPlayer();
}

// Linux XP2 RVA 0x2d73dc0
bool CommandCreate::CanUndo() const {
    return IsValidID();
}

} // namespace GameCore::WorldBuilder::Unit
