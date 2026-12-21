#include "GameCore/Player/ComponentID.inl"
#include "GameEffects/Logging/Functions.hpp"
#include "Types/Functions.hpp"
#include "Types/guid_t.hpp"
#include "GameCore/Player/Cities.hpp"
#include "GameCore/Player/Manager.hpp"
#include "GameEffects/Objects/City.hpp"
#include "GameCore/City/Instance.hpp"
#include "GameCore/Context/Globals.hpp"
#include "GameCore/Definition/Belief.hpp"
#include "GameCore/Definition/Improvement.hpp"
#include "GameCore/District/Instance.hpp"
#include "GameCore/Game/Instance.hpp"
#include "GameCore/ImprovementInitializationParameters.hpp"
#include "GameCore/Map/Improvement/Builder.hpp"
#include "GameCore/Map/Plot/Instance.hpp"
#include "GameCore/Map/Terrain/Builder.hpp"
#include "GameCore/Player/CityID.hpp"
#include "GameCore/Player/EventManager.hpp"
#include "GameCore/Player/Instance.hpp"
#include "GameCore/PlotCoord.hpp"
#include "GameCore/Unit/Manager.hpp"
#include "GameEffects/ArgumentProcessor.hpp"
#include "GameEffects/IModifierObject.hpp"
#include "GameEffects/IModifierObjectInterface.hpp"
#include "GameEffects/RequirementSystem.hpp"
#include "GameEffects/Requirements/PlayerHasImprovement.hpp"

// Linux XP2 RVA 0x23e9690
bool GameEffects::Objects::City::IsFixedLocation() const {
    return true;
}

namespace GameEffects::Objects {

// Linux XP2 RVA 0x23e9720
GameCore::Game::Instance * City::EditGame() { return GameCore::Context::Globals::EditGame(); }

// Linux XP2 RVA 0x23e9740
const GameCore::Game::Instance * City::GetGame() const { return GameCore::Context::Globals::GetGame(); }

} // namespace GameEffects::Objects

// Linux XP2 RVA 0x23e9460
bool GameEffects::Objects::City::IsTemporary() const { return false; }

// Linux XP2 RVA 0x23e9470
GameEffects::CitySubType GameEffects::Objects::City::GetCitySubType() const { return m_SubType; }

namespace GameEffects::Objects {

// Linux XP2 RVA 0x23e8f00
const GameCore::City::Instance * City::GetCity() const {
    const auto* player = City::GetPlayer();
    return player ? player->GetCities().Find(m_City.GetID()) : nullptr;
}

// Linux XP2 RVA 0x23e9490
GameCore::City::Instance * City::EditCity() {
    const auto* player = City::GetPlayer();
    return player ? player->GetCities().Find(m_City.GetID()) : nullptr;
}

// Linux XP2 RVA 0x23e94e0
const GameCore::Player::Instance * City::GetPlayer() const {
    return GameCore::Context::Globals::GetPlayerManager().GetValidPlayer(m_City.GetOwner());
}

// Linux XP2 RVA 0x23e9530
GameCore::Player::ComponentID City::GetCityComponentId() const {
    return m_City;
}

// Linux XP2 RVA 0x23e9570
GameCore::Player::Instance * City::EditPlayer() {
    return GameCore::Context::Globals::GetPlayerManager().EditValidPlayer(m_City.GetOwner());
}

// Linux XP2 RVA 0x23e96e0
const GameCore::Player::List * City::GetTeamPlayers() const {
    const auto id = City::GetTeam();
    return id == GameCore::TeamTypes(-1) ? nullptr : GameCore::Context::Globals::GetPlayerManager().GetTeamPlayers(id);
}

// Linux XP2 RVA 0x23e8ec0
GameEffects::ModifierObjectTypeId City::GetTypeId() const {
    return {0x8f769784, 0x3ad1, 0x4d5f, {0xa5, 0x56, 0xc7, 0x21, 0xef, 0x97, 0x17, 0x60}};
}

// Linux XP2 RVA 0x23e8ff0
IModifierObjectInterface* City::QueryInterface(const ModifierObjectTypeId& type, bool report) {
    if (type == ICityInterface::GetInterfaceTypeId())
        return static_cast<ICityInterface*>(this);
    if (type == IPlayerInterface::GetInterfaceTypeId())
        return static_cast<IPlayerInterface*>(this);
    if (type == IPlotInterface::GetInterfaceTypeId())
        return static_cast<IPlotInterface*>(this);
    if (type == ITeamInterface::GetInterfaceTypeId())
        return static_cast<ITeamInterface*>(this);
    if (type == IGameInterface::GetInterfaceTypeId())
        return static_cast<IGameInterface*>(this);
    if (report) Logging::ObjectDoesNotSupportInterface(City::ToString(), type);
    return nullptr;
}

// Linux XP2 RVA 0x23e9310
bool City::operator<(const IModifierObject& rhs) const {
    if (!(rhs.GetTypeId() == City::GetTypeId()))
        return rhs.GetTypeId() < City::GetTypeId();
    const auto& other = static_cast<const City&>(rhs);
    if (m_City < other.m_City) return true;
    if (other.m_City < m_City) return false;
    if (m_SubType < other.m_SubType) return true;
    if (other.m_SubType < m_SubType) return false;
    return m_SubValue < other.m_SubValue;
}

// Linux XP2 RVA 0x23e93e0
bool City::operator==(const IModifierObject& rhs) const {
    if (!(rhs.GetTypeId() == City::GetTypeId()))
        return false;
    const auto& other = static_cast<const City&>(rhs);
    return m_City == other.m_City &&
           m_SubType == other.m_SubType &&
           m_SubValue == other.m_SubValue;
}

} // namespace GameEffects::Objects
