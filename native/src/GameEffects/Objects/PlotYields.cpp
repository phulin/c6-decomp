#include "GameEffects/Logging/Functions.hpp"
#include "Types/Functions.hpp"
#include "Types/guid_t.hpp"
#include "GameCore/Map/Plot/CityAttributes.hpp"
#include "GameCore/Player/Cities.hpp"
#include "GameCore/Player/CityID.hpp"
#include "GameCore/Player/Manager.hpp"
#include "GameEffects/Objects/PlotYields.hpp"
#include "GameCore/AI/CityBuild.hpp"
#include "GameCore/AI/ValueManager.hpp"
#include "GameCore/City/Districts.hpp"
#include "GameCore/City/Instance.hpp"
#include "GameCore/Context/Globals.hpp"
#include "GameCore/Formation/Instance.hpp"
#include "GameCore/Game/Instance.hpp"
#include "GameCore/Game/NameManager.hpp"
#include "GameCore/Game/Religion.hpp"
#include "GameCore/Map/Improvement/Yields.hpp"
#include "GameCore/Map/Instance.hpp"
#include "GameCore/Map/Player/Visibility/Instance.hpp"
#include "GameCore/Map/Plot/Instance.hpp"
#include "GameCore/Map/Terrain/Builder.hpp"
#include "GameCore/Player/ComponentID.hpp"
#include "GameCore/Player/EventManager.hpp"
#include "GameCore/Player/Instance.hpp"
#include "GameCore/Player/Religion.hpp"
#include "GameCore/Player/Trade.hpp"
#include "GameCore/PlotCoord.hpp"
#include "GameCore/Rules/Appeal/Instance.hpp"
#include "GameCore/Rules/Placement/ExpelOptions.hpp"
#include "GameCore/Unit/Manager.hpp"
#include "GameCore/Unit/Operations/FoundCity.hpp"
#include "GameCore/Unit/Operations/HarvestResource.hpp"
#include "GameCore/Unit/Operations/Manager.hpp"
#include "GameCore/Unit/Operations/TeleportTo.hpp"
#include "GameEffects/IModifierObject.hpp"
#include "GameEffects/IModifierObjectInterface.hpp"
#include "GameEffects/Validation.hpp"

// Linux XP2 RVA 0x23ee460
bool GameEffects::Objects::PlotYields::IsFixedLocation() const {
    return true;
}

namespace GameEffects::Objects {

// Linux XP2 RVA 0x23ee250
GameCore::Game::Instance * PlotYields::EditGame() { return GameCore::Context::Globals::EditGame(); }

// Linux XP2 RVA 0x23ee270
const GameCore::Game::Instance * PlotYields::GetGame() const { return GameCore::Context::Globals::GetGame(); }

} // namespace GameEffects::Objects

// Linux XP2 RVA 0x23ee240
bool GameEffects::Objects::PlotYields::IsTemporary() const { return true; }

// Linux XP2 RVA 0x23ee290
GameEffects::PlotYieldData & GameEffects::Objects::PlotYields::EditPlotYields() { return m_PlotYields; }

// Linux XP2 RVA 0x23ee2b0
const GameEffects::PlotYieldData & GameEffects::Objects::PlotYields::GetPlotYields() const { return m_PlotYields; }

namespace GameEffects::Objects {

// Linux XP2 RVA 0x23ee320
GameCore::Player::Instance * PlotYields::EditPlayer() {
    const auto owner = PlotYields::GetPlayerId();
    if (owner == GameCore::PlayerTypes(-1)) return nullptr;
    return GameCore::Context::Globals::GetPlayerManager().EditValidPlayer(owner);
}

// Linux XP2 RVA 0x23ee3b0
const GameCore::Player::Instance * PlotYields::GetPlayer() const {
    const auto owner = PlotYields::GetPlayerId();
    if (owner == GameCore::PlayerTypes(-1)) return nullptr;
    return GameCore::Context::Globals::GetPlayerManager().GetValidPlayer(owner);
}

// Linux XP2 RVA 0x23ee480
GameCore::City::Instance * PlotYields::EditCity() {
    const auto city = PlotYields::GetCityComponentId();
    if (!city.IsValid()) return nullptr;
    const auto& player = GameCore::Context::Globals::GetPlayer(city.GetOwner());
    return player.GetCities().Find(city.GetID());
}

// Linux XP2 RVA 0x23ee4e0
GameCore::Player::ComponentID PlotYields::GetCityComponentId() const {
    const auto* plot = m_PlotYields.GetPlot();
    return plot ? plot->GetCityAttributes().GetOwningCity() : GameCore::Player::CityID{};
}

// Linux XP2 RVA 0x23ee550
const GameCore::City::Instance * PlotYields::GetCity() const {
    const auto city = PlotYields::GetCityComponentId();
    if (!city.IsValid()) return nullptr;
    const auto& player = GameCore::Context::Globals::GetPlayer(city.GetOwner());
    return player.GetCities().Find(city.GetID());
}

// Linux XP2 RVA 0x23ee610
const GameCore::Player::List * PlotYields::GetTeamPlayers() const {
    const auto team = PlotYields::GetTeam();
    return team == GameCore::TeamTypes(-1) ? nullptr : GameCore::Context::Globals::GetPlayerManager().GetTeamPlayers(team);
}

// Linux XP2 RVA 0x23ede20
GameEffects::ModifierObjectTypeId PlotYields::GetTypeId() const {
    return {0xd30ce7a4, 0xd094, 0x4003, {0xa9, 0x0f, 0x7b, 0xc6, 0x89, 0x8c, 0xff, 0xf7}};
}

// Linux XP2 RVA 0x23edec0
IModifierObjectInterface* PlotYields::QueryInterface(const ModifierObjectTypeId& type, bool report) {
    constexpr ModifierObjectInterfaceTypeId plotYieldsId =
        {0x0f636a11, 0xf075, 0x48f6, {0x8b, 0x64, 0x54, 0xce, 0x81, 0x10, 0x91, 0x9c}};
    if (type == plotYieldsId)
        return static_cast<IPlotYieldsInterface*>(this);
    constexpr ModifierObjectInterfaceTypeId playerId =
        {0x3bca4c49, 0xf422, 0x44ae, {0x8a, 0x10, 0x85, 0x7b, 0x3e, 0xce, 0xfd, 0x3a}};
    if (type == playerId)
        return static_cast<IPlayerInterface*>(this);
    constexpr ModifierObjectInterfaceTypeId plotId =
        {0xb653a88b, 0x121d, 0x43af, {0x89, 0x17, 0x2e, 0xad, 0xa2, 0xd3, 0x9f, 0x84}};
    if (type == plotId)
        return static_cast<IPlotInterface*>(this);
    constexpr ModifierObjectInterfaceTypeId cityId =
        {0xde7bb784, 0x1e7f, 0x4245, {0x95, 0xd5, 0x51, 0x72, 0x02, 0xf0, 0xcb, 0x64}};
    if (type == cityId)
        return static_cast<ICityInterface*>(this);
    constexpr ModifierObjectInterfaceTypeId gameId =
        {0x8c5f89f4, 0x5cf8, 0x4ded, {0xa5, 0xc4, 0xdc, 0xbc, 0x1c, 0x2f, 0x51, 0x4b}};
    if (type == gameId)
        return static_cast<IGameInterface*>(this);
    if (report) Logging::ObjectDoesNotSupportInterface(PlotYields::ToString(), type);
    return nullptr;
}

// Linux XP2 RVA 0x23ee150
bool PlotYields::operator<(const IModifierObject& rhs) const {
    if (!(rhs.GetTypeId() == PlotYields::GetTypeId()))
        return rhs.GetTypeId() < PlotYields::GetTypeId();
    return ModifierObject::GetInstanceId() < rhs.GetInstanceId();
}

// Linux XP2 RVA 0x23ee1e0
bool PlotYields::operator==(const IModifierObject& rhs) const {
    if (!(rhs.GetTypeId() == PlotYields::GetTypeId()))
        return false;
    return ModifierObject::GetInstanceId() == rhs.GetInstanceId();
}

} // namespace GameEffects::Objects
