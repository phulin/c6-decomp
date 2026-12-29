#include "Civ6/Src/GameCore/Interfaces/GameCore_PlayerComponentID.parts/ComponentIDValue.inl"
#include "Civ6/Src/GameCore/XP2/Common/City_Instance.h"
#include "Reconstruction/inc/GameCore/City/Functions.hpp"
#include "Civ6/Src/GameCore/Interfaces/GameCore_PlayerComponentID.parts/ComponentIDAccess.inl"
#include "Civ6/Src/GameCore/XP2/Common/Player_Manager.parts/Manager.auto.inl"
#include "Civ6/Src/GameCore/XP2/Common/Player_Manager.h"
#include "Reconstruction/inc/GameCore/Player/Functions.hpp"
#include "Civ6/Src/GameCore/Core/Common/City_CManager.h"
#include "Civ6/Src/GameCore/Shared/WorldBuilder_City_Manager.h"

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
