#include "GameEffects/Logging/Functions.hpp"
#include "Types/Functions.hpp"
#include "Types/guid_t.hpp"
#include "GameCore/Player/Cities.hpp"
#include "GameCore/Player/Manager.hpp"
#include "GameEffects/Objects/Improvement.hpp"
#include "GameCore/City/Instance.hpp"
#include "GameCore/Context/Globals.hpp"
#include "GameCore/Definition/Belief.hpp"
#include "GameCore/Definitions/GetImprovementDefinitions.hpp"
#include "GameCore/Definition/Improvement.hpp"
#include "GameCore/District/Instance.hpp"
#include "GameCore/Game/Instance.hpp"
#include "GameCore/ImprovementInitializationParameters.hpp"
#include "GameCore/Map/Improvement/Builder.hpp"
#include "GameCore/Map/Instance.hpp"
#include "GameCore/Map/Plot/Instance.hpp"
#include "GameCore/Map/Terrain/Builder.hpp"
#include "GameCore/Player/CityID.hpp"
#include "GameCore/Player/ComponentID.inl"
#include "GameCore/Player/EventManager.hpp"
#include "GameCore/Player/Instance.hpp"
#include "GameCore/PlotCoord.hpp"
#include "GameCore/Unit/Manager.hpp"
#include "GameEffects/ArgumentProcessor.hpp"
#include "GameEffects/IModifierObject.hpp"
#include "GameEffects/IModifierObjectInterface.hpp"
#include "GameEffects/RequirementSystem.hpp"
#include "GameEffects/Requirements/PlayerHasImprovement.hpp"
#include "au/GameEffects/Objects/Improvement.cpp.h"
#include <sstream>

// Linux XP2 RVA 0x23ed0b0
bool GameEffects::Objects::Improvement::IsFixedLocation() const {
    return true;
}

namespace GameEffects::Objects {

// Linux XP2 RVA 0x23ec890
Improvement::Improvement(const GameEffects::ImprovementReference& improvement)
    : m_Improvement(improvement) {}

// Linux XP2 RVA 0x23ec9c0
std::string Improvement::GetTypeName() const {
    return "LOC_MODIFIER_OBJECT_IMPROVEMENT";
}

// Linux XP2 RVA 0x23eca00
std::string Improvement::GetName() const {
    const auto* definition = GameCore::Definitions::GetImprovementDefinitions().At(
        static_cast<unsigned>(m_Improvement.eImprovement));
    if (definition) return definition->GetName();
    return "Unknown Improvement";
}

// Linux XP2 RVA 0x23ed000
const GameEffects::PlotReference Improvement::GetPlot() const {
    if (m_Improvement.PlotIndex == -1) return nullptr;
    return const_cast<GameCore::Map::Plot::Instance*>(
        GameCore::Context::Globals::GetMap()->GetPlot(m_Improvement.PlotIndex));
}

// Linux XP2 RVA 0x23ed040
const GameEffects::PlotIndex Improvement::GetPlotIndex() const {
    return m_Improvement.PlotIndex;
}

// Linux XP2 RVA 0x23ed060
const GameCore::PlotCoord Improvement::GetPlotLocation() const {
    const auto* plot = Improvement::GetPlot();
    return plot ? plot->GetLocation() : GameCore::PlotCoord();
}

// Linux XP2 RVA 0x23ed100
const GameCore::PlayerTypes Improvement::GetPlayerId() const {
    return m_Improvement.ePlayerId;
}

// Linux XP2 RVA 0x23ed140
const GameCore::TeamTypes Improvement::GetTeam() const {
    const auto* player = Improvement::GetPlayer();
    return player ? player->GetTeam() : GameCore::TeamTypes(-1);
}

// Linux XP2 RVA 0x23ed1b0
GameCore::Game::Instance * Improvement::EditGame() { return GameCore::Context::Globals::EditGame(); }

// Linux XP2 RVA 0x23ed1d0
const GameCore::Game::Instance * Improvement::GetGame() const { return GameCore::Context::Globals::GetGame(); }

} // namespace GameEffects::Objects

// Linux XP2 RVA 0x23ecdf0
bool GameEffects::Objects::Improvement::IsTemporary() const { return false; }

namespace GameEffects::Objects {

// Linux XP2 RVA 0x23ecc10
const GameCore::City::Instance * Improvement::GetCity() const {
    const auto city = Improvement::GetCityComponentId();
    const auto* player = Improvement::GetPlayer();
    return player ? player->GetCities().Find(city.GetID()) : nullptr;
}

// Linux XP2 RVA 0x23ecf00
GameCore::ImprovementTypes Improvement::GetImprovement() const {
    return m_Improvement.eImprovement;
}

// Linux XP2 RVA 0x23ecf20
GameCore::City::Instance * Improvement::EditCity() {
    const auto city = Improvement::GetCityComponentId();
    const auto* player = Improvement::GetPlayer();
    return player ? player->GetCities().Find(city.GetID()) : nullptr;
}

// Linux XP2 RVA 0x23ecf70
GameCore::Player::ComponentID Improvement::GetCityComponentId() const {
    return m_Improvement.CityId;
}

// Linux XP2 RVA 0x23ecf90
const GameCore::Player::Instance * Improvement::GetPlayer() const {
    return GameCore::Context::Globals::GetPlayerManager().GetValidPlayer(Improvement::GetPlayerId());
}

// Linux XP2 RVA 0x23ed0d0
GameCore::Player::Instance * Improvement::EditPlayer() {
    return GameCore::Context::Globals::GetPlayerManager().EditValidPlayer(Improvement::GetPlayerId());
}

// Linux XP2 RVA 0x23ed170
const GameCore::Player::List * Improvement::GetTeamPlayers() const {
    const auto id = Improvement::GetTeam();
    return id == GameCore::TeamTypes(-1) ? nullptr : GameCore::Context::Globals::GetPlayerManager().GetTeamPlayers(id);
}

// Linux XP2 RVA 0x23ec9a0
static const GameEffects::ModifierObjectTypeId Improvement_TypeId = {0x1fac5e3a, 0xd778, 0x451a, {0xa7, 0xa2, 0x11, 0xea, 0x0c, 0x6e, 0x0e, 0x19}};
GameEffects::ModifierObjectTypeId Improvement::GetTypeId() const {
    return Improvement_TypeId;
}

// Linux XP2 RVA 0x23eca80
IModifierObjectInterface* Improvement::QueryInterface(const ModifierObjectTypeId& type, bool report) {
    constexpr ModifierObjectInterfaceTypeId improvementId =
        {0xb9ce0f3a, 0x70aa, 0x4b5d, {0x80, 0x30, 0x31, 0x16, 0x96, 0x85, 0x1d, 0xd6}};
    if (type == improvementId)
        return static_cast<IImprovementInterface*>(this);
    if (type == IPlotInterface::GetInterfaceTypeId())
        return static_cast<IPlotInterface*>(this);
    if (type == ICityInterface::GetInterfaceTypeId()) {
        if (!Improvement::GetCity())
            return nullptr;
        return static_cast<ICityInterface*>(this);
    }
    if (type == IPlayerInterface::GetInterfaceTypeId())
        return static_cast<IPlayerInterface*>(this);
    if (type == ITeamInterface::GetInterfaceTypeId())
        return static_cast<ITeamInterface*>(this);
    if (type == IGameInterface::GetInterfaceTypeId())
        return static_cast<IGameInterface*>(this);
    if (report) Logging::ObjectDoesNotSupportInterface(Improvement::ToString(), type);
    return nullptr;
}

// Linux XP2 RVA 0x23ece00
bool Improvement::operator<(const IModifierObject& rhs) const {
    if (!(rhs.GetTypeId() == Improvement::GetTypeId()))
        return rhs.GetTypeId() < Improvement::GetTypeId();
    const auto& other = static_cast<const Improvement&>(rhs);
    return m_Improvement < other.m_Improvement;
}

// Linux XP2 RVA 0x23ece90
bool Improvement::operator==(const IModifierObject& rhs) const {
    if (!(rhs.GetTypeId() == Improvement::GetTypeId()))
        return false;
    const auto& other = static_cast<const Improvement&>(rhs);
    return m_Improvement == other.m_Improvement;
}


// Linux XP2 RVA 0x23ecc60
std::string Improvement::ToString() const {
    std::stringstream text;
    text << "Improvement: " << static_cast<int>(m_Improvement.eImprovement) << ", PlotIndex: " << m_Improvement.PlotIndex
         << ", Owner: " << static_cast<int>(m_Improvement.ePlayerId);
    return text.str();
}

} // namespace GameEffects::Objects
