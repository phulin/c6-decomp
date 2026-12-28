#include "GameEffects/Requirements/PlotAdjacentFriendlyUnitTypeMatches.hpp"
#include "GameCore/Context/Globals.hpp"
#include "GameCore/Definitions/GetUnitDefinitions.hpp"
#include "GameCore/Game/Signals.hpp"
#include "GameCore/Message/Signal.inl"
#include "GameEffects/IPlotInterface.hpp"
#include "GameEffects/TypeInfo.hpp"
#include "GameEffects/TypeInfoArgument.hpp"
#include "GameEffects/IModifierObject.hpp"
#include "GameCore/Map/Instance.hpp"
#include "GameCore/Map/Plot/Instance.hpp"
#include "GameCore/Map/UnitContainer.inl"
#include "GameCore/Unit/CManager.hpp"
#include "GameCore/Unit/Instance.hpp"
#include "GameCore/Player/ComponentID.hpp"
#include "GameCore/Player/Diplomacy.hpp"
#include "GameCore/Player/Influence.hpp"
#include "GameCore/Player/Instance.hpp"
#include "GameCore/Player/UnitID.hpp"
#include "GameCore/Player/Units.hpp"
#include "GameCore/DirectionTypes.hpp"
#include "Types/Vector.inl"
#include "GameEffects/ArgumentProcessor.hpp"
#include "GameEffects/Instance.hpp"
#include "GameEffects/IPlayerInterface.hpp"
#include "GameEffects/IUnitInterface.hpp"
#include "GameEffects/RequirementParameters.hpp"
#include "GameCore/PlotCoord.hpp"
#include "au/GameEffects/Requirements/PlotAdjacentFriendlyUnitTypeMatches.cpp.h"

namespace GameEffects::Requirements {

// Linux XP2 RVA 0x238b030
// Linux XP2 RVA 0x238b090
PlotAdjacentFriendlyUnitTypeMatches::~PlotAdjacentFriendlyUnitTypeMatches() {
    m_OnUnitMovedEventHandle.Unsubscribe();
}

// Linux XP2 RVA 0x238ae10
const char* PlotAdjacentFriendlyUnitTypeMatches::GetTypeName() {
    return "REQUIREMENT_PLOT_ADJACENT_FRIENDLY_UNIT_TYPE_MATCHES";
}

// Linux XP2 RVA 0x238ae20
void PlotAdjacentFriendlyUnitTypeMatches::GetTypeInfo(GameEffects::TypeInfo& info) {
    info.Description("Determine if a unit adjacent to the subject's plot matches the provided unit type or replacements.");
    info.SubjectInterface<GameEffects::IPlotInterface>();
    info.Argument("UnitType")
        .Description("The unit type to match against.  Includes replacement types but not base types.")
        .ArgumentType(::GameEffects::ArgumentTypes::DATABASE)
        .DatabaseKind("KIND_UNIT")
        .IsRequired();
    info.Argument("IncludeCenter")
        .Description("Whether or not to include the center hex.")
        .ArgumentType("bool")
        .DefaultValue("false");
}

// Linux XP2 RVA 0x238aec0
bool PlotAdjacentFriendlyUnitTypeMatches::OnInitialize(const RequirementParameters& parameters) {
    ArgumentProcessor args(parameters);
    m_eUnitType = GameCore::UnitTypes(
        args.GetDefinitionIndex("UnitType", GameCore::Definitions::GetUnitDefinitions(), UINT32_MAX));
    m_bIncludeCenter = args.GetBooleanValue("IncludeCenter", false);

    auto* subjectPlotIFace = GetSubject()->QueryInterface<IPlotInterface>();
    if (m_eUnitType != GameCore::UnitTypes::NO_UNIT && subjectPlotIFace) {
        if (!subjectPlotIFace->IsFixedLocation()) {
            auto listener =
                // Linux XP2 RVA 0x2405940
                [this](GameCore::Unit::Instance* pUnit, const GameCore::PlotCoord& from,
                       const GameCore::PlotCoord& to) {
                    OnUnitMoved(pUnit, from, to);
                };
            auto& e = parameters.GameEffects.GetSignals().OnUnitMoved;
            m_OnUnitMovedEventHandle = e.Subscribe(listener);
        }
        return true;
    }
    return false;
}

// Linux XP2 RVA 0x238b0b0
RequirementState PlotAdjacentFriendlyUnitTypeMatches::Test() {
    const auto* plot = GetSubject()->QueryInterface<IPlotInterface>();
    const auto* player = CascadeQueryInterface<IPlayerInterface>();
    if (plot && player) {
        const auto center = plot->GetPlotLocation();
        if (center.IsValid()) {
            const auto observer = player->GetPlayerId();
            const auto* map = GameCore::Context::Globals::GetMap();
            if (map) {
                const auto& units = map->GetUnits();
                const int layers = units.GetLayerCount();

                if (m_bIncludeCenter) {
                    for (int layer = 0; layer < layers; ++layer) {
                        const auto& ids = units.GetUnitsByIndex(center, layer);
                        for (auto id = ids.begin(); id != ids.end(); ++id) {
                            if (!id->IsValid()) continue;
                            const auto* unit = GameCore::Unit::CManager::GetUnit(*id);
                            if (unit && TestUnit(observer, unit))
                                return RequirementState::Met;
                        }
                    }
                }

                for (int direction = 0; direction < 6; ++direction) {
                    const auto* adjacent = map->GetAdjacentPlot(
                        center, static_cast<GameCore::DirectionTypes>(direction));
                    if (!adjacent) continue;
                    for (int layer = 0; layer < layers; ++layer) {
                        const auto& ids = units.GetUnitsByIndex(adjacent->GetLocation(), layer);
                        for (auto id = ids.begin(); id != ids.end(); ++id) {
                            if (!id->IsValid()) continue;
                            const auto* unit = GameCore::Unit::CManager::GetUnit(*id);
                            if (unit && TestUnit(observer, unit))
                                return RequirementState::Met;
                        }
                    }
                }
            }
        }
    }
    return RequirementState::NotMet;
}

// Linux XP2 RVA 0x238b300
bool PlotAdjacentFriendlyUnitTypeMatches::TestUnit(
        GameCore::PlayerTypes observer, const GameCore::Unit::Instance* pUnit) const {
    const auto& owner = GameCore::Context::Globals::GetPlayer(pUnit->GetOwner());
    if (pUnit->GetOwner() == GameCore::PlayerTypes::NO_PLAYER) return false;

    const auto type = pUnit->GetType();
    if (type == m_eUnitType || pUnit->GetType() == owner.GetUnits().GetBuildUnit(m_eUnitType)) {
        if (IsFriendlyUnit(observer, GameCore::Context::Globals::GetPlayer(pUnit->GetOwner()))) return true;
    }
    return false;
}

// Linux XP2 RVA 0x238b3a0
void PlotAdjacentFriendlyUnitTypeMatches::OnUnitMoved(
        GameCore::Unit::Instance* pUnit,
        const GameCore::PlotCoord& from,
        const GameCore::PlotCoord& to) {
    const auto* unit = CascadeQueryInterface<IUnitInterface>();
    if (unit && unit->GetUnitComponentId() == pUnit->GetComponentID()) {
        Invalidate();
        return;
    }

    const auto* plot = GetSubject()->QueryInterface<IPlotInterface>();
    const auto* player = CascadeQueryInterface<IPlayerInterface>();
    if (!plot || !player || !TestUnit(player->GetPlayerId(), pUnit)) return;

    const GameCore::PlotCoord destination(to);
    const auto center = plot->GetPlotLocation();
    if (!center.IsValid() || !destination.IsValid()) return;
    if (destination == center) {
        SetState(RequirementState::Met, true);
        return;
    }

    const auto* map = GameCore::Context::Globals::GetMap();
    bool fromAdjacent = false;
    for (int direction = 0; direction < 6; ++direction) {
        const auto adjacent = map->GetAdjacentPlotLocation(
            center, static_cast<GameCore::DirectionTypes>(direction));
        if (from == adjacent) fromAdjacent = true;
        if (adjacent == destination) {
            SetState(RequirementState::Met, true);
            return;
        }
    }
    if (fromAdjacent) {
        Invalidate();
        return;
    }
    if (from == center) Invalidate();
}

// Linux XP2 RVA 0x238b540
bool PlotAdjacentFriendlyUnitTypeMatches::IsFriendlyUnit(
        GameCore::PlayerTypes observer, const GameCore::Player::Instance& other) const {
    if (other.GetID() == observer) return true;
    if (other.GetInfluence().GetSuzerain() == observer) return true;
    return other.GetDiplomacy().HasAllied(observer);
}

} // namespace GameEffects::Requirements

#include "GameEffects/IRequirementFactory.hpp"
#include "GameEffects/AutoRegister.inl"
#include "GameEffects/Factories/RequirementFactory.inl"
#include "GameEffects/Requirements/PlotAdjacentFriendlyUnitTypeMatches.hpp"
namespace {
GameEffects::AutoRegister<GameEffects::IRequirementFactory, GameEffects::Factories::RequirementFactory<GameEffects::Requirements::PlotAdjacentFriendlyUnitTypeMatches>> autoregPlotAdjacentFriendlyUnitTypeMatches;
}
