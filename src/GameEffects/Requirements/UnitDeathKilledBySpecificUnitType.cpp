#include "GameCore/Definition/Unit.inl"
#include "GameEffects/Requirements/UnitDeathKilledBySpecificUnitType.hpp"
#include "GameCore/Definitions/GetUnitDefinitions.hpp"
#include "GameEffects/Objects/UnitDeath.hpp"
#include "GameEffects/ArgumentProcessor.hpp"
#include "GameEffects/IModifierObject.hpp"
#include "GameEffects/IUnitDeathInterface.hpp"
#include "GameEffects/RequirementParameters.hpp"
#include "GameEffects/TypeInfo.hpp"
#include "GameEffects/TypeInfoArgument.hpp"
#include "au/GameEffects/Requirements/UnitDeathKilledBySpecificUnitType.cpp.h"

namespace GameEffects::Requirements {

// Linux XP2 RVA 0x23962c0
const char * UnitDeathKilledBySpecificUnitType::GetTypeName() { return "REQUIREMENT_UNITDEATH_KILLED_BY_SPECIFIC_UNIT_TYPE"; }

// Linux XP2 RVA 0x23962d0
void UnitDeathKilledBySpecificUnitType::GetTypeInfo(GameEffects::TypeInfo &) {}

// Linux XP2 RVA 0x23962e0
bool UnitDeathKilledBySpecificUnitType::OnInitialize(const GameEffects::RequirementParameters& parameters) {
    GameEffects::ArgumentProcessor argumentProcessor(parameters);
    const auto unitType = argumentProcessor.GetDefinitionIndex(
        "UnitType", GameCore::Definitions::GetUnitDefinitions(), UINT32_MAX);
    auto state = GameEffects::RequirementState::NeverMet;
    const auto* death = GetSubject()->TryQueryInterface<GameEffects::IUnitDeathInterface>();
    if (unitType != UINT32_MAX) {
        if (death) {
            state = death->GetKillerUnitType() == GameCore::UnitTypes(unitType)
                ? GameEffects::RequirementState::AlwaysMet
                : GameEffects::RequirementState::NeverMet;
        }
    }
    if (death) {
        SetState(state);
        return true;
    }
    return false;
}

} // namespace GameEffects::Requirements

#include "GameEffects/IRequirementFactory.hpp"
#include "GameEffects/AutoRegister.inl"
#include "GameEffects/Factories/RequirementFactory.inl"
#include "GameEffects/Requirements/UnitDeathKilledBySpecificUnitType.hpp"
namespace {
GameEffects::AutoRegister<GameEffects::IRequirementFactory, GameEffects::Factories::RequirementFactory<GameEffects::Requirements::UnitDeathKilledBySpecificUnitType>> autoregUnitDeathKilledBySpecificUnitType;
}
