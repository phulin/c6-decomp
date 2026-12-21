#include "GameEffects/Requirements/PlotUnitTypeMatches.hpp"
#include "GameCore/AI/ValueManager.hpp"
#include "GameCore/City/Instance.hpp"
#include "GameCore/Context/Globals.hpp"
#include "GameCore/Definition/District.hpp"
#include "GameCore/Map/Instance.hpp"
#include "GameCore/Map/Terrain/Builder.hpp"
#include "GameCore/PlotCoord.hpp"
#include "GameCore/Tag/Repository.hpp"
#include "GameCore/Unit/Instance.hpp"
#include "GameCore/Unit/Manager.hpp"
#include "GameCore/Unit/Operations/Fortify.hpp"
#include "GameCore/Unit/Upgrade/Manager.hpp"
#include "GameEffects/ArgumentProcessor.hpp"
#include "GameEffects/Instance.hpp"
#include "GameEffects/RequirementParameters.hpp"
#include "GameEffects/RequirementSystem.hpp"
#include "GameEffects/TypeInfo.hpp"
#include "GameEffects/TypeInfoArgument.hpp"
#include "GameEffects/IModifierObject.hpp"
#include "GameEffects/IPlotInterface.hpp"
#include "GameCore/Map/Plot/Instance.hpp"
#include "GameCore/Map/UnitContainer.inl"
#include "GameCore/Unit/CManager.hpp"
#include "GameCore/Player/ComponentID.hpp"
#include "GameCore/Player/Instance.hpp"
#include "GameCore/DirectionTypes.hpp"
#include "Types/Vector.inl"
#include "GameEffects/IUnitInterface.hpp"
#include "GameCore/Player/Units.hpp"

namespace GameEffects::Requirements {

// Linux XP2 RVA 0x2390460
void PlotUnitTypeMatches::GetTypeInfo(GameEffects::TypeInfo &) {}

// Linux XP2 RVA 0x2390600
// Linux XP2 RVA 0x2390660
PlotUnitTypeMatches::~PlotUnitTypeMatches() {
    m_OnUnitMovedEventHandle.Unsubscribe();
}

// Linux XP2 RVA 0x2390450
const char* PlotUnitTypeMatches::GetTypeName() {
    return "REQUIREMENT_PLOT_UNIT_TYPE_MATCHES";
}

// Linux XP2 RVA 0x2390680
RequirementState PlotUnitTypeMatches::Test() {
    const auto& context = GetContext();
    if (!context->QueryInterface<IPlotInterface>()) return RequirementState::NotMet;
    const auto* view = context->TryQueryInterface<IUnitInterface>();
    if (!view) return RequirementState::NotMet;
    const auto* unit = view->GetUnit();
    const auto* map = GameCore::Context::Globals::GetMap();
    const auto* plot = map->GetPlot(unit->GetLocation());
    if (!plot) return RequirementState::NotMet;
    const auto& units = GameCore::Context::Globals::GetMap()->GetUnits();
    const auto& ids = units.GetUnits(plot->GetLocation(), static_cast<unsigned>(m_iLayerIndex));
    for (auto id = ids.begin(); id != ids.end(); ++id) {
        if (!id->IsValid()) continue;
        const auto* candidate = GameCore::Unit::CManager::GetUnit(*id);
        if (!candidate) continue;
        const auto& owner = GameCore::Context::Globals::GetPlayer(candidate->GetOwner());
        const auto type = candidate->GetType();
        if (type == owner.GetUnits().GetBuildUnit(m_eUnitType)) return RequirementState::Met;
    }
    return RequirementState::NotMet;
}

} // namespace GameEffects::Requirements
