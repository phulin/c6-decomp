#include "GameEffects/Requirements/UnitFormationClassMatches.hpp"
#include "GameCore/Definition/DefinitionCollectionWithTypeIndex.inl"
#include "GameCore/Definition/Unit.hpp"
#include "GameCore/Definitions/GetUnitDefinitions.hpp"
#include "GameCore/Unit/Instance.hpp"
#include "GameEffects/ArgumentProcessor.hpp"
#include "GameEffects/IModifierObject.hpp"
#include "GameEffects/IUnitInterface.hpp"
#include "GameEffects/RequirementParameters.hpp"
#include "GameEffects/TypeInfo.hpp"
#include "GameEffects/TypeInfoArgument.hpp"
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

#include "GameEffects/IRequirementFactory.hpp"
#include "GameEffects/AutoRegister.inl"
#include "GameEffects/Factories/RequirementFactory.inl"
#include "GameEffects/Requirements/UnitFormationClassMatches.hpp"
namespace {
GameEffects::AutoRegister<GameEffects::IRequirementFactory, GameEffects::Factories::RequirementFactory<GameEffects::Requirements::UnitFormationClassMatches>> autoregUnitFormationClassMatches;
}
