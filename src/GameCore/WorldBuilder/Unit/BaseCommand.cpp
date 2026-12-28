#include "GameCore/Player/ComponentIDAccess.inl"
#include "auto/GameCore/Player/Manager.inl"
#include "GameCore/Player/Manager.hpp"
#include "GameCore/Player/Functions.hpp"
#include "GameCore/Unit/CManager.hpp"
#include "GameCore/Unit/Functions.hpp"
#include "GameCore/WorldBuilder/Unit/BaseCommand.hpp"

namespace GameCore::WorldBuilder::Unit {

// Linux XP2 RVA 0x2d73b80
bool BaseCommand::IsValidID() const {
    const auto valid = m_eID.IsValid();
    auto& instance = GameCore::Player::Manager::GetInstance();
    if (!valid || !instance.IsValid(m_eID.GetPlayer()) || !GameCore::Unit::CManager::GetUnit(m_eID)) return false;
    return true;
}

// Linux XP2 RVA 0x2d73be0
bool BaseCommand::IsValidPlayer() const {
    auto& instance = GameCore::Player::Manager::GetInstance();
    return instance.IsValid(m_eID.GetPlayer());
}

} // namespace GameCore::WorldBuilder::Unit
