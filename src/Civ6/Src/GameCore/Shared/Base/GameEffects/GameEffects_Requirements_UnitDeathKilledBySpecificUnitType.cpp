#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_Unit.parts/Unit.inl"
#include "Civ6/Src/GameCore/Shared/Base/GameEffects/GameEffects_Requirements_UnitDeathKilledBySpecificUnitType.h"
#include "Reconstruction/inc/GameCore/Definitions/GetUnitDefinitions.hpp"
#include "Civ6/Src/GameCore/Shared/Base/GameEffects/GameEffects_Objects_UnitDeath.h"
#include "Civ6/Src/GameCore/Core/Common/GameEffects/GameEffects_ArgumentProcessing.h"
#include "Civ6/Src/GameCore/Core/Common/GameEffects/GameEffects_Interfaces_ModifierObject.h"
#include "Civ6/Src/GameCore/XP2/Common/GameEffects/GameEffects_Interfaces_Objects.h"
#include "Civ6/Src/GameCore/Core/Common/GameEffects/GameEffects_Interfaces.h"
#include "Civ6/Src/GameCore/Core/Common/GameEffects/GameEffects_TypeInfo.h"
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

#include "Civ6/Src/GameCore/Core/Common/GameEffects/GameEffects_Interfaces_Factories.h"
#include "Civ6/Src/GameCore/Core/Common/GameEffects/GameEffects_Registry.parts/AutoRegister.inl"
#include "Civ6/Src/GameCore/Core/Common/GameEffects/GameEffects_Factories_SimpleRequirementFactory.parts/RequirementFactory.inl"
namespace {
GameEffects::AutoRegister<GameEffects::IRequirementFactory, GameEffects::Factories::RequirementFactory<GameEffects::Requirements::UnitDeathKilledBySpecificUnitType>> autoregUnitDeathKilledBySpecificUnitType;
}
