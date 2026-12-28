#include "GameEffects/Requirements/UnitInEmergencyTargetTerritory.hpp"
#include "GameCore/City/Instance.hpp"
#include "GameCore/Congress/Manager.hpp"
#include "GameCore/Definition/Era.hpp"
#include "GameCore/Definition/Unit.hpp"
#include "GameCore/Game/GreatPeople.hpp"
#include "GameCore/Map/Plot/Instance.hpp"
#include "GameCore/Player/EventManager.hpp"
#include "GameCore/PlotCoord.hpp"
#include "GameCore/Tag/Repository.hpp"
#include "GameCore/Unit/HealthModifiers.hpp"
#include "GameCore/Unit/Instance.hpp"
#include "GameCore/Unit/Operations/Fortify.hpp"
#include "GameCore/Unit/Operations/TeleportTo.hpp"
#include "GameEffects/ArgumentProcessor.hpp"
#include "GameEffects/Instance.hpp"
#include "GameEffects/ProposedCombat.hpp"
#include "GameEffects/RequirementParameters.hpp"
#include "GameEffects/Requirements/UnitHasPromotion.hpp"
#include "GameEffects/TypeInfo.hpp"
#include "GameEffects/TypeInfoArgument.hpp"
#include "GameCore/Player/ComponentID.hpp"
#include "GameEffects/IModifierObject.hpp"
#include "GameEffects/IUnitInterface.hpp"
#include "GameCore/Player/UnitID.hpp"
#include "GameCore/Game/Signals.hpp"
#include "GameCore/Message/Signal.inl"
#include "GameEffects/IPlotInterface.hpp"
#include "GameCore/Context/Globals.hpp"
#include "GameCore/Map/Instance.hpp"
#include "GameCore/Emergency/Manager.hpp"
#include "GameCore/Emergency/Instance.hpp"
#include "GameEffects/IEmergencyInterface.hpp"
#include "GameEffects/ModifierObjectReferenceList.hpp"
#include "GameEffects/Memory/Allocator.inl"
#include "au/GameEffects/Requirements/UnitInEmergencyTargetTerritory.cpp.h"

namespace GameEffects::Requirements {

// Linux XP2 RVA 0x23c9ea0
void UnitInEmergencyTargetTerritory::GetTypeInfo(GameEffects::TypeInfo &) {}

// Linux XP2 RVA 0x23c9f80
// Linux XP2 RVA 0x23c9fe0
UnitInEmergencyTargetTerritory::~UnitInEmergencyTargetTerritory() {
    m_OnUnitMovedEventHandle.Unsubscribe();
}

// Linux XP2 RVA 0x23c9e90
const char* UnitInEmergencyTargetTerritory::GetTypeName() {
    return "REQUIREMENT_UNIT_IN_EMERGENCY_TARGET_TERRITORY";
}

// Linux XP2 RVA 0x23ca130
void UnitInEmergencyTargetTerritory::OnUnitMoved(
    GameCore::Unit::Instance * pUnit,
    const GameCore::PlotCoord &,
    const GameCore::PlotCoord &) {
    const auto* subject = GetSubject()->TryQueryInterface<IUnitInterface>();
    if (subject && subject->GetUnitComponentId() == pUnit->GetComponentID()) Invalidate();
}

// Linux XP2 RVA 0x23c9eb0
bool UnitInEmergencyTargetTerritory::OnInitialize(const RequirementParameters& parameters) {
    const auto& subject = GetSubject();
    if (!subject->QueryInterface<IPlotInterface>() || !subject->TryQueryInterface<IUnitInterface>()) return true;
    auto& signals = parameters.GameEffects.GetSignals();
    m_OnUnitMovedEventHandle = signals.OnUnitMoved.Subscribe(
        // Linux XP2 RVA 0x24195b0
        [this](GameCore::Unit::Instance* pUnit, const GameCore::PlotCoord& from, const GameCore::PlotCoord& to) {
            OnUnitMoved(pUnit, from, to);
        });
    return true;
}

// Linux XP2 RVA 0x23ca000
RequirementState UnitInEmergencyTargetTerritory::Test() {
    auto& manager = GameCore::Emergency::Manager::Edit();
    ModifierObjectReferenceList objects;
    const auto* context = GetContext()->QueryInterface<IEmergencyInterface>();
    if (!context) return RequirementState::NeverMet;
    const auto* emergency = manager.EditEmergency(context->GetEmergency());
    if (!emergency) return RequirementState::NeverMet;
    const auto* view = GetSubject()->TryQueryInterface<IUnitInterface>();
    if (!view) return RequirementState::NotMet;
    const auto* unit = view->GetUnit();
    const auto* plot = GameCore::Context::Globals::GetMap()->GetPlot(unit->GetLocation());
    if (!plot) return RequirementState::NotMet;
    const auto owner = unit->GetOwner();
    if (owner == plot->GetOwner()) return RequirementState::NotMet;
    const auto territory = plot->GetOwner();
    return territory == emergency->GetTarget() ? RequirementState::Met : RequirementState::NotMet;
}

} // namespace GameEffects::Requirements

#include "GameEffects/IRequirementFactory.hpp"
#include "GameEffects/AutoRegister.inl"
#include "GameEffects/Factories/RequirementFactory.inl"
#include "GameEffects/Requirements/UnitInEmergencyTargetTerritory.hpp"
namespace {
GameEffects::AutoRegister<GameEffects::IRequirementFactory, GameEffects::Factories::RequirementFactory<GameEffects::Requirements::UnitInEmergencyTargetTerritory>> autoregUnitInEmergencyTargetTerritory;
}
