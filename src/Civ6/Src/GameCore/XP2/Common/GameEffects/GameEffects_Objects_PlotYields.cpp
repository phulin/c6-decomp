#include "Reconstruction/inc/GameEffects/Logging/Functions.hpp"
#include "CivTech/Libs/Types/Types_GUID.h"
#include "Civ6/Src/GameCore/Core/Common/Plot_CityAttributes.h"
#include "Civ6/Src/GameCore/XP2/Common/Player_Cities.h"
#include "Civ6/Src/GameCore/Interfaces/GameCore_PlayerComponentID.h"
#include "Civ6/Src/GameCore/XP2/Common/Player_Manager.h"
#include "Civ6/Src/GameCore/XP2/Common/GameEffects/GameEffects_Objects_PlotYields.h"
#include "Civ6/Src/GameCore/XP2/Common/AI/CityBuild.h"
#include "Civ6/Src/GameCore/XP2/Common/AI/Value_Manager.h"
#include "Civ6/Src/GameCore/XP2/Common/City_Districts.h"
#include "Civ6/Src/GameCore/XP2/Common/City_Instance.h"
#include "Civ6/Src/GameCore/Core/Common/Context_Globals.h"
#include "Civ6/Src/GameCore/XP2/Common/Formation_Instance.h"
#include "Civ6/Src/GameCore/Shared/Base/Game_Instance.h"
#include "Civ6/Src/GameCore/XP2/Common/Game_NameManager.h"
#include "Civ6/Src/GameCore/XP2/Common/Game_Religion.h"
#include "Civ6/Src/GameCore/XP2/Common/Improvement_Yields.h"
#include "Civ6/Src/GameCore/Core/Common/Map_Instance.h"
#include "Civ6/Src/GameCore/XP2/Common/Player_Visibility_Instance.h"
#include "Civ6/Src/GameCore/Core/Common/Plot_Instance.h"
#include "Civ6/Src/GameCore/XP2/Common/MapGen/Terrain_Builder.h"
#include "Civ6/Src/GameCore/Interfaces/GameCore_PlayerComponentID.parts/ComponentID.inl"
#include "Civ6/Src/GameCore/XP2/Common/Player_EventManager.h"
#include "Civ6/Src/GameCore/XP2/Common/Player_Instance.h"
#include "Civ6/Src/GameCore/XP2/Common/Player_Religion.h"
#include "Civ6/Src/GameCore/XP2/Common/Player_Trade.h"
#include "Civ6/Src/GameCore/Interfaces/GameCoreTypes.h"
#include "Civ6/Src/GameCore/XP2/Common/Rules_Appeal.h"
#include "Civ6/Src/GameCore/XP2/Common/Rules_Placement.h"
#include "Civ6/Src/GameCore/Shared/Base/Unit_Manager.h"
#include "Civ6/Src/GameCore/Shared/Base/UnitOperations/Unit_Operations_FoundCity.h"
#include "Civ6/Src/GameCore/Shared/Base/UnitOperations/Unit_Operations_HarvestResource.h"
#include "Civ6/Src/GameCore/Core/Common/UnitOperations/Unit_Operations_Manager.h"
#include "Civ6/Src/GameCore/Shared/Base/UnitOperations/Unit_Operations_TeleportTo.h"
#include "Civ6/Src/GameCore/Core/Common/GameEffects/GameEffects_Interfaces_ModifierObject.h"
#include "Civ6/Src/GameCore/Core/Common/GameEffects/GameEffects_Validation.h"
#include "Civ6/Src/GameCore/XP2/Common/Formation_Instance.parts/Instance.inl"
#include "Civ6/Src/GameCore/XP2/Common/Game_Religion.parts/ReligionData.inl"
#include "Civ6/Src/GameCore/XP2/Common/Game_Religion.parts/ReligionCondemnFavor.inl"
#include "Civ6/Src/GameCore/XP2/Common/Rules_Placement.parts/ExpelOptions.inl"
#include "Civ6/Src/GameCore/XP2/Common/Formation_Instance.parts/Instance.auto.inl"
#include "Civ6/Src/GameCore/XP2/Common/Game_Religion.parts/Religion.auto.inl"
#include "Civ6/Src/GameCore/XP2/Common/Game_Religion.parts/ReligionData.auto.inl"
#include "Civ6/Src/GameCore/XP2/Common/Rules_Placement.parts/ExpelOptions.auto.inl"
#include "Civ6/Src/GameCore/Shared/SharedParameters.parts/Location0.auto.inl"
#include <sstream>

namespace GameEffects::Objects {

// Linux XP2 RVA 0x23edd30
PlotYields::PlotYields(const GameCore::Map::Plot::Instance * plot,
                      const GameCore::City::Instance * city,
                      GameCore::ImprovementTypes improvementOverride)
    : m_PlotYields(plot, city, improvementOverride) {}

// Linux XP2 RVA 0x23ede40
std::string PlotYields::GetTypeName() const {
    return "LOC_MODIFIER_OBJECT_PLOT_YIELDS";
}

// Linux XP2 RVA 0x23ede80
std::string PlotYields::GetName() const {
    return "PlotYields";
}

// Linux XP2 RVA 0x23ee2d0
const GameEffects::PlotReference PlotYields::GetPlot() const {
    return const_cast<GameCore::Map::Plot::Instance *>(m_PlotYields.GetPlot());
}

// Linux XP2 RVA 0x23ee300
const GameEffects::PlotIndex PlotYields::GetPlotIndex() const {
    return m_PlotYields.GetPlotIndex();
}

// Linux XP2 RVA 0x23ee350
const GameCore::PlayerTypes PlotYields::GetPlayerId() const {
    const auto owner = m_PlotYields.GetPlot()->GetOwner();
    const auto plot = m_PlotYields.GetPlot();
    return owner == GameCore::PlayerTypes(-1) ? plot->GetImprovementOwner() : plot->GetOwner();
}

// Linux XP2 RVA 0x23ee400
const GameCore::PlotCoord PlotYields::GetPlotLocation() const {
    return m_PlotYields.GetPlotLocation();
}

} // namespace GameEffects::Objects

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

// Linux XP2 RVA 0x23ee5e0
const GameCore::TeamTypes PlotYields::GetTeam() const {
    const auto * player = PlotYields::GetPlayer();
    return player ? player->GetTeam() : GameCore::TeamTypes(-1);
}

// Linux XP2 RVA 0x23ede20
static const GameEffects::ModifierObjectTypeId PlotYields_TypeId = {0xd30ce7a4, 0xd094, 0x4003, {0xa9, 0x0f, 0x7b, 0xc6, 0x89, 0x8c, 0xff, 0xf7}};
GameEffects::ModifierObjectTypeId PlotYields::GetTypeId() const {
    return PlotYields_TypeId;
}

// Linux XP2 RVA 0x23ee010
std::string PlotYields::ToString() const {
    std::stringstream stream;
    stream << "PlotYields";
    return stream.str();
}

// Linux XP2 RVA 0x23edec0
IModifierObjectInterface* PlotYields::QueryInterface(const ModifierObjectTypeId& type, bool report) {
    if (type == IPlotYieldsInterface::GetInterfaceTypeId())
        return static_cast<IPlotYieldsInterface*>(this);
    if (type == IPlayerInterface::GetInterfaceTypeId())
        return static_cast<IPlayerInterface*>(this);
    if (type == IPlotInterface::GetInterfaceTypeId())
        return static_cast<IPlotInterface*>(this);
    if (type == ICityInterface::GetInterfaceTypeId())
        return static_cast<ICityInterface*>(this);
    if (type == IGameInterface::GetInterfaceTypeId())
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
