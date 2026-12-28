#include "GameEffects/Requirements/PlotNearbyFriendlyUnitTagMatches.hpp"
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
#include "GameCore/Definition/DefinitionCollectionWithTypeIndex.inl"
#include "GameEffects/IUnitInterface.hpp"
#include "GameCore/Definition/Unit.hpp"
#include "GameCore/Definitions/GetUnitDefinitions.hpp"
#include "FixedPointT.inl"
#include "GameCore/Game/Signals.hpp"
#include "GameCore/Message/Signal.inl"
#include "GameCore/Player/ComponentID.hpp"
#include "GameCore/Player/UnitID.hpp"
#include "String/BasicT.inl"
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

#include "GameEffects/IRequirementFactory.hpp"
#include "GameEffects/AutoRegister.inl"
#include "GameEffects/Factories/RequirementFactory.inl"
#include "GameEffects/Requirements/PlotNearbyFriendlyUnitTagMatches.hpp"
namespace {
GameEffects::AutoRegister<GameEffects::IRequirementFactory, GameEffects::Factories::RequirementFactory<GameEffects::Requirements::PlotNearbyFriendlyUnitTagMatches>> autoregPlotNearbyFriendlyUnitTagMatches;
}
