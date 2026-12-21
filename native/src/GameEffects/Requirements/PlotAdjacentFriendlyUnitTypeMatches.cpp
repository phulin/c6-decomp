#include "GameEffects/Requirements/PlotAdjacentFriendlyUnitTypeMatches.hpp"
#include "GameEffects/IPlotInterface.hpp"
#include "GameEffects/TypeInfo.hpp"
#include "GameEffects/TypeInfoArgument.hpp"
#include "GameEffects/IModifierObject.hpp"
#include "GameCore/Context/Globals.hpp"
#include "GameCore/Map/Instance.hpp"
#include "GameCore/Map/Plot/Instance.hpp"
#include "GameCore/Map/UnitContainer.inl"
#include "GameCore/Unit/CManager.hpp"
#include "GameCore/Unit/Instance.hpp"
#include "GameCore/Player/ComponentID.hpp"
#include "GameCore/Player/Instance.hpp"
#include "GameCore/DirectionTypes.hpp"
#include "Types/Vector.inl"
#include "GameEffects/IPlayerInterface.hpp"
#include "GameCore/PlotCoord.hpp"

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
        .ArgumentType("database")
        .DatabaseKind("KIND_UNIT")
        .IsRequired();
    info.Argument("IncludeCenter")
        .Description("Whether or not to include the center hex.")
        .ArgumentType("bool")
        .DefaultValue("false");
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

} // namespace GameEffects::Requirements
