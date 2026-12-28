#include "GameCore/TechTypes.hpp"
#include "GameCore/Functions.hpp"
#include "GameCore/WorldBuilder/Player/CommandSetTech.hpp"
#include "au/GameCore/WorldBuilder/Player/CommandSetTech.cpp.h"

namespace GameCore::WorldBuilder::Player {

// Linux XP2 RVA 0x2d6d410
const char * CommandSetTech::GetName() const {
    return "Set Player Tech";
}



} // namespace GameCore::WorldBuilder::Player

namespace GameCore::WorldBuilder::Player {

} // namespace GameCore::WorldBuilder::Player

namespace GameCore::WorldBuilder::Player {

// Linux XP2 RVA 0x2d6d420
bool CommandSetTech::CanRedo() const {
    return IsValidPlayerID();
}

// Linux XP2 RVA 0x2d6d520
bool CommandSetTech::CanUndo() const {
    return IsValidPlayerID();
}

// Linux XP2 RVA 0x2d6d570
bool CommandSetTech::IsValid() const {
    if (m_eTech != static_cast<GameCore::TechTypes>(-1)) {
        if (IsValidPlayer()) {
            if (m_iProgress == m_iPrevProgress) return false;
            return true;
        }
        return false;
    }
    return false;
}

} // namespace GameCore::WorldBuilder::Player
