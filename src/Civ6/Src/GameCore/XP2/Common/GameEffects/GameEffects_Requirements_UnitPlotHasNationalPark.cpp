#include "Civ6/Src/GameCore/XP2/Common/GameEffects/GameEffects_Requirements_UnitPlotHasNationalPark.h"
#include "Civ6/Src/GameCore/XP2/Common/City_Instance.h"
#include "Civ6/Src/GameCore/Core/Common/Context_Globals.h"
#include "Civ6/Src/GameCore/XP2/Common/Game_NationalParks.h"
#include "Civ6/Src/GameCore/Core/Common/Plot_Instance.h"
#include "Civ6/Src/GameCore/XP2/Common/MapGen/Terrain_Builder.h"
#include "Civ6/Src/GameCore/Interfaces/GameCoreTypes.h"
#include "Civ6/Src/GameCore/XP2/Common/Unit_Instance.h"
#include "Civ6/Src/GameCore/XP2/Common/Unit_RockBand.h"
#include "Civ6/Src/GameCore/Core/Common/GameEffects/GameEffects_Interfaces.h"
#include "Civ6/Src/GameCore/Core/Common/GameEffects/GameEffects_TypeInfo.h"
#include "Civ6/Src/GameCore/Interfaces/GameCore_PlayerComponentID.h"
#include "Civ6/Src/GameCore/Core/Common/GameEffects/GameEffects_Interfaces_ModifierObject.h"
#include "Civ6/Src/GameCore/XP2/Common/GameEffects/GameEffects_Interfaces_Objects.h"
#include "Civ6/Src/GameCore/Core/Common/Map_Instance.h"
#include "Civ6/Src/GameCore/XP2/Common/Game_Signals.h"
#include "Civ6/Src/GameCore/Shared/Signals.parts/Signal.inl"
#include "Civ6/Src/GameCore/Core/Common/GameEffects/GameEffects_ArgumentProcessing.h"
#include "Civ6/Src/GameCore/Core/Common/GameEffects/GameEffects_Instance.h"
#include "au/GameEffects/Requirements/UnitPlotHasNationalPark.cpp.h"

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

    auto onNationalParkChanged = [this](GameCore::PlayerTypes player, GameCore::PlotCoord plot) {
        OnNationalParkBuiltOrDestroyed(player, plot);
    };
    auto& signals = parameters.GameEffects.GetSignals();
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
    auto* ownerUnitInterface = context->TryQueryInterface<IUnitInterface>();
    bool bHasNationalpark = false;

    if (ownerUnitInterface != nullptr) {
        auto* ownerPlotIFace = context->QueryInterface<IPlotInterface>();
        // XP2 queries the owner's location but centers the search on the unit.
        auto ownerLocation = ownerPlotIFace->GetPlotLocation();
        (void)ownerLocation;
        const auto* pkUnit = ownerUnitInterface->GetUnit();
        const auto* map = GameCore::Context::Globals::GetMap();
        const auto* pkPlot = map->GetPlot(pkUnit->GetLocation());
        if (pkPlot != nullptr) {
            if (GameCore::Context::Globals::GetGame() != nullptr) {
                // Linux XP2 RVA 0x241ae60
                auto checkNeighborFcn = [
                    &bHasNationalpark, minimum = m_MinDistance, maximum = m_MaxDistance,
                    map, pkUnit, pkPlot, sameOwner = m_bSameOwner
                ](const GameCore::Map::Plot::Instance* plot) {
                    if (!GameCore::Game::NationalParks::Get().IsNationalPark(plot->GetLocation())) return;
                    const int distance = map->GetPlotDistance(plot->GetLocation(), pkPlot->GetLocation());
                    if (distance < minimum || distance > maximum) return;
                    if (!sameOwner) bHasNationalpark = true;
                    if (sameOwner && plot->GetOwner() == pkUnit->GetOwner()) bHasNationalpark = true;
                };
                map->IterateNeighbors(pkPlot, static_cast<unsigned>(m_MaxDistance), checkNeighborFcn);
                if (bHasNationalpark == true) return RequirementState::Met;
            }
        }
    }
    return RequirementState::NotMet;
}

} // namespace GameEffects::Requirements

#include "Civ6/Src/GameCore/Core/Common/GameEffects/GameEffects_Interfaces_Factories.h"
#include "Civ6/Src/GameCore/Core/Common/GameEffects/GameEffects_Registry.parts/AutoRegister.inl"
#include "Civ6/Src/GameCore/Core/Common/GameEffects/GameEffects_Factories_SimpleRequirementFactory.parts/RequirementFactory.inl"
namespace {
GameEffects::AutoRegister<GameEffects::IRequirementFactory, GameEffects::Factories::RequirementFactory<GameEffects::Requirements::UnitPlotHasNationalPark>> autoregUnitPlotHasNationalPark;
}
