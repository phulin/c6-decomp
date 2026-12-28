#include "GameEffects/Requirements/UnitInFormation.hpp"
#include "GameCore/City/Instance.hpp"
#include "GameCore/Congress/Manager.hpp"
#include "GameCore/Definition/Era.hpp"
#include "GameCore/Definition/Unit.hpp"
#include "GameCore/Game/GreatPeople.hpp"
#include "GameCore/Map/Plot/Instance.hpp"
#include "GameCore/Player/EventManager.hpp"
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
#include "GameCore/Formation/Instance.hpp"
#include "au/GameEffects/Requirements/UnitInFormation.cpp.h"

namespace GameEffects::Requirements {

// Linux XP2 RVA 0x2397390
void UnitInFormation::GetTypeInfo(GameEffects::TypeInfo &) {}

// Linux XP2 RVA 0x2397460
// Linux XP2 RVA 0x23974c0
UnitInFormation::~UnitInFormation() {
    m_OnUnitFormationChangedEventHandle.Unsubscribe();
}

// Linux XP2 RVA 0x2397380
const char* UnitInFormation::GetTypeName() {
    return "REQUIREMENT_UNIT_IN_FORMATION";
}

// Linux XP2 RVA 0x2397530
void UnitInFormation::OnUnitFormationChanged(const GameCore::Unit::Instance * pUnit) {
    const auto* subject = GetSubject()->TryQueryInterface<IUnitInterface>();
    if (subject && subject->GetUnitComponentId() == pUnit->GetComponentID()) Invalidate();
}

// Linux XP2 RVA 0x23973a0
bool UnitInFormation::OnInitialize(const RequirementParameters& parameters) {
    if (!GetSubject()->TryQueryInterface<IUnitInterface>()) return true;
    auto& signals = parameters.GameEffects.GetSignals();
    m_OnUnitFormationChangedEventHandle = signals.OnUnitFormationChanged.Subscribe(
        // Linux XP2 RVA 0x2409ad0
        [this](const GameCore::Unit::Instance* pUnit) {
            OnUnitFormationChanged(pUnit);
        });
    return true;
}

// Linux XP2 RVA 0x23974e0
RequirementState UnitInFormation::Test() {
    const auto* view = GetContext()->TryQueryInterface<IUnitInterface>();
    if (!view) return RequirementState::NotMet;
    const auto* unit = view->GetUnit();
    if (!unit) return RequirementState::NotMet;
    const auto* formation = unit->GetFormation();
    if (formation && formation->GetUnitCount() > 1) return RequirementState::Met;
    return RequirementState::NotMet;
}

} // namespace GameEffects::Requirements

#include "GameEffects/IRequirementFactory.hpp"
#include "GameEffects/AutoRegister.inl"
#include "GameEffects/Factories/RequirementFactory.inl"
#include "GameEffects/Requirements/UnitInFormation.hpp"
namespace {
GameEffects::AutoRegister<GameEffects::IRequirementFactory, GameEffects::Factories::RequirementFactory<GameEffects::Requirements::UnitInFormation>> autoregUnitInFormation;
}
