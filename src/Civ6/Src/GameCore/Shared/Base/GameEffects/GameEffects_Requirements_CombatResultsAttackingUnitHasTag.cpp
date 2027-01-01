#include "Civ6/Src/GameCore/Shared/Base/GameEffects/GameEffects_Requirements_CombatResultsAttackingUnitHasTag.h"
#include "Civ6/Src/GameCore/XP2/Common/Combat_Results.h"
#include "Civ6/Src/GameCore/Core/Common/Context_Globals.h"
#include "Civ6/Src/GameCore/Shared/Tag_Repository.h"
#include "Civ6/Src/GameCore/XP2/Common/GameCoreTypes_Conversion.h"
#include "Civ6/Src/GameCore/XP2/Common/Unit_Instance.h"
#include "Civ6/Src/GameCore/Core/Common/GameEffects/GameEffects_ArgumentProcessing.h"
#include "Civ6/Src/GameCore/XP2/Common/GameEffects/GameEffects_Interfaces_Objects.h"
#include "Civ6/Src/GameCore/Core/Common/GameEffects/GameEffects_Interfaces_ModifierObject.h"
#include "Civ6/Src/GameCore/Core/Common/GameEffects/GameEffects_Interfaces.h"
#include "Civ6/Src/GameCore/Core/Common/GameEffects/GameEffects_TypeInfo.h"

namespace GameEffects::Requirements {

// Linux XP2 RVA 0x2377eb0
const char * CombatResultsAttackingUnitHasTag::GetTypeName() { return "REQUIREMENT_COMBAT_RESULTS_ATTACKING_UNIT_HAS_TAG"; }

// Linux XP2 RVA 0x2377ec0
void CombatResultsAttackingUnitHasTag::GetTypeInfo(GameEffects::TypeInfo &) {}

// Linux XP2 RVA 0x2377ed0
bool CombatResultsAttackingUnitHasTag::OnInitialize(const GameEffects::RequirementParameters & parameters) {
    GameEffects::ArgumentProcessor args(parameters);
    const auto & pTagString = args.GetStringValue("Tag", "");
    GameEffects::RequirementState state = GameEffects::RequirementState::NeverMet;
    auto * combatInterface = GetSubject()->QueryInterface<GameEffects::ICombatResultsInterface>();
    if (combatInterface) {
        const auto * combat = combatInterface->GetCombatResults();
        const auto * pAttack = combat->GetUnit(GameCore::Combat::MEMBER_ATTACKER);
        if (pAttack) {
            const auto unitType = GameCore::Types::GetHash(pAttack->GetType());
            const auto * tags = GameCore::Context::Globals::GetTags();
            if (tags->HasTag(unitType, pTagString.c_str())) state = GameEffects::RequirementState::AlwaysMet;
        }
    }
    SetState(state);
    return true;
}

} // namespace GameEffects::Requirements

#include "Civ6/Src/GameCore/Core/Common/GameEffects/GameEffects_Interfaces_Factories.h"
#include "Civ6/Src/GameCore/Core/Common/GameEffects/GameEffects_Registry.h"
#include "Civ6/Src/GameCore/Core/Common/GameEffects/GameEffects_Factories_SimpleRequirementFactory.h"
namespace {
GameEffects::AutoRegister<GameEffects::IRequirementFactory, GameEffects::Factories::RequirementFactory<GameEffects::Requirements::CombatResultsAttackingUnitHasTag>> autoregCombatResultsAttackingUnitHasTag;
}
