#include "GameCore/Player/ComponentIDValue.inl"
#include "GameCore/City/Instance.hpp"
#include "GameCore/City/Functions.hpp"
#include "GameCore/Player/ComponentIDAccess.inl"
#include "auto/GameCore/Player/Manager.inl"
#include "GameCore/Player/Manager.hpp"
#include "GameCore/Player/Functions.hpp"
#include "GameCore/City/CManager.hpp"
#include "GameCore/WorldBuilder/City/BaseCommand.hpp"

namespace GameCore::WorldBuilder::City {

// Linux XP2 RVA 0x2d58720
GameCore::City::Instance * BaseCommand::GetCity() {
    auto* playerCities = GetPlayerCities();
    if (playerCities) return playerCities->Find(m_eID.GetID());
    return nullptr;
}

// Linux XP2 RVA 0x2d58620
bool BaseCommand::IsValidID() const {
    const auto valid = m_eID.IsValid();
    auto& instance = GameCore::Player::Manager::GetInstance();
    if (!valid || !instance.IsValid(m_eID.GetPlayer()) || !GameCore::City::CManager::GetCity(m_eID)) return false;
    return true;
}

// Linux XP2 RVA 0x2d58680
bool BaseCommand::IsValidPlayer() const {
    auto& instance = GameCore::Player::Manager::GetInstance();
    return instance.IsValid(m_eID.GetPlayer());
}

} // namespace GameCore::WorldBuilder::City
