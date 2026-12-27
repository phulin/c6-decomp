#include "GameEffects/Requirements/CombatResultsAttackingUnitHasTag.hpp"
#include "GameCore/Combat/Results.hpp"
#include "GameCore/Context/Globals.hpp"
#include "GameCore/Tag/Repository.hpp"
#include "GameCore/Types/Functions.hpp"
#include "GameCore/Unit/Instance.hpp"
#include "GameEffects/ArgumentProcessor.hpp"
#include "GameEffects/ICombatResultsInterface.hpp"
#include "GameEffects/IModifierObject.hpp"
#include "GameEffects/RequirementParameters.hpp"
#include "GameEffects/TypeInfo.hpp"
#include "GameEffects/TypeInfoArgument.hpp"
#include "au/GameEffects/Requirements/CombatResultsAttackingUnitHasTag.cpp.h"

namespace GameEffects::Requirements {

// Linux XP2 RVA 0x2377eb0
const char * CombatResultsAttackingUnitHasTag::GetTypeName() { return "REQUIREMENT_COMBAT_RESULTS_ATTACKING_UNIT_HAS_TAG"; }

// Linux XP2 RVA 0x2377ec0
void CombatResultsAttackingUnitHasTag::GetTypeInfo(GameEffects::TypeInfo &) {}

// Linux XP2 RVA 0x2377ed0
bool CombatResultsAttackingUnitHasTag::OnInitialize(const GameEffects::RequirementParameters & parameters) {
    const GameEffects::ArgumentProcessor arguments(parameters);
    const auto tag = arguments.GetStringValue("Tag", "");
    GameEffects::RequirementState state = GameEffects::RequirementState::NeverMet;
    if (const auto * combatResults = GetSubject()->QueryInterface<GameEffects::ICombatResultsInterface>()) {
        if (const auto * attackingUnit = combatResults->GetCombatResults()->GetUnit(GameCore::Combat::MEMBER_ATTACKER)) {
            const auto unitTypeHash = GameCore::Types::GetHash(attackingUnit->GetType());
            state = GameCore::Context::Globals::GetTags()->HasTag(unitTypeHash, tag.c_str())
                ? GameEffects::RequirementState::AlwaysMet
                : GameEffects::RequirementState::NeverMet;
        }
    }
    SetState(state);
    return true;
}

} // namespace GameEffects::Requirements

#include "GameEffects/IRequirementFactory.hpp"
#include "GameEffects/AutoRegister.inl"
#include "GameEffects/Factories/RequirementFactory.inl"
#include "GameEffects/Requirements/CombatResultsAttackingUnitHasTag.hpp"
namespace {
GameEffects::AutoRegister<GameEffects::IRequirementFactory, GameEffects::Factories::RequirementFactory<GameEffects::Requirements::CombatResultsAttackingUnitHasTag>> autoregCombatResultsAttackingUnitHasTag;
}
