#include "Civ6/Src/GameCore/Shared/Base/GameEffects/GameEffects_Requirements_CombatResultsAttackingUnitHasTag.h"
#include "Civ6/Src/GameCore/XP2/Common/Combat_Results.h"
#include "Civ6/Src/GameCore/Core/Common/Context_Globals.h"
#include "Civ6/Src/GameCore/Shared/Tag_Repository.h"
#include "Reconstruction/inc/GameCore/Types/Functions.hpp"
#include "Civ6/Src/GameCore/XP2/Common/Unit_Instance.h"
#include "Civ6/Src/GameCore/Core/Common/GameEffects/GameEffects_ArgumentProcessing.h"
#include "Civ6/Src/GameCore/XP2/Common/GameEffects/GameEffects_Interfaces_Objects.h"
#include "Civ6/Src/GameCore/Core/Common/GameEffects/GameEffects_Interfaces_ModifierObject.h"
#include "Civ6/Src/GameCore/Core/Common/GameEffects/GameEffects_Interfaces.h"
#include "Civ6/Src/GameCore/Core/Common/GameEffects/GameEffects_TypeInfo.h"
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

#include "Civ6/Src/GameCore/Core/Common/GameEffects/GameEffects_Interfaces_Factories.h"
#include "Civ6/Src/GameCore/Core/Common/GameEffects/GameEffects_Registry.parts/AutoRegister.inl"
#include "Civ6/Src/GameCore/Core/Common/GameEffects/GameEffects_Factories_SimpleRequirementFactory.parts/RequirementFactory.inl"
namespace {
GameEffects::AutoRegister<GameEffects::IRequirementFactory, GameEffects::Factories::RequirementFactory<GameEffects::Requirements::CombatResultsAttackingUnitHasTag>> autoregCombatResultsAttackingUnitHasTag;
}
