#include "Civ6/Src/GameCore/Shared/Base/GameEffects/GameEffects_Requirements_UnitDeathKilledByUnit.h"
#include "Civ6/Src/GameCore/Shared/Base/GameEffects/GameEffects_Objects_UnitDeath.h"
#include "Civ6/Src/GameCore/Core/Common/GameEffects/GameEffects_ArgumentProcessing.h"
#include "Civ6/Src/GameCore/Core/Common/GameEffects/GameEffects_Interfaces_ModifierObject.h"
#include "Civ6/Src/GameCore/XP2/Common/GameEffects/GameEffects_Interfaces_Objects.h"
#include "Civ6/Src/GameCore/Core/Common/GameEffects/GameEffects_Interfaces.h"
#include "Civ6/Src/GameCore/Core/Common/GameEffects/GameEffects_TypeInfo.h"

namespace GameEffects::Requirements {

// Linux XP2 RVA 0x23963a0
const char * UnitDeathKilledByUnit::GetTypeName() { return "REQUIREMENT_UNITDEATH_KILLED_BY_UNIT"; }

// Linux XP2 RVA 0x23963b0
void UnitDeathKilledByUnit::GetTypeInfo(GameEffects::TypeInfo &) {}

// Linux XP2 RVA 0x23963c0
bool UnitDeathKilledByUnit::OnInitialize(const GameEffects::RequirementParameters& parameters) {
    GameEffects::ArgumentProcessor argumentProcessor(parameters);
    auto state = RequirementState::NeverMet;
    const auto* death = GetSubject()->TryQueryInterface<GameEffects::IUnitDeathInterface>();
    if (death) {
        if (death->GetKillerUnitType() != GameCore::UnitTypes::NO_UNIT)
            state = RequirementState::AlwaysMet;
        SetState(state);
        return true;
    }
    return false;
}

} // namespace GameEffects::Requirements

#include "Civ6/Src/GameCore/Core/Common/GameEffects/GameEffects_Interfaces_Factories.h"
#include "Civ6/Src/GameCore/Core/Common/GameEffects/GameEffects_Registry.h"
#include "Civ6/Src/GameCore/Core/Common/GameEffects/GameEffects_Factories_SimpleRequirementFactory.h"
namespace {
GameEffects::AutoRegister<GameEffects::IRequirementFactory, GameEffects::Factories::RequirementFactory<GameEffects::Requirements::UnitDeathKilledByUnit>> autoregUnitDeathKilledByUnit;
}
