#include "GameEffects/Logging/Functions.hpp"
#include "Types/Functions.hpp"
#include "Types/guid_t.hpp"
#include "GameCore/City/CManager.hpp"
#include "GameCore/Emergency/Instance.hpp"
#include "GameCore/Emergency/Manager.hpp"
#include "GameCore/Player/CityID.hpp"
#include "GameCore/Player/Manager.hpp"
#include "GameEffects/Objects/Emergency.hpp"
#include "GameCore/City/Instance.hpp"
#include "GameCore/Context/Globals.hpp"
#include "GameCore/Game/Instance.hpp"
#include "GameCore/Player/ComponentID.inl"
#include "GameCore/Player/Instance.hpp"
#include "GameEffects/IModifierObject.hpp"
#include "GameEffects/IModifierObjectInterface.hpp"
#include "au/GameEffects/Objects/Emergency.cpp.h"
#include <sstream>

namespace GameEffects::Objects {

// Linux XP2 RVA 0x23eaba0
Emergency::Emergency(const GameEffects::EmergencyReference& emergency) {
    m_Emergency = emergency;
}

// Linux XP2 RVA 0x23eaca0
std::string Emergency::GetTypeName() const {
    return "LOC_MODIFIER_OBJECT_EMERGENCY";
}

// Linux XP2 RVA 0x23eace0
std::string Emergency::GetName() const {
    const auto* player = GameCore::Context::Globals::GetPlayerManager().GetValidPlayer(std::get<0>(m_Emergency));
    if (player) {
        std::stringstream stream;
        stream << "Emergency Targeting " << player->GetName();
        return stream.str();
    }
    return "Unknown Emergency";
}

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

// Linux XP2 RVA 0x23eb320
const GameCore::PlayerTypes Emergency::GetPlayerId() const {
    return std::get<0>(m_Emergency);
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
    if (const auto* city = Emergency::GetCity()) return city->GetComponentID();
    return {};
}

// Linux XP2 RVA 0x23eac80
static const GameEffects::ModifierObjectTypeId Emergency_TypeId = {0xa832001b, 0x7211, 0x4518, {0x89, 0x93, 0xbd, 0xd8, 0xa0, 0xb4, 0xd5, 0x45}};
GameEffects::ModifierObjectTypeId Emergency::GetTypeId() const {
    return Emergency_TypeId;
}

// Linux XP2 RVA 0x23eae80
IModifierObjectInterface* Emergency::QueryInterface(const ModifierObjectTypeId& type, bool report) {
    if (type == IEmergencyInterface::GetInterfaceTypeId())
        return static_cast<IEmergencyInterface*>(this);
    if (type == IGameInterface::GetInterfaceTypeId())
        return static_cast<IGameInterface*>(this);
    if (type == IPlayerInterface::GetInterfaceTypeId())
        return static_cast<IPlayerInterface*>(this);
    if (type == ICityInterface::GetInterfaceTypeId())
        return static_cast<ICityInterface*>(this);
    if (report) Logging::ObjectDoesNotSupportInterface(Emergency::ToString(), type);
    return nullptr;
}

// Linux XP2 RVA 0x23eb120
bool Emergency::operator<(const IModifierObject& rhs) const {
    if (!(rhs.GetTypeId() == Emergency::GetTypeId()))
        return rhs.GetTypeId() < Emergency::GetTypeId();
    const auto& other = static_cast<const Emergency&>(rhs);
    return m_Emergency < other.m_Emergency;
}

// Linux XP2 RVA 0x23eb1e0
bool Emergency::operator==(const IModifierObject& rhs) const {
    if (!(rhs.GetTypeId() == Emergency::GetTypeId()))
        return false;
    const auto& other = static_cast<const Emergency&>(rhs);
    return m_Emergency == other.m_Emergency;
}


// Linux XP2 RVA 0x23eafa0
std::string Emergency::ToString() const {
    std::stringstream text;
    text << "Emergency Targeting " << static_cast<int>(std::get<0>(m_Emergency)) << " of type "
         << static_cast<int>(std::get<1>(m_Emergency));
    return text.str();
}

} // namespace GameEffects::Objects
