#include "auto/GameCore/Player/Manager.inl"
#include "GameCore/Player/Instance.hpp"
#include "GameCore/Player/Functions.hpp"
#include "GameCore/Player/Manager.hpp"
#include "GameCore/Player/Manager.inl"
#include "GameCore/WorldBuilder/Player/BaseCommand.hpp"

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
