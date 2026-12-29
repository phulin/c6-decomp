#include "Civ6/Src/GameCore/Shared/Base/GameEffects/GameEffects_Requirements_UnitFormationClassMatches.h"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_Infrastructure.parts/DefinitionCollectionWithTypeIndex.inl"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_Unit.h"
#include "Reconstruction/inc/GameCore/Definitions/GetUnitDefinitions.hpp"
#include "Civ6/Src/GameCore/XP2/Common/Unit_Instance.h"
#include "Civ6/Src/GameCore/Core/Common/GameEffects/GameEffects_ArgumentProcessing.h"
#include "Civ6/Src/GameCore/Core/Common/GameEffects/GameEffects_Interfaces_ModifierObject.h"
#include "Civ6/Src/GameCore/XP2/Common/GameEffects/GameEffects_Interfaces_Objects.h"
#include "Civ6/Src/GameCore/Core/Common/GameEffects/GameEffects_Interfaces.h"
#include "Civ6/Src/GameCore/Core/Common/GameEffects/GameEffects_TypeInfo.h"
#include "au/GameEffects/Requirements/UnitFormationClassMatches.cpp.h"

namespace GameEffects::Requirements {

// Linux XP2 RVA 0x2396b20
const char * UnitFormationClassMatches::GetTypeName() { return "REQUIREMENT_UNIT_FORMATION_CLASS_MATCHES"; }

// Linux XP2 RVA 0x2396b30
void UnitFormationClassMatches::GetTypeInfo(GameEffects::TypeInfo &) {}

// Linux XP2 RVA 0x2396b40
bool UnitFormationClassMatches::OnInitialize(const GameEffects::RequirementParameters & parameters) {
    GameEffects::ArgumentProcessor args(parameters);
    auto strFormationClass = args.GetStringValue("UnitFormationClass", "");
    auto state = GameEffects::RequirementState::NeverMet;
    auto * unitInterface = GetSubject()->QueryInterface<GameEffects::IUnitInterface>();
    if (unitInterface) {
        const auto * unit = unitInterface->GetUnit();
        if (unit) {
            const auto & unitDefinitions = GameCore::Definitions::GetUnitDefinitions();
            const auto * definition = unitDefinitions.At(static_cast<uint32_t>(unit->GetType()));
            if (definition) {
                const auto * szFormationClass = definition->GetFormationClass();
                if (szFormationClass) {
                    state = strFormationClass == szFormationClass
                        ? GameEffects::RequirementState::AlwaysMet
                        : GameEffects::RequirementState::NeverMet;
                }
            }
        }
    }
    SetState(state);
    return true;
}

} // namespace GameEffects::Requirements

#include "Civ6/Src/GameCore/Core/Common/GameEffects/GameEffects_Interfaces_Factories.h"
#include "Civ6/Src/GameCore/Core/Common/GameEffects/GameEffects_Registry.parts/AutoRegister.inl"
#include "Civ6/Src/GameCore/Core/Common/GameEffects/GameEffects_Factories_SimpleRequirementFactory.parts/RequirementFactory.inl"
namespace {
GameEffects::AutoRegister<GameEffects::IRequirementFactory, GameEffects::Factories::RequirementFactory<GameEffects::Requirements::UnitFormationClassMatches>> autoregUnitFormationClassMatches;
}
