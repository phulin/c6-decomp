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
#include "GameCore/Game/Signals.hpp"
#include "GameCore/Message/Signal.inl"
#include "GameEffects/ArgumentProcessor.hpp"
#include "GameEffects/Instance.hpp"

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

// Linux XP2 RVA 0x23f4540
bool UnitPlotHasNationalPark::OnInitialize(const GameEffects::RequirementParameters& parameters) {
    GameEffects::ArgumentProcessor arguments(parameters);
    m_bSameOwner = arguments.GetBooleanValue("SameOwner", false);
    m_MinDistance = arguments.GetNumericValue("MinDistance", FixedPointT<8>(1)).AsInt();
    m_MaxDistance = arguments.GetNumericValue("MaxDistance", FixedPointT<8>(1)).AsInt();

    auto& signals = parameters.GameEffects.GetSignals();
    auto onNationalParkChanged = [this](GameCore::PlayerTypes player, GameCore::PlotCoord plot) {
        OnNationalParkBuiltOrDestroyed(player, plot);
    };
    m_NationalParkConstructedEventHandle = signals.OnNationalParkConstructed.Subscribe(
        // Linux XP2 RVA 0x241ac60
        onNationalParkChanged);
    m_NationalParkDestroyedEventHandle = signals.OnNationalParkDestroyed.Subscribe(onNationalParkChanged);
    m_OnUnitMovedEventHandle = signals.OnUnitMoved.Subscribe(
        // Linux XP2 RVA 0x241ad60
        [this](GameCore::Unit::Instance* unit, const GameCore::PlotCoord& from,
               const GameCore::PlotCoord& to) {
            OnUnitMoved(unit, from, to);
        });
    return true;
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
    const auto* context = GetContext()->TryQueryInterface<IUnitInterface>();
    if (context && context->GetUnitComponentId() == pUnit->GetComponentID()) Invalidate();
    const auto* subject = GetSubject()->TryQueryInterface<IUnitInterface>();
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
            const int distance = map->GetPlotDistance(plot->GetLocation(), center->GetLocation());
            if (distance < minimum || distance > maximum) return;
            if (!sameOwner) found = true;
            if (sameOwner && plot->GetOwner() == unit->GetOwner()) found = true;
        });
    return found ? RequirementState::Met : RequirementState::NotMet;
}

} // namespace GameEffects::Requirements
