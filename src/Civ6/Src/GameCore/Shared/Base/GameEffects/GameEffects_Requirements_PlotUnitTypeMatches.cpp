#include "Civ6/Src/GameCore/Shared/Base/GameEffects/GameEffects_Requirements_PlotUnitTypeMatches.h"
#include "Reconstruction/inc/c6elems.hpp"
#include "Civ6/Src/GameCore/XP2/Common/Game_Signals.h"
#include "Civ6/Src/GameCore/XP2/Common/AI/Value_Manager.h"
#include "Civ6/Src/GameCore/XP2/Common/City_Instance.h"
#include "Civ6/Src/GameCore/Core/Common/Context_Globals.h"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_District.h"
#include "Reconstruction/inc/GameCore/Definitions/GetUnitDefinitions.hpp"
#include "Civ6/Src/GameCore/Core/Common/Map_Instance.h"
#include "Civ6/Src/GameCore/XP2/Common/MapGen/Terrain_Builder.h"
#include "Civ6/Src/GameCore/Interfaces/GameCoreTypes.h"
#include "Civ6/Src/GameCore/Shared/Tag_Repository.h"
#include "Civ6/Src/GameCore/XP2/Common/Unit_Instance.h"
#include "Civ6/Src/GameCore/Shared/Base/Unit_Manager.h"
#include "Civ6/Src/GameCore/Shared/Base/UnitOperations/Unit_Operations_Fortify.h"
#include "Civ6/Src/GameCore/XP2/Common/Unit_Upgrade_Manager.h"
#include "Civ6/Src/GameCore/Core/Common/GameEffects/GameEffects_ArgumentProcessing.h"
#include "Civ6/Src/GameCore/Core/Common/GameEffects/GameEffects_Instance.h"
#include "Civ6/Src/GameCore/Core/Common/GameEffects/GameEffects_Interfaces.h"
#include "Civ6/Src/GameCore/Core/Common/GameEffects/GameEffects_RequirementSystem.h"
#include "Civ6/Src/GameCore/Core/Common/GameEffects/GameEffects_TypeInfo.h"
#include "Civ6/Src/GameCore/Core/Common/GameEffects/GameEffects_Interfaces_ModifierObject.h"
#include "Civ6/Src/GameCore/XP2/Common/GameEffects/GameEffects_Interfaces_Objects.h"
#include "Civ6/Src/GameCore/Core/Common/Plot_Instance.h"
#include "Civ6/Src/GameCore/Core/Common/Map_UnitContainer.parts/UnitContainer.inl"
#include "Civ6/Src/GameCore/Core/Common/Unit_CManager.h"
#include "Civ6/Src/GameCore/Interfaces/GameCore_PlayerComponentID.h"
#include "Civ6/Src/GameCore/XP2/Common/Player_Instance.h"
#include "CivTech/Libs/Types/Types_Vector.parts/Vector.inl"
#include "Civ6/Src/GameCore/XP2/Common/Player_Units.h"
#include "CivTech/Libs/Math/Common/Math_FixedPointT.parts/FixedPointT.inl"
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

#include "Civ6/Src/GameCore/Core/Common/GameEffects/GameEffects_Interfaces_Factories.h"
#include "Civ6/Src/GameCore/Core/Common/GameEffects/GameEffects_Registry.parts/AutoRegister.inl"
#include "Civ6/Src/GameCore/Core/Common/GameEffects/GameEffects_Factories_SimpleRequirementFactory.parts/RequirementFactory.inl"
namespace {
GameEffects::AutoRegister<GameEffects::IRequirementFactory, GameEffects::Factories::RequirementFactory<GameEffects::Requirements::PlotUnitTypeMatches>> autoregPlotUnitTypeMatches;
}
