#include "GameCore/City/CManager.hpp"
#include "GameCore/Emergency/Instance.hpp"
#include "GameCore/Emergency/Manager.hpp"
#include "GameCore/Player/CityID.hpp"
#include "GameCore/Player/Manager.hpp"
#include "GameEffects/Objects/Emergency.hpp"
#include "GameCore/City/Instance.hpp"
#include "GameCore/Context/Globals.hpp"
#include "GameCore/Game/Instance.hpp"
#include "GameCore/Player/ComponentID.hpp"
#include "GameCore/Player/Instance.hpp"
#include "GameEffects/IModifierObject.hpp"
#include "GameEffects/IModifierObjectInterface.hpp"

namespace GameEffects::Objects {

// Linux XP2 RVA 0x23eb280
GameCore::Game::Instance * Emergency::EditGame() { return GameCore::Context::Globals::EditGame(); }

// Linux XP2 RVA 0x23eb2a0
const GameCore::Game::Instance * Emergency::GetGame() const { return GameCore::Context::Globals::GetGame(); }

} // namespace GameEffects::Objects

// Linux XP2 RVA 0x23eb110
bool GameEffects::Objects::Emergency::IsTemporary() const { return false; }

namespace GameEffects::Objects {

// Linux XP2 RVA 0x23eb260
const GameEffects::EmergencyReference Emergency::GetEmergency() const {
    return m_Emergency;
}

// Linux XP2 RVA 0x23eb2c0
GameCore::Player::Instance * Emergency::EditPlayer() {
    return GameCore::Context::Globals::GetPlayerManager().EditValidPlayer(std::get<0>(m_Emergency));
}

// Linux XP2 RVA 0x23eb2f0
const GameCore::Player::Instance * Emergency::GetPlayer() const {
    return GameCore::Context::Globals::GetPlayerManager().GetValidPlayer(std::get<0>(m_Emergency));
}

// Linux XP2 RVA 0x23eb340
GameCore::City::Instance * Emergency::EditCity() {
    const auto* event = GameCore::Emergency::Manager::Get().GetEmergency(m_Emergency);
    if (!event) return nullptr;
    const auto city = GameCore::Emergency::Instance::CITY_ID;
    if (event->GetData(city) == event->GetDataEnd()) return nullptr;
    return GameCore::City::CManager::EditCityAt(*event->GetData(city));
}

// Linux XP2 RVA 0x23eb3c0
const GameCore::City::Instance * Emergency::GetCity() const {
    const auto* event = GameCore::Emergency::Manager::Get().GetEmergency(m_Emergency);
    if (!event) return nullptr;
    const auto city = GameCore::Emergency::Instance::CITY_ID;
    if (event->GetData(city) == event->GetDataEnd()) return nullptr;
    return GameCore::City::CManager::GetCityAt(*event->GetData(city));
}

// Linux XP2 RVA 0x23eb440
GameCore::Player::ComponentID Emergency::GetCityComponentId() const {
    if (const auto* city = GetCity()) return city->GetComponentID();
    return {};
}

} // namespace GameEffects::Objects
