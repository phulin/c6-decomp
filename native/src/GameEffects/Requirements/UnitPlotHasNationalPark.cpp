#include "GameEffects/Requirements/UnitPlotHasNationalPark.hpp"
#include "GameCore/City/Instance.hpp"
#include "GameCore/Context/Globals.hpp"
#include "GameCore/Game/NationalParks.hpp"
#include "GameCore/Map/Plot/Instance.hpp"
#include "GameCore/Map/Terrain/Builder.hpp"
#include "GameCore/PlotCoord.hpp"
#include "GameCore/Unit/Instance.hpp"
#include "GameCore/Unit/RockBand.hpp"
#include "GameEffects/RequirementParameters.hpp"
#include "GameEffects/TypeInfo.hpp"
#include "GameEffects/TypeInfoArgument.hpp"
#include "GameCore/Player/ComponentID.hpp"
#include "GameEffects/IModifierObject.hpp"
#include "GameEffects/IUnitInterface.hpp"
#include "GameCore/Player/UnitID.hpp"
#include "GameEffects/IPlotInterface.hpp"
#include "GameCore/Map/Instance.hpp"

namespace GameEffects::Requirements {

// Linux XP2 RVA 0x23f4530
void UnitPlotHasNationalPark::GetTypeInfo(GameEffects::TypeInfo &) {}

// Linux XP2 RVA 0x23f47f0
// Linux XP2 RVA 0x23f48a0
UnitPlotHasNationalPark::~UnitPlotHasNationalPark() {
    m_NationalParkConstructedEventHandle.Unsubscribe();
    m_NationalParkDestroyedEventHandle.Unsubscribe();
    m_OnUnitMovedEventHandle.Unsubscribe();
}

// Linux XP2 RVA 0x23f4520
const char* UnitPlotHasNationalPark::GetTypeName() {
    return "REQUIREMENT_UNIT_PLOT_HAS_NATIONAL_PARK";
}

// Linux XP2 RVA 0x23f4a60
void UnitPlotHasNationalPark::OnNationalParkBuiltOrDestroyed(GameCore::PlayerTypes, GameCore::PlotCoord) {
    Invalidate();
}

// Linux XP2 RVA 0x23f4a70
void UnitPlotHasNationalPark::OnUnitMoved(
    GameCore::Unit::Instance * pUnit,
    const GameCore::PlotCoord &,
    const GameCore::PlotCoord &) {
    const auto* context = SimpleRequirement::GetContext()->TryQueryInterface<IUnitInterface>();
    if (context && context->GetUnitComponentId() == pUnit->GetComponentID()) Invalidate();
    const auto* subject = SimpleRequirement::GetSubject()->TryQueryInterface<IUnitInterface>();
    if (subject && subject->GetUnitComponentId() == pUnit->GetComponentID()) Invalidate();
}

// Linux XP2 RVA 0x23f48c0
RequirementState UnitPlotHasNationalPark::Test() {
    const auto& context = GetContext();
    const auto* view = context->TryQueryInterface<IUnitInterface>();
    bool found = false;
    if (!view) return RequirementState::NotMet;
    context->QueryInterface<IPlotInterface>()->GetPlotLocation();
    const auto* unit = view->GetUnit();
    const auto* map = GameCore::Context::Globals::GetMap();
    const auto* center = map->GetPlot(unit->GetLocation());
    if (!center || !GameCore::Context::Globals::GetGame()) return RequirementState::NotMet;

    const int minimum = m_MinDistance;
    const int maximum = m_MaxDistance;
    const bool sameOwner = m_bSameOwner;
    map->IterateNeighbors(center, static_cast<unsigned>(maximum),
        // Linux XP2 RVA 0x241ae60
        [&found, minimum, maximum, map, unit, center, sameOwner](const GameCore::Map::Plot::Instance* plot) {
            if (!GameCore::Game::NationalParks::Get().IsNationalPark(plot->GetLocation())) return;
            const auto location = plot->GetLocation();
            const int distance = map->GetPlotDistance(location, center->GetLocation());
            if (distance < minimum || distance > maximum) return;
            if (!sameOwner || plot->GetOwner() == unit->GetOwner()) found = true;
        });
    return found ? RequirementState::Met : RequirementState::NotMet;
}

} // namespace GameEffects::Requirements
