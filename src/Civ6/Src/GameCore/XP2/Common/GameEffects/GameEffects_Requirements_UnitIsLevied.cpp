#include "Civ6/Src/GameCore/XP2/Common/GameEffects/GameEffects_Requirements_UnitIsLevied.h"
#include "Civ6/Src/GameCore/XP2/Common/City_Instance.h"
#include "Civ6/Src/GameCore/XP2/Common/World_Congress.h"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_Era.h"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_Unit.h"
#include "Civ6/Src/GameCore/XP2/Common/Game_GreatPeople.h"
#include "Civ6/Src/GameCore/Core/Common/Plot_Instance.h"
#include "Civ6/Src/GameCore/XP2/Common/Player_EventManager.h"
#include "Civ6/Src/GameCore/Shared/Tag_Repository.h"
#include "Civ6/Src/GameCore/XP2/Common/Unit_Instance.parts/HealthModifiers.hpp"
#include "Civ6/Src/GameCore/XP2/Common/Unit_Instance.h"
#include "Civ6/Src/GameCore/Shared/Base/UnitOperations/Unit_Operations_Fortify.h"
#include "Civ6/Src/GameCore/Shared/Base/UnitOperations/Unit_Operations_TeleportTo.h"
#include "Civ6/Src/GameCore/Core/Common/GameEffects/GameEffects_ArgumentProcessing.h"
#include "Civ6/Src/GameCore/Core/Common/GameEffects/GameEffects_Instance.h"
#include "Civ6/Src/GameCore/XP2/Common/GameEffects/GameEffects_CombatProposals.h"
#include "Civ6/Src/GameCore/Core/Common/GameEffects/GameEffects_Interfaces.h"
#include "Civ6/Src/GameCore/Shared/Base/GameEffects/GameEffects_Requirements_UnitHasPromotion.h"
#include "Civ6/Src/GameCore/Core/Common/GameEffects/GameEffects_TypeInfo.h"
#include "Civ6/Src/GameCore/XP2/Common/Game_Signals.h"
#include "Civ6/Src/GameCore/Shared/Signals.parts/Signal.inl"
#include "Civ6/Src/GameCore/Core/Common/GameEffects/GameEffects_Interfaces_ModifierObject.h"
#include "Civ6/Src/GameCore/XP2/Common/GameEffects/GameEffects_Interfaces_Objects.h"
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

#include "Civ6/Src/GameCore/Core/Common/GameEffects/GameEffects_Interfaces_Factories.h"
#include "Civ6/Src/GameCore/Core/Common/GameEffects/GameEffects_Registry.parts/AutoRegister.inl"
#include "Civ6/Src/GameCore/Core/Common/GameEffects/GameEffects_Factories_SimpleRequirementFactory.parts/RequirementFactory.inl"
namespace {
GameEffects::AutoRegister<GameEffects::IRequirementFactory, GameEffects::Factories::RequirementFactory<GameEffects::Requirements::UnitIsLevied>> autoregUnitIsLevied;
}
