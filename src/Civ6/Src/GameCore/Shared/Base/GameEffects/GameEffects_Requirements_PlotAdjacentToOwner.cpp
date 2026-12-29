#include "Civ6/Src/GameCore/Shared/Base/GameEffects/GameEffects_Requirements_PlotAdjacentToOwner.h"
#include "Civ6/Src/GameCore/XP2/Common/AI/Value_Manager.h"
#include "Civ6/Src/GameCore/XP2/Common/City_Instance.h"
#include "Civ6/Src/GameCore/Core/Common/Context_Globals.h"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_District.h"
#include "Civ6/Src/GameCore/Core/Common/Map_Instance.h"
#include "Civ6/Src/GameCore/XP2/Common/MapGen/Terrain_Builder.h"
#include "Civ6/Src/GameCore/Shared/Tag_Repository.h"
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
#include "Civ6/Src/GameCore/Interfaces/GameCoreTypes.h"
#include "Civ6/Src/GameCore/Interfaces/GameCore_PlayerComponentID.h"
#include "Civ6/Src/GameCore/XP2/Common/Unit_Instance.h"
#include "Civ6/Src/GameCore/XP2/Common/GameEffects/GameEffects_GameEventHandler.h"
#include "au/GameEffects/Requirements/PlotAdjacentToOwner.cpp.h"

namespace GameEffects::Requirements {

// Linux XP2 RVA 0x238bdd0
const char * PlotAdjacentToOwner::GetTypeName() { return "REQUIREMENT_PLOT_ADJACENT_TO_OWNER"; }

// Linux XP2 RVA 0x238bde0
void PlotAdjacentToOwner::GetTypeInfo(GameEffects::TypeInfo &) {}

// Linux XP2 RVA 0x238bdf0
bool PlotAdjacentToOwner::OnInitialize(const GameEffects::RequirementParameters& parameters) {
    GameEffects::ArgumentProcessor arguments(parameters);
    m_MaxDistance = arguments.GetNumericValue("MaxDistance", FixedPointT<8>(1)).AsInt();
    m_MinDistance = arguments.GetNumericValue("MinDistance", FixedPointT<8>(1)).AsInt();

    const auto& context = GetContext();
    const auto& subject = GetSubject();
    const auto* contextPlot = context->QueryInterface<IPlotInterface>();
    const auto* subjectPlot = subject->QueryInterface<IPlotInterface>();
    if (contextPlot && subjectPlot) {
        const auto* contextUnit = context->TryQueryInterface<IUnitInterface>();
        const auto* subjectUnit = subject->TryQueryInterface<IUnitInterface>();
        if (contextUnit || subjectUnit) {
            // Linux XP2 RVA 0x2405e60
            const auto onUnitMoved = [this](GameCore::Unit::Instance*, const GameCore::PlotCoord&,
                                            const GameCore::PlotCoord&) { Invalidate(); };
            if (contextUnit && contextUnit->GetUnit()) {
                m_OnContextMovedEventHandle = parameters.GameEffects.GetGameEventHandler().WhenUnitMoves(
                    contextUnit->GetUnitComponentId(), onUnitMoved);
            }
            if (subjectUnit && subjectUnit->GetUnit()) {
                m_OnSubjectMovedEventHandle = parameters.GameEffects.GetGameEventHandler().WhenUnitMoves(
                    subjectUnit->GetUnitComponentId(), onUnitMoved);
            }
        }
    }
    return true;
}

// Linux XP2 RVA 0x238c130
// Linux XP2 RVA 0x238c1b0
PlotAdjacentToOwner::~PlotAdjacentToOwner() {
    m_OnContextMovedEventHandle.Unsubscribe();
    m_OnSubjectMovedEventHandle.Unsubscribe();
}

// Linux XP2 RVA 0x238c1d0
RequirementState PlotAdjacentToOwner::Test() {
    const auto* context = GetContext()->QueryInterface<IPlotInterface>();
    const auto* subject = GetSubject()->QueryInterface<IPlotInterface>();
    if (!context || !subject) return RequirementState::NeverMet;
    const auto a = context->GetPlotLocation();
    const auto b = subject->GetPlotLocation();
    if (!a.IsValid() || !b.IsValid()) {
        return context->IsFixedLocation() && subject->IsFixedLocation()
            ? RequirementState::NeverMet : RequirementState::NotMet;
    }
    const int distance = GameCore::Context::Globals::GetMap()->GetPlotDistance(a, b);
    if (context->IsFixedLocation() && subject->IsFixedLocation()) {
        if (distance >= m_MinDistance) {
            if (distance <= m_MaxDistance) return RequirementState::AlwaysMet;
        }
        return RequirementState::NeverMet;
    }
    if (distance >= m_MinDistance) {
        if (distance <= m_MaxDistance) return RequirementState::Met;
    }
    return RequirementState::NotMet;
}

} // namespace GameEffects::Requirements

#include "Civ6/Src/GameCore/Core/Common/GameEffects/GameEffects_Interfaces_Factories.h"
#include "Civ6/Src/GameCore/Core/Common/GameEffects/GameEffects_Registry.parts/AutoRegister.inl"
#include "Civ6/Src/GameCore/Core/Common/GameEffects/GameEffects_Factories_SimpleRequirementFactory.parts/RequirementFactory.inl"
namespace {
GameEffects::AutoRegister<GameEffects::IRequirementFactory, GameEffects::Factories::RequirementFactory<GameEffects::Requirements::PlotAdjacentToOwner>> autoregPlotAdjacentToOwner;
}
