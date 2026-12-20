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
    const auto* context = GetContext()->TryQueryInterface<IUnitInterface>();
    if (context && context->GetUnitComponentId() == pUnit->GetComponentID()) Invalidate();
    const auto* subject = GetSubject()->TryQueryInterface<IUnitInterface>();
    if (subject && subject->GetUnitComponentId() == pUnit->GetComponentID()) Invalidate();
}

} // namespace GameEffects::Requirements
