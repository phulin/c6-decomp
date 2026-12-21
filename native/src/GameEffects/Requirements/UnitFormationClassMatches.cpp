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

namespace GameEffects::Requirements {

// Linux XP2 RVA 0x2396b20
const char * UnitFormationClassMatches::GetTypeName() { return "REQUIREMENT_UNIT_FORMATION_CLASS_MATCHES"; }

// Linux XP2 RVA 0x2396b30
void UnitFormationClassMatches::GetTypeInfo(GameEffects::TypeInfo &) {}

// Linux XP2 RVA 0x2396b40
bool UnitFormationClassMatches::OnInitialize(const GameEffects::RequirementParameters & parameters) {
    GameEffects::ArgumentProcessor arguments(parameters);
    const auto expected = arguments.GetStringValue("UnitFormationClass", "");
    const auto * view = GetSubject()->QueryInterface<GameEffects::IUnitInterface>();
    const auto * unit = view ? view->GetUnit() : nullptr;
    auto state = GameEffects::RequirementState::NeverMet;
    if (unit) {
        const auto * definition = GameCore::Definitions::GetUnitDefinitions().At(
            static_cast<uint32_t>(unit->GetType()));
        if (definition) {
            const auto * actual = definition->GetFormationClass();
            if (actual && expected == actual) state = GameEffects::RequirementState::AlwaysMet;
        }
    }
    SetState(state);
    return true;
}

} // namespace GameEffects::Requirements
