#include "GameEffects/Requirements/PlotUnitCityHasAnyDistrict.hpp"
#include "GameEffects/IPlotInterface.hpp"
#include "GameEffects/TypeInfo.hpp"
#include "GameEffects/TypeInfoArgument.hpp"
#include "GameCore/Player/ComponentID.hpp"
#include "GameCore/Unit/Instance.hpp"
#include "GameEffects/IModifierObject.hpp"
#include "GameEffects/IUnitInterface.hpp"
#include "GameCore/Player/UnitID.hpp"

namespace GameEffects::Requirements {

// Linux XP2 RVA 0x23c84c0
// Linux XP2 RVA 0x23c85b0
PlotUnitCityHasAnyDistrict::~PlotUnitCityHasAnyDistrict() {
    m_OnUnitMovedEventHandle.Unsubscribe();
    m_OnDistrictConstructedHandle.Unsubscribe();
    m_OnDistrictDestroyedHandle.Unsubscribe();
    m_OnDistrictPillagedHandle.Unsubscribe();
    m_OnDistrictRepairedHandle.Unsubscribe();
}

// Linux XP2 RVA 0x23c8150
const char* PlotUnitCityHasAnyDistrict::GetTypeName() {
    return "REQUIREMENT_PLOT_UNIT_CITY_HAS_ANY_DISTRICT";
}

// Linux XP2 RVA 0x23c8160
void PlotUnitCityHasAnyDistrict::GetTypeInfo(GameEffects::TypeInfo& info) {
    info.Description("Test if a plot has any active district. NOTE: This requirement will eventually be removed as it is a duplicate of REQUIREMENT_PLOT_HAS_ANY_DISTRICT.");
    info.SubjectInterface<GameEffects::IPlotInterface>();
    info.Argument("MustBeFunctioning")
        .Description("Require that the district be functioning (not pillaged).")
        .ArgumentType("bool")
        .DefaultValue("true");
}

// Linux XP2 RVA 0x23c8680
void PlotUnitCityHasAnyDistrict::OnUnitMoved(
    GameCore::Unit::Instance * pUnit,
    const GameCore::PlotCoord &,
    const GameCore::PlotCoord &) {
    const auto* subject = GetSubject()->TryQueryInterface<IUnitInterface>();
    if (subject && subject->GetUnitComponentId() == pUnit->GetComponentID()) Invalidate();
}

} // namespace GameEffects::Requirements
