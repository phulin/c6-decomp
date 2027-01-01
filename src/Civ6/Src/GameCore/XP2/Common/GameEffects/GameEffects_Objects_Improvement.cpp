#include "Civ6/Src/GameCore/Shared/Serialization_Helpers.h"

#include "CivTech/Libs/Serialization/Common/Serialization_IOStreams.h"

#include "Civ6/Src/GameCore/XP2/Common/Combat_Results.h"

#include "Civ6/Src/GameCore/Core/Common/Context_Globals.h"

#include "Civ6/Src/GameCore/Core/Common/Map_Instance.h"

#include "Civ6/Src/GameCore/Core/Common/Plot_Instance.h"

#include "Civ6/Src/GameCore/Interfaces/GameCore_PlayerComponentID.h"

#include "Civ6/Src/GameCore/XP2/Common/Player_Districts.h"

#include "Civ6/Src/GameCore/XP2/Common/Player_Instance.h"

#include "Civ6/Src/GameCore/XP2/Common/Player_Manager.h"

#include "Civ6/Src/GameCore/XP2/Common/Player_Diplomacy.h"

#include "Civ6/Src/GameCore/XP2/Common/Player_Units.h"

#include "Civ6/Src/GameCore/Interfaces/GameCoreTypes.h"

#include "Civ6/Src/GameCore/XP2/Common/Trade_Manager.h"

#include "Civ6/Src/GameCore/XP2/Common/Trade_Route.h"

#include "Civ6/Src/GameCore/XP2/Common/Unit_Instance.h"

#include "Civ6/Src/GameCore/Core/Common/GameEffects/GameEffects_Utilities.h"

#include "Civ6/Src/GameCore/Core/Common/GameEffects/GameEffects_Interfaces.h"

#include "Civ6/Src/GameCore/XP2/Common/GameEffects/GameEffects_ExternalTypes.h"

#include "Civ6/Src/GameCore/XP2/Common/GameEffects/GameEffects_Objects_Alliance.h"

#include "Civ6/Src/GameCore/Shared/Base/GameEffects/GameEffects_Objects_ArtifactExtraction.h"

#include "Civ6/Src/GameCore/XP2/Common/GameEffects/GameEffects_Objects_Belief.h"

#include "Civ6/Src/GameCore/XP2/Common/GameEffects/GameEffects_Objects_Congress.h"

#include "Civ6/Src/GameCore/XP2/Common/GameEffects/GameEffects_Objects_District.h"

#include "Civ6/Src/GameCore/XP2/Common/GameEffects/GameEffects_Objects_Emergency.h"

#include "Civ6/Src/GameCore/XP2/Common/GameEffects/GameEffects_Objects_Game.h"

#include "Civ6/Src/GameCore/XP2/Common/GameEffects/GameEffects_Objects_Improvement.h"

#include "Civ6/Src/GameCore/XP2/Common/GameEffects/GameEffects_Objects_Player.h"

#include "Civ6/Src/GameCore/XP2/Common/GameEffects/GameEffects_Objects_PotentialTradeRoute.h"

#include "Civ6/Src/GameCore/XP2/Common/GameEffects/GameEffects_Objects_Team.h"

#include "Civ6/Src/GameCore/XP2/Common/GameEffects/GameEffects_Objects_TradeRoute.h"

#include "Civ6/Src/GameCore/XP2/Common/GameEffects/GameEffects_Objects_Unit.h"

#include "Civ6/Src/GameCore/Shared/Base/GameEffects/GameEffects_Objects_UnitDeath.h"

#include <cstdint>

#include <memory>

#include <tuple>

#include "Civ6/Src/GameCore/Core/Common/GameEffects/GameEffects_Logging.h"

#include "CivTech/Libs/Types/Types_GUID.h"

#include "Civ6/Src/GameCore/XP2/Common/Player_Cities.h"

#include "Civ6/Src/GameCore/XP2/Common/City_Instance.h"

#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_Belief.h"

#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_Prototypes.h"

#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_Improvement.h"

#include "Civ6/Src/GameCore/XP2/Common/District_Instance.h"

#include "Civ6/Src/GameCore/Shared/Base/Game_Instance.h"

#include "Civ6/Src/GameCore/XP2/Common/Improvement_Builder.h"

#include "Civ6/Src/GameCore/XP2/Common/MapGen/Terrain_Builder.h"

#include "Civ6/Src/GameCore/XP2/Common/Player_EventManager.h"

#include "Civ6/Src/GameCore/Shared/Base/Unit_Manager.h"

#include "Civ6/Src/GameCore/Core/Common/GameEffects/GameEffects_ArgumentProcessing.h"

#include "Civ6/Src/GameCore/Core/Common/GameEffects/GameEffects_Interfaces_ModifierObject.h"

#include "Civ6/Src/GameCore/Core/Common/GameEffects/GameEffects_RequirementSystem.h"

#include "Civ6/Src/GameCore/Shared/Base/GameEffects/GameEffects_Requirements_PlayerHasImprovement.h"

#include <sstream>

namespace GameEffects::Objects {

// Linux XP2 RVA 0x23ec890
Improvement::Improvement(const GameEffects::ImprovementReference& improvement)
    : m_Improvement(improvement) {}

// Linux XP2 RVA 0x23ec980
Improvement::~Improvement() {}

// Linux XP2 RVA 0x23ec9a0
static const GameEffects::ModifierObjectTypeId Improvement_TypeId = {0x1fac5e3a, 0xd778, 0x451a, {0xa7, 0xa2, 0x11, 0xea, 0x0c, 0x6e, 0x0e, 0x19}};

// Linux XP2 RVA 0x23ec9c0
std::string Improvement::GetTypeName() const {
    return "LOC_MODIFIER_OBJECT_IMPROVEMENT";
}

// Linux XP2 RVA 0x23eca00
std::string Improvement::GetName() const {
    const auto& definitions = GameCore::Definitions::GetImprovementDefinitions();
    const auto* definition = definitions.At(
        static_cast<unsigned>(m_Improvement.eImprovement));
    if (definition) return definition->GetName();
    return "Unknown Improvement";
}

GameEffects::ModifierObjectTypeId Improvement::GetTypeId() const {
    return Improvement_TypeId;
}

// Linux XP2 RVA 0x23eca80
IModifierObjectInterface* Improvement::QueryInterface(const ModifierObjectTypeId& type, bool report) {
    static const ModifierObjectInterfaceTypeId improvementId =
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
    if (!report) return nullptr;
    Logging::ObjectDoesNotSupportInterface(Improvement::ToString(), type);
    return nullptr;
}

// Linux XP2 RVA 0x23ecc60
std::string Improvement::ToString() const {
    std::stringstream text;
    text << "Improvement: " << static_cast<int>(m_Improvement.eImprovement) << ", PlotIndex: " << m_Improvement.PlotIndex
         << ", Owner: " << static_cast<int>(m_Improvement.ePlayerId);
    return text.str();
}

} // namespace GameEffects::Objects

// Linux XP2 RVA 0x23ecdf0
bool GameEffects::Objects::Improvement::IsTemporary() const { return false; }

namespace GameEffects::Objects {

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

// Linux XP2 RVA 0x23ecc10
const GameCore::City::Instance * Improvement::GetCity() const {
    const auto city = Improvement::GetCityComponentId();
    const auto* player = Improvement::GetPlayer();
    return player ? player->GetCities().Find(city.GetID()) : nullptr;
}

// Linux XP2 RVA 0x23ecf70
GameCore::Player::ComponentID Improvement::GetCityComponentId() const {
    return m_Improvement.CityId;
}

// Linux XP2 RVA 0x23ed000
const GameEffects::PlotReference Improvement::GetPlot() const {
    if (m_Improvement.PlotIndex != -1) {
        return const_cast<GameCore::Map::Plot::Instance*>(
            GameCore::Context::Globals::GetMap()->GetPlot(m_Improvement.PlotIndex));
    }
    return nullptr;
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

} // namespace GameEffects::Objects

// Linux XP2 RVA 0x23ed0b0
bool GameEffects::Objects::Improvement::IsFixedLocation() const {
    return true;
}

namespace GameEffects::Objects {

// Linux XP2 RVA 0x23ed0d0
GameCore::Player::Instance * Improvement::EditPlayer() {
    return GameCore::Context::Globals::GetPlayerManager().EditValidPlayer(Improvement::GetPlayerId());
}

// Linux XP2 RVA 0x23ecf90
const GameCore::Player::Instance * Improvement::GetPlayer() const {
    return GameCore::Context::Globals::GetPlayerManager().GetValidPlayer(Improvement::GetPlayerId());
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

// Linux XP2 RVA 0x23ed170
const GameCore::Player::List * Improvement::GetTeamPlayers() const {
    const auto id = Improvement::GetTeam();
    return id == GameCore::TeamTypes(-1) ? nullptr : GameCore::Context::Globals::GetPlayerManager().GetTeamPlayers(id);
}

// Linux XP2 RVA 0x23ed1b0
GameCore::Game::Instance * Improvement::EditGame() { return GameCore::Context::Globals::EditGame(); }

// Linux XP2 RVA 0x23ed1d0
const GameCore::Game::Instance * Improvement::GetGame() const { return GameCore::Context::Globals::GetGame(); }

} // namespace GameEffects::Objects

static unsigned int GameEffects_Improvement_CurrentVersion = 3;

namespace Serialization {

// Linux XP2 RVA 0x23ed1f0
OStream& operator<<(OStream& saveTo,
                    const std::shared_ptr<GameEffects::Objects::Improvement>& readFrom) {
    const auto* plot = readFrom->GameEffects::Objects::Improvement::GetPlot();
    const auto improvement = readFrom->GameEffects::Objects::Improvement::GetImprovement();
    saveTo << GameEffects_Improvement_CurrentVersion;
    saveTo << (plot ? plot->GetIndex() : -1);
    saveTo << improvement;
    saveTo << readFrom->GameEffects::Objects::Improvement::GetCityComponentId();
    saveTo << readFrom->GameEffects::Objects::Improvement::GetPlayerId();
    return saveTo;
}

// Linux XP2 RVA 0x23ed290
IStream& operator>>(IStream& loadFrom,
                    std::shared_ptr<GameEffects::Objects::Improvement>& writeTo) {
    unsigned int version = 0;
    loadFrom >> version;

    if (version >= 2) {
        int index = -1;
        GameCore::ImprovementTypes improvement = static_cast<GameCore::ImprovementTypes>(-1);
        GameCore::Player::CityID city;
        loadFrom >> index;
        loadFrom >> improvement;
        loadFrom >> city;
        GameCore::PlayerTypes owner = static_cast<GameCore::PlayerTypes>(-1);
        const GameCore::Map::Plot::Instance* plot = GameCore::Context::Globals::GetMap()->GetPlot(index);
        if (version >= 3) loadFrom >> owner;
        else if (plot) owner = plot->GetImprovementOwner();
        if (plot) {
            const GameEffects::ImprovementReference reference(city, plot, improvement, owner);
            writeTo = std::static_pointer_cast<GameEffects::Objects::Improvement>(
                GameEffects::MakeObject(reference));
        } else {
            writeTo.reset();
        }
        return loadFrom;
    }

    int x = 0;
    int y = 0;
    GameCore::ImprovementTypes improvement = static_cast<GameCore::ImprovementTypes>(-1);
    loadFrom >> x;
    loadFrom >> y;
    loadFrom >> improvement;
    const GameCore::Map::Plot::Instance* plot = GameCore::Context::Globals::GetMap()->GetPlot(x, y);
    if (plot) {
        const GameEffects::ImprovementReference reference(plot, improvement);
        writeTo = std::static_pointer_cast<GameEffects::Objects::Improvement>(
            GameEffects::MakeObject(reference));
    } else {
        writeTo.reset();
    }
    return loadFrom;
}

} // namespace Serialization
