#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_Unit.parts/Unit.inl"
#include "Civ6/Src/GameCore/Shared/Base/GameEffects/GameEffects_Requirements_UnitDeathSpecificUnitType.h"
#include "Civ6/Src/GameCore/Shared/Base/GameEffects/GameEffects_Objects_UnitDeath.h"
#include "Civ6/Src/GameCore/Core/Common/GameEffects/GameEffects_Interfaces.h"
#include "Civ6/Src/GameCore/Core/Common/GameEffects/GameEffects_TypeInfo.h"
#include "Reconstruction/inc/GameCore/Definitions/GetUnitDefinitions.hpp"
#include "Civ6/Src/GameCore/Core/Common/GameEffects/GameEffects_ArgumentProcessing.h"
#include "Civ6/Src/GameCore/Core/Common/GameEffects/GameEffects_Interfaces_ModifierObject.h"
#include "Civ6/Src/GameCore/XP2/Common/GameEffects/GameEffects_Interfaces_Objects.h"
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

#include "Civ6/Src/GameCore/Core/Common/GameEffects/GameEffects_Interfaces_Factories.h"
#include "Civ6/Src/GameCore/Core/Common/GameEffects/GameEffects_Registry.parts/AutoRegister.inl"
#include "Civ6/Src/GameCore/Core/Common/GameEffects/GameEffects_Factories_SimpleRequirementFactory.parts/RequirementFactory.inl"
namespace {
GameEffects::AutoRegister<GameEffects::IRequirementFactory, GameEffects::Factories::RequirementFactory<GameEffects::Requirements::UnitDeathSpecificUnitType>> autoregUnitDeathSpecificUnitType;
}
