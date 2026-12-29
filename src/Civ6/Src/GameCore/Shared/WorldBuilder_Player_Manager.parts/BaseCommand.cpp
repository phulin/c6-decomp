#include "Civ6/Src/GameCore/XP2/Common/Player_Manager.parts/Manager.auto.inl"
#include "Civ6/Src/GameCore/XP2/Common/Player_Instance.h"
#include "Reconstruction/inc/GameCore/Player/Functions.hpp"
#include "Civ6/Src/GameCore/XP2/Common/Player_Manager.h"
#include "Civ6/Src/GameCore/XP2/Common/Player_Manager.parts/Manager.inl"
#include "Civ6/Src/GameCore/Shared/WorldBuilder_Player_Manager.h"

namespace GameCore::WorldBuilder::Player {

// Linux XP2 RVA 0x2d6c930
GameCore::Player::Instance * BaseCommand::GetPlayer() {
    auto& instance = GameCore::Player::Manager::GetInstance();
    if (instance.IsValid(m_ePlayer)) return &instance.GetPlayer(m_ePlayer);
    return nullptr;
}

// Linux XP2 RVA 0x2d6c8f0
bool BaseCommand::IsValidPlayer() const {
    return GameCore::Player::Manager::GetInstance().IsValid(m_ePlayer);
}

// Linux XP2 RVA 0x2d6c910
bool BaseCommand::IsValidPlayerID() const {
    return GameCore::Player::Manager::GetInstance().IsValidRange(m_ePlayer);
}

} // namespace GameCore::WorldBuilder::Player
