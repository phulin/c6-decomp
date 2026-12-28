#include "GameCore/Player/Instance.hpp"
#include "GameCore/Player/Eras.hpp"
#include "GameCore/WorldBuilder/Player/CommandSetEra.hpp"

namespace GameCore::WorldBuilder::Player {

// Linux XP2 RVA 0x2d6d290
bool CommandSetEra::CanRedo() const {
    return IsValidPlayerID();
}

// Linux XP2 RVA 0x2d6d310
bool CommandSetEra::CanUndo() const {
    return IsValidPlayerID();
}

// Linux XP2 RVA 0x2d6d280
const char * CommandSetEra::GetName() const {
    return "Set Player Era";
}

// Linux XP2 RVA 0x2d6e910
uint CommandSetEra::GetType() const {
    return 0x764958a7;
}

} // namespace GameCore::WorldBuilder::Player
