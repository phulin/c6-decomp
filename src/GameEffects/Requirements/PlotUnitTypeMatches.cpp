#include "GameEffects/Requirements/PlotUnitTypeMatches.hpp"
#include "c6elems.hpp"
#include "GameCore/Game/Signals.hpp"
#include "GameCore/AI/ValueManager.hpp"
#include "GameCore/City/Instance.hpp"
#include "GameCore/Context/Globals.hpp"
#include "GameCore/Definition/District.hpp"
#include "GameCore/Definitions/GetUnitDefinitions.hpp"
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
#include "GameCore/Player/UnitID.hpp"
#include "GameCore/DirectionTypes.hpp"
#include "Types/Vector.inl"
#include "GameEffects/IUnitInterface.hpp"
#include "GameCore/Player/Units.hpp"
#include "FixedPointT.inl"
#include "au/GameEffects/Requirements/PlotUnitTypeMatches.cpp.h"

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

// Linux XP2 RVA 0x2390470
bool PlotUnitTypeMatches::OnInitialize(const RequirementParameters& parameters) {
    ArgumentProcessor args(parameters);
    m_eUnitType = GameCore::UnitTypes(
        args.GetDefinitionIndex("UnitType", GameCore::Definitions::GetUnitDefinitions(), UINT32_MAX));
    m_iLayerIndex = args.GetNumericValue("LayerIndex", FixedPointT<8>(0)).AsInt();

    const auto& subject = GetSubject();
    const auto* plot = subject->QueryInterface<IPlotInterface>();
    const auto* unit = plot ? subject->TryQueryInterface<IUnitInterface>() : nullptr;
    if (unit) {
        auto& signals = parameters.GameEffects.GetSignals();
        m_OnUnitMovedEventHandle = signals.OnUnitMoved.Subscribe(
            // Linux XP2 RVA 0x2407900
            [this](GameCore::Unit::Instance* pUnit, const GameCore::PlotCoord& from,
                   const GameCore::PlotCoord& to) {
                OnUnitMoved(pUnit, from, to);
            });
    }
    return true;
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

// Linux XP2 RVA 0x23907c0
void PlotUnitTypeMatches::OnUnitMoved(
    GameCore::Unit::Instance* pUnit,
    const GameCore::PlotCoord&,
    const GameCore::PlotCoord&) {
    const auto* context = GetContext()->TryQueryInterface<IUnitInterface>();
    if (context && context->GetUnitComponentId() == pUnit->GetComponentID()) Invalidate();
}

} // namespace GameEffects::Requirements

#include "GameEffects/IRequirementFactory.hpp"
#include "GameEffects/AutoRegister.inl"
#include "GameEffects/Factories/RequirementFactory.inl"
#include "GameEffects/Requirements/PlotUnitTypeMatches.hpp"
namespace {
GameEffects::AutoRegister<GameEffects::IRequirementFactory, GameEffects::Factories::RequirementFactory<GameEffects::Requirements::PlotUnitTypeMatches>> autoregPlotUnitTypeMatches;
}
