#include "Civ6/Src/GameCore/XP2/Common/Player_Instance.parts/InstanceEditTreasury.inl"
#include "Civ6/Src/GameCore/Shared/WorldBuilder_Player_Manager.h"
#include "Reconstruction/inc/GameCore/WorldBuilder/Player/Functions.hpp"
#include "Civ6/Src/GameCore/XP2/Common/Player_Instance.h"
#include "Civ6/Src/GameCore/XP2/Common/Player_Treasury.h"
#include "au/GameCore/WorldBuilder/Player/CommandSetGold.cpp.h"

namespace GameCore::WorldBuilder::Player {

// Linux XP2 RVA 0x2d6d830
const char * CommandSetGold::GetName() const {
    return "Set Player Gold";
}

} // namespace GameCore::WorldBuilder::Player

namespace GameCore::WorldBuilder::Player {

// Linux XP2 RVA 0x2d6d8b0
bool CommandSetGold::CanUndo() const {
    return IsValidPlayerID();
}

// Linux XP2 RVA 0x2d6d840
bool CommandSetGold::CanRedo() const {
    return IsValidPlayerID();
}

// Linux XP2 RVA 0x2d6d850
bool CommandSetGold::Redo() {
    auto* player = GetPlayer();
    if (player) {
        auto& treasury = player->EditTreasury();
        treasury.SetGoldBalance(m_xAmount);
        GameCore::WorldBuilder::Player::Manager::OnPlayerEdited(m_ePlayer);
        return true;
    }
    return false;
}

// Linux XP2 RVA 0x2d6d8c0
bool CommandSetGold::Undo() {
    auto* player = GetPlayer();
    if (player) {
        auto& treasury = player->EditTreasury();
        treasury.SetGoldBalance(m_xPrevAmount);
        GameCore::WorldBuilder::Player::Manager::OnPlayerEdited(m_ePlayer);
        return true;
    }
    return false;
}

} // namespace GameCore::WorldBuilder::Player
