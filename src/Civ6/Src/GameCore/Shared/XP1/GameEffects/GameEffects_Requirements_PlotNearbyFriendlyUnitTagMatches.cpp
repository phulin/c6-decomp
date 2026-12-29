#include "Civ6/Src/GameCore/Shared/XP1/GameEffects/GameEffects_Requirements_PlotNearbyFriendlyUnitTagMatches.h"
#include "Civ6/Src/GameCore/XP2/Common/AI/Value_Manager.h"
#include "Civ6/Src/GameCore/XP2/Common/City_Instance.h"
#include "Civ6/Src/GameCore/Core/Common/Context_Globals.h"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_District.h"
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
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_Infrastructure.parts/DefinitionCollectionWithTypeIndex.inl"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_Unit.h"
#include "Reconstruction/inc/GameCore/Definitions/GetUnitDefinitions.hpp"
#include "CivTech/Libs/Math/Common/Math_FixedPointT.parts/FixedPointT.inl"
#include "Civ6/Src/GameCore/XP2/Common/Game_Signals.h"
#include "Civ6/Src/GameCore/Shared/Signals.parts/Signal.inl"
#include "Civ6/Src/GameCore/Interfaces/GameCore_PlayerComponentID.h"
#include "CivTech/Libs/String/Common/String_Basic.parts/BasicT.inl"
#include "au/GameEffects/Requirements/PlotNearbyFriendlyUnitTagMatches.cpp.h"

namespace GameEffects::Requirements {

// Linux XP2 RVA 0x23c7c00
void PlotNearbyFriendlyUnitTagMatches::GetTypeInfo(GameEffects::TypeInfo &) {}

// Linux XP2 RVA 0x23c7e90
// Linux XP2 RVA 0x23c7f00
PlotNearbyFriendlyUnitTagMatches::~PlotNearbyFriendlyUnitTagMatches() {
    m_OnUnitMovedEventHandle.Unsubscribe();
}

// Linux XP2 RVA 0x23c7bf0
const char* PlotNearbyFriendlyUnitTagMatches::GetTypeName() {
    return "REQUIREMENT_PLOT_NEARBY_UNIT_TAG_MATCHES";
}

// Linux XP2 RVA 0x23c7c10
bool PlotNearbyFriendlyUnitTagMatches::OnInitialize(const GameEffects::RequirementParameters& parameters) {
    GameEffects::ArgumentProcessor arguments(parameters);
    m_bHasTag = false;
    m_sUnitTag = arguments.GetStringValue("Tag", "");
    m_MinDistance = arguments.GetNumericValue("MinDistance", FixedPointT<8>(1)).AsInt();
    m_MaxDistance = arguments.GetNumericValue("MaxDistance", FixedPointT<8>(1)).AsInt();

    const auto& subject = GetSubject();
    const auto* plot = subject->QueryInterface<IPlotInterface>();
    const auto* unit = plot ? subject->TryQueryInterface<IUnitInterface>() : nullptr;
    if (unit) {
        auto& signals = parameters.GameEffects.GetSignals();
        m_OnUnitMovedEventHandle = signals.OnUnitMoved.Subscribe(
            // Linux XP2 RVA 0x2418ad0
            [this](GameCore::Unit::Instance* pUnit, const GameCore::PlotCoord& from,
                   const GameCore::PlotCoord& to) {
                OnUnitMoved(pUnit, from, to);
            });
    }
    return true;
}

// Linux XP2 RVA 0x23c7f20
RequirementState PlotNearbyFriendlyUnitTagMatches::Test() {
    if (!m_bHasTag) {
        const auto* view = GetSubject()->QueryInterface<IUnitInterface>();
        if (!view) return RequirementState::NeverMet;
        if (const auto* unit = view->GetUnit()) {
            const auto& definitions = GameCore::Definitions::GetUnitDefinitions();
            if (const auto* definition = definitions.Find(static_cast<unsigned>(unit->GetType()))) {
                const auto hash = definition->GetTypeHash();
                if (!GameCore::Context::Globals::GetTags()->HasTag(hash, m_sUnitTag)) return RequirementState::NeverMet;
                m_bHasTag = true;
            }
        }
    }
    const auto* context = GetContext()->QueryInterface<IPlotInterface>();
    const auto* subject = GetSubject()->QueryInterface<IPlotInterface>();
    const auto* map = GameCore::Context::Globals::GetMap();
    if (map && context && subject) {
        const auto a = context->GetPlotLocation();
        const auto b = subject->GetPlotLocation();
        if (!a.IsValid() || !b.IsValid()) return RequirementState::NotMet;
        const int distance = map->GetPlotDistance(a, b);
        if (distance >= m_MinDistance && distance <= m_MaxDistance) {
            return RequirementState::Met;
        }
        return RequirementState::NotMet;
    }
    return RequirementState::NeverMet;
}

// Linux XP2 RVA 0x23c80a0
void PlotNearbyFriendlyUnitTagMatches::OnUnitMoved(
    GameCore::Unit::Instance* pUnit,
    const GameCore::PlotCoord&,
    const GameCore::PlotCoord&) {
    const auto* context = GetContext()->TryQueryInterface<IUnitInterface>();
    if (context && context->GetUnitComponentId() == pUnit->GetComponentID()) {
        Invalidate();
        return;
    }

    const auto* subject = GetSubject()->TryQueryInterface<IUnitInterface>();
    if (subject && subject->GetUnitComponentId() == pUnit->GetComponentID()) Invalidate();
}

} // namespace GameEffects::Requirements

#include "Civ6/Src/GameCore/Core/Common/GameEffects/GameEffects_Interfaces_Factories.h"
#include "Civ6/Src/GameCore/Core/Common/GameEffects/GameEffects_Registry.parts/AutoRegister.inl"
#include "Civ6/Src/GameCore/Core/Common/GameEffects/GameEffects_Factories_SimpleRequirementFactory.parts/RequirementFactory.inl"
namespace {
GameEffects::AutoRegister<GameEffects::IRequirementFactory, GameEffects::Factories::RequirementFactory<GameEffects::Requirements::PlotNearbyFriendlyUnitTagMatches>> autoregPlotNearbyFriendlyUnitTagMatches;
}
