#include "GameEffects/Requirements/UnitIsLevied.hpp"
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
#include "GameCore/Game/Signals.hpp"
#include "GameCore/Message/Signal.inl"
#include "GameEffects/IModifierObject.hpp"
#include "GameEffects/IUnitInterface.hpp"
#include "au/GameEffects/Requirements/UnitIsLevied.cpp.h"

namespace GameEffects::Requirements {

// Linux XP2 RVA 0x23f4380
void UnitIsLevied::GetTypeInfo(GameEffects::TypeInfo &) {}

// Linux XP2 RVA 0x23f4450
// Linux XP2 RVA 0x23f44b0
UnitIsLevied::~UnitIsLevied() {
    m_OnUnitLeviedEventHandle.Unsubscribe();
}

// Linux XP2 RVA 0x23f4370
const char* UnitIsLevied::GetTypeName() {
    return "REQUIREMENT_UNIT_IS_LEVIED";
}

// Linux XP2 RVA 0x23f4510
void UnitIsLevied::OnUnitChanged(GameCore::Unit::Instance *) {
    Invalidate();
}

// Linux XP2 RVA 0x23f4390
bool UnitIsLevied::OnInitialize(const RequirementParameters& parameters) {
    if (!GetSubject()->TryQueryInterface<IUnitInterface>()) return true;
    auto& signals = parameters.GameEffects.GetSignals();
    m_OnUnitLeviedEventHandle = signals.OnUnitLevied.Subscribe(
        // Linux XP2 RVA 0x241ab50
        [this](GameCore::Unit::Instance* pUnit) {
            OnUnitChanged(pUnit);
        });
    return true;
}

// Linux XP2 RVA 0x23f44d0
RequirementState UnitIsLevied::Test() {
    const auto* view = GetSubject()->QueryInterface<IUnitInterface>();
    if (view) {
        const auto* unit = view->GetUnit();
        if (unit && unit->IsLevied() == true) return RequirementState::Met;
    }
    return RequirementState::NotMet;
}

} // namespace GameEffects::Requirements

#include "GameEffects/IRequirementFactory.hpp"
#include "GameEffects/AutoRegister.inl"
#include "GameEffects/Factories/RequirementFactory.inl"
#include "GameEffects/Requirements/UnitIsLevied.hpp"
namespace {
GameEffects::AutoRegister<GameEffects::IRequirementFactory, GameEffects::Factories::RequirementFactory<GameEffects::Requirements::UnitIsLevied>> autoregUnitIsLevied;
}
