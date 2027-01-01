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

#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_Infrastructure.h"

#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_Unit.h"

#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_Prototypes.h"

#include "CivTech/Libs/Math/Common/Math_FixedPointT.h"

#include "Civ6/Src/GameCore/XP2/Common/Game_Signals.h"

#include "Civ6/Src/GameCore/Shared/Signals.h"

#include "Civ6/Src/GameCore/Interfaces/GameCore_PlayerComponentID.h"

#include "CivTech/Libs/String/Common/String_Basic.h"

#include "Civ6/Src/GameCore/Core/Common/GameEffects/GameEffects_Interfaces_Factories.h"

#include "Civ6/Src/GameCore/Core/Common/GameEffects/GameEffects_Registry.h"

#include "Civ6/Src/GameCore/Core/Common/GameEffects/GameEffects_Factories_SimpleRequirementFactory.h"

namespace GameEffects::Requirements {

// Linux XP2 RVA 0x23c7bf0
const char* PlotNearbyFriendlyUnitTagMatches::GetTypeName() {
    return "REQUIREMENT_PLOT_NEARBY_UNIT_TAG_MATCHES";
}

// Linux XP2 RVA 0x23c7c00
void PlotNearbyFriendlyUnitTagMatches::GetTypeInfo(GameEffects::TypeInfo &) {}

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

// Linux XP2 RVA 0x23c7e90
// Linux XP2 RVA 0x23c7f00
PlotNearbyFriendlyUnitTagMatches::~PlotNearbyFriendlyUnitTagMatches() {
    m_OnUnitMovedEventHandle.Unsubscribe();
}

// Linux XP2 RVA 0x23c7f20
RequirementState PlotNearbyFriendlyUnitTagMatches::Test() {
    if (!m_bHasTag) {
        const auto* subjectUnitInterface = GetSubject()->QueryInterface<IUnitInterface>();
        if (!subjectUnitInterface) return RequirementState::NeverMet;

        if (const auto* pkSubjectUnit = subjectUnitInterface->GetUnit()) {
            if (const auto* const pkUnitDefinitionSubject = GameCore::Definitions::GetUnitDefinitions().Find(static_cast<unsigned>(pkSubjectUnit->GetType()))) {
                const unsigned unitTypeSubject = pkUnitDefinitionSubject->GetTypeHash();
                const auto* tags = GameCore::Context::Globals::GetTags();
                if (!tags->HasTag(unitTypeSubject, m_sUnitTag)) return RequirementState::NeverMet;

                m_bHasTag = true;
            }
        }
    }

    const auto* ownerPlotIFace = GetContext()->QueryInterface<IPlotInterface>();
    const auto* subjectPlotIFace = GetSubject()->QueryInterface<IPlotInterface>();
    const auto* pMap = GameCore::Context::Globals::GetMap();
    if (pMap && ownerPlotIFace && subjectPlotIFace) {
        const auto ownerLocation = ownerPlotIFace->GetPlotLocation();
        const auto subjectLocation = subjectPlotIFace->GetPlotLocation();
        if (ownerLocation.IsValid() && subjectLocation.IsValid()) {
            const int distance = pMap->GetPlotDistance(ownerLocation, subjectLocation);
            if (distance >= m_MinDistance && distance <= m_MaxDistance) {
                return RequirementState::Met;
            }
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

namespace {

GameEffects::AutoRegister<GameEffects::IRequirementFactory, GameEffects::Factories::RequirementFactory<GameEffects::Requirements::PlotNearbyFriendlyUnitTagMatches>> autoregPlotNearbyFriendlyUnitTagMatches;

} // namespace
