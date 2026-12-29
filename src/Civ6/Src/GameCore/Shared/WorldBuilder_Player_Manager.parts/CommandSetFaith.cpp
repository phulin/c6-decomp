#include "Civ6/Src/GameCore/XP2/Common/Player_Instance.parts/InstanceEditReligion.inl"
#include "Civ6/Src/GameCore/Shared/WorldBuilder_Player_Manager.h"
#include "Reconstruction/inc/GameCore/WorldBuilder/Player/Functions.hpp"
#include "Civ6/Src/GameCore/XP2/Common/Player_Instance.h"
#include "Civ6/Src/GameCore/XP2/Common/Player_Religion.h"
#include "au/GameCore/WorldBuilder/Player/CommandSetFaith.cpp.h"

namespace GameCore::WorldBuilder::Player {

// Linux XP2 RVA 0x2d6d9a0
const char * CommandSetFaith::GetName() const {
    return "Set Player Gold";
}

} // namespace GameCore::WorldBuilder::Player

namespace GameCore::WorldBuilder::Player {

// Linux XP2 RVA 0x2d6d9b0
bool CommandSetFaith::CanRedo() const {
    return IsValidPlayerID();
}

// Linux XP2 RVA 0x2d6da20
bool CommandSetFaith::CanUndo() const {
    return IsValidPlayerID();
}

// Linux XP2 RVA 0x2d6d9c0
bool CommandSetFaith::Redo() {
    auto* player = GetPlayer();
    if (player) {
        auto& religion = player->EditReligion();
        religion.SetFaithBalance(m_xAmount);
        GameCore::WorldBuilder::Player::Manager::OnPlayerEdited(m_ePlayer);
        return true;
    }
    return false;
}

// Linux XP2 RVA 0x2d6da30
bool CommandSetFaith::Undo() {
    auto* player = GetPlayer();
    if (player) {
        auto& religion = player->EditReligion();
        religion.SetFaithBalance(m_xPrevAmount);
        GameCore::WorldBuilder::Player::Manager::OnPlayerEdited(m_ePlayer);
        return true;
    }
    return false;
}

} // namespace GameCore::WorldBuilder::Player
