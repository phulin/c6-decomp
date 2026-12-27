#include "GameEffects/Requirements/UnitDeathKilledByUnit.hpp"
#include "GameEffects/Objects/UnitDeath.hpp"
#include "GameEffects/ArgumentProcessor.hpp"
#include "GameEffects/IModifierObject.hpp"
#include "GameEffects/IUnitDeathInterface.hpp"
#include "GameEffects/RequirementParameters.hpp"
#include "GameEffects/TypeInfo.hpp"
#include "GameEffects/TypeInfoArgument.hpp"
#include "au/GameEffects/Requirements/UnitDeathKilledByUnit.cpp.h"

namespace GameEffects::Requirements {

// Linux XP2 RVA 0x23963a0
const char * UnitDeathKilledByUnit::GetTypeName() { return "REQUIREMENT_UNITDEATH_KILLED_BY_UNIT"; }

// Linux XP2 RVA 0x23963b0
void UnitDeathKilledByUnit::GetTypeInfo(GameEffects::TypeInfo &) {}

// Linux XP2 RVA 0x23963c0
bool UnitDeathKilledByUnit::OnInitialize(const GameEffects::RequirementParameters& parameters) {
    GameEffects::ArgumentProcessor argumentProcessor(parameters);
    const auto* death = GetSubject()->TryQueryInterface<GameEffects::IUnitDeathInterface>();
    if (death) {
        SetState(death->GetKillerUnitType() == GameCore::UnitTypes::NO_UNIT
            ? GameEffects::RequirementState::NeverMet
            : GameEffects::RequirementState::AlwaysMet);
        return true;
    }
    return false;
}

} // namespace GameEffects::Requirements

#include "GameEffects/IRequirementFactory.hpp"
#include "GameEffects/AutoRegister.inl"
#include "GameEffects/Factories/RequirementFactory.inl"
#include "GameEffects/Requirements/UnitDeathKilledByUnit.hpp"
namespace {
GameEffects::AutoRegister<GameEffects::IRequirementFactory, GameEffects::Factories::RequirementFactory<GameEffects::Requirements::UnitDeathKilledByUnit>> autoregUnitDeathKilledByUnit;
}
