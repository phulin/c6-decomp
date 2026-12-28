#include "GameCore/Player/InstanceEditReligion.inl"
#include "GameCore/WorldBuilder/Player/Manager.hpp"
#include "GameCore/WorldBuilder/Player/Functions.hpp"
#include "GameCore/Player/Instance.hpp"
#include "GameCore/Player/Religion.hpp"
#include "GameCore/WorldBuilder/Player/CommandSetFaith.hpp"
#include "au/GameCore/WorldBuilder/Player/CommandSetFaith.cpp.h"

namespace GameCore::WorldBuilder::Player {

// Linux XP2 RVA 0x2d6d9a0
const char * CommandSetFaith::GetName() const {
    return "Set Player Gold";
}



} // namespace GameCore::WorldBuilder::Player

namespace GameCore::WorldBuilder::Player {

} // namespace GameCore::WorldBuilder::Player

namespace GameCore::WorldBuilder::Player {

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
