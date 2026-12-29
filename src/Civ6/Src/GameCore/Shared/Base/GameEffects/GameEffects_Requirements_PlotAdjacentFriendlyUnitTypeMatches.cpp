#include "Civ6/Src/GameCore/Shared/Base/GameEffects/GameEffects_Requirements_PlotAdjacentFriendlyUnitTypeMatches.h"
#include "Civ6/Src/GameCore/Core/Common/Context_Globals.h"
#include "Reconstruction/inc/GameCore/Definitions/GetUnitDefinitions.hpp"
#include "Civ6/Src/GameCore/XP2/Common/Game_Signals.h"
#include "Civ6/Src/GameCore/Shared/Signals.parts/Signal.inl"
#include "Civ6/Src/GameCore/XP2/Common/GameEffects/GameEffects_Interfaces_Objects.h"
#include "Civ6/Src/GameCore/Core/Common/GameEffects/GameEffects_TypeInfo.h"
#include "Civ6/Src/GameCore/Core/Common/GameEffects/GameEffects_Interfaces_ModifierObject.h"
#include "Civ6/Src/GameCore/Core/Common/Map_Instance.h"
#include "Civ6/Src/GameCore/Core/Common/Plot_Instance.h"
#include "Civ6/Src/GameCore/Core/Common/Map_UnitContainer.parts/UnitContainer.inl"
#include "Civ6/Src/GameCore/Core/Common/Unit_CManager.h"
#include "Civ6/Src/GameCore/XP2/Common/Unit_Instance.h"
#include "Civ6/Src/GameCore/Interfaces/GameCore_PlayerComponentID.h"
#include "Civ6/Src/GameCore/XP2/Common/Player_Diplomacy.h"
#include "Civ6/Src/GameCore/XP2/Common/Player_Influence.h"
#include "Civ6/Src/GameCore/XP2/Common/Player_Instance.h"
#include "Civ6/Src/GameCore/XP2/Common/Player_Units.h"
#include "Civ6/Src/GameCore/Interfaces/GameCoreTypes.h"
#include "CivTech/Libs/Types/Types_Vector.parts/Vector.inl"
#include "Civ6/Src/GameCore/Core/Common/GameEffects/GameEffects_ArgumentProcessing.h"
#include "Civ6/Src/GameCore/Core/Common/GameEffects/GameEffects_Instance.h"
#include "Civ6/Src/GameCore/Core/Common/GameEffects/GameEffects_Interfaces.h"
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

#include "Civ6/Src/GameCore/Core/Common/GameEffects/GameEffects_Interfaces_Factories.h"
#include "Civ6/Src/GameCore/Core/Common/GameEffects/GameEffects_Registry.parts/AutoRegister.inl"
#include "Civ6/Src/GameCore/Core/Common/GameEffects/GameEffects_Factories_SimpleRequirementFactory.parts/RequirementFactory.inl"
namespace {
GameEffects::AutoRegister<GameEffects::IRequirementFactory, GameEffects::Factories::RequirementFactory<GameEffects::Requirements::PlotAdjacentFriendlyUnitTypeMatches>> autoregPlotAdjacentFriendlyUnitTypeMatches;
}
