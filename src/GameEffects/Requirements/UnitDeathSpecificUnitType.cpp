#include "GameCore/Definition/Unit.inl"
#include "GameEffects/Requirements/UnitDeathSpecificUnitType.hpp"
#include "GameEffects/Objects/UnitDeath.hpp"
#include "GameEffects/RequirementParameters.hpp"
#include "GameEffects/TypeInfo.hpp"
#include "GameEffects/TypeInfoArgument.hpp"
#include "GameCore/Definitions/GetUnitDefinitions.hpp"
#include "GameEffects/ArgumentProcessor.hpp"
#include "GameEffects/IModifierObject.hpp"
#include "GameEffects/IUnitDeathInterface.hpp"
#include "au/GameEffects/Requirements/UnitDeathSpecificUnitType.cpp.h"

namespace GameEffects::Requirements {

// Linux XP2 RVA 0x2396440
const char * UnitDeathSpecificUnitType::GetTypeName() { return "REQUIREMENT_UNITDEATH_SPECIFIC_UNIT_TYPE"; }

// Linux XP2 RVA 0x2396450
void UnitDeathSpecificUnitType::GetTypeInfo(GameEffects::TypeInfo &) {}

// Linux XP2 RVA 0x2396460
bool UnitDeathSpecificUnitType::OnInitialize(const RequirementParameters & parameters) {
    const ArgumentProcessor arguments(parameters);
    const auto unitType = arguments.GetDefinitionIndex(
        "UnitType", GameCore::Definitions::GetUnitDefinitions(), UINT32_MAX);
    auto state = RequirementState::NeverMet;
    const auto * unitDeath = GetSubject()->TryQueryInterface<IUnitDeathInterface>();
    if (unitType != UINT32_MAX && unitDeath) {
        state = unitDeath->GetVictimUnitType() == GameCore::UnitTypes(unitType)
            ? RequirementState::AlwaysMet : RequirementState::NeverMet;
    }
    if (unitDeath) {
        SetState(state);
        return true;
    }
    return false;
}

} // namespace GameEffects::Requirements

#include "GameEffects/IRequirementFactory.hpp"
#include "GameEffects/AutoRegister.inl"
#include "GameEffects/Factories/RequirementFactory.inl"
#include "GameEffects/Requirements/UnitDeathSpecificUnitType.hpp"
namespace {
GameEffects::AutoRegister<GameEffects::IRequirementFactory, GameEffects::Factories::RequirementFactory<GameEffects::Requirements::UnitDeathSpecificUnitType>> autoregUnitDeathSpecificUnitType;
}
