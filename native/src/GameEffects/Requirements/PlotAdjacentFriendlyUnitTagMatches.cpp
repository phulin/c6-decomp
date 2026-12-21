#include "GameEffects/Requirements/PlotAdjacentFriendlyUnitTagMatches.hpp"
#include "GameEffects/IPlotInterface.hpp"
#include "GameEffects/TypeInfo.hpp"
#include "GameEffects/TypeInfoArgument.hpp"
#include "GameEffects/IModifierObject.hpp"
#include "GameCore/Context/Globals.hpp"
#include "GameCore/Map/Instance.hpp"
#include "GameCore/Map/Plot/Instance.hpp"
#include "GameCore/Map/UnitContainer.hpp"
#include "GameCore/Unit/CManager.hpp"
#include "GameCore/Unit/Instance.hpp"
#include "GameCore/Player/ComponentID.hpp"
#include "GameCore/Player/Instance.hpp"
#include "GameCore/DirectionTypes.hpp"
#include "Types/Vector.inl"
#include "GameEffects/IPlayerInterface.hpp"
#include "GameCore/PlotCoord.hpp"

namespace GameEffects::Requirements {

// Linux XP2 RVA 0x238a860
// Linux XP2 RVA 0x238a8d0
PlotAdjacentFriendlyUnitTagMatches::~PlotAdjacentFriendlyUnitTagMatches() {
    m_OnUnitMovedEventHandle.Unsubscribe();
}

// Linux XP2 RVA 0x238a530
const char* PlotAdjacentFriendlyUnitTagMatches::GetTypeName() {
    return "REQUIREMENT_PLOT_ADJACENT_FRIENDLY_UNIT_TAG_MATCHES";
}

// Linux XP2 RVA 0x238a540
void PlotAdjacentFriendlyUnitTagMatches::GetTypeInfo(GameEffects::TypeInfo& info) {
    info.Description("Determine if a unit adjacent to the subject's plot matches the provided unit type or replacements.");
    info.SubjectInterface<GameEffects::IPlotInterface>();
    info.Argument("Tag")
        .Description("The tag to match against.")
        .ArgumentType("text")
        .IsRequired();
    info.Argument("IncludeCenter")
        .Description("Whether or not to include the center hex.")
        .ArgumentType("bool")
        .DefaultValue("true");
}

// Linux XP2 RVA 0x238a8f0
RequirementState PlotAdjacentFriendlyUnitTagMatches::Test() {
    const auto& context = GetContext();
    const auto* plot = context->QueryInterface<IPlotInterface>();
    const auto* player = context->QueryInterface<IPlayerInterface>();
    if (plot) {
        if (player) {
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
                                if (id->IsValid()) {
                                    const auto* unit = GameCore::Unit::CManager::GetUnit(*id);
                                    if (unit) {
                                        if (unit->GetOwner() != GameCore::PlayerTypes::NO_PLAYER) {
                                            if (m_ValidUnitTypes[static_cast<int>(unit->GetType())]) {
                                                if (IsFriendlyUnit(observer, GameCore::Context::Globals::GetPlayer(unit->GetOwner())))
                                                    return RequirementState::Met;
                                            }
                                        }
                                    }
                                }
                            }
                        }
                    }
                    for (int direction = 0; direction < 6; ++direction) {
                        const auto* adjacent = map->GetAdjacentPlot(center, static_cast<GameCore::DirectionTypes>(direction));
                        if (adjacent) {
                            for (int layer = 0; layer < layers; ++layer) {
                                const auto& ids = units.GetUnitsByIndex(adjacent->GetLocation(), layer);
                                for (auto id = ids.begin(); id != ids.end(); ++id) {
                                    if (id->IsValid()) {
                                        const auto* unit = GameCore::Unit::CManager::GetUnit(*id);
                                        if (unit) {
                                            if (unit->GetOwner() != GameCore::PlayerTypes::NO_PLAYER) {
                                                if (m_ValidUnitTypes[static_cast<int>(unit->GetType())]) {
                                                    if (IsFriendlyUnit(observer, GameCore::Context::Globals::GetPlayer(unit->GetOwner())))
                                                        return RequirementState::Met;
                                                }
                                            }
                                        }
                                    }
                                }
                            }
                        }
                    }
                }
            }
        }
    }
    return RequirementState::NotMet;
}

} // namespace GameEffects::Requirements
