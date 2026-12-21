#include "GameEffects/Requirements/OpponentIsStronger.hpp"
#include "GameCore/Definition/DefinitionCollectionWithTypeIndex.hpp"
#include "GameCore/Definition/District.hpp"
#include "GameCore/Definition/Era.hpp"
#include "GameCore/Definition/Unit.hpp"
#include "GameCore/District/Instance.hpp"
#include "GameCore/Definitions/GetUnitDefinitions.hpp"
#include "GameCore/Map/Improvement/Yields.hpp"
#include "GameCore/Map/Terrain/Builder.hpp"
#include "GameCore/Player/Instance.hpp"
#include "GameCore/Player/Religion.hpp"
#include "GameCore/Tag/Repository.hpp"
#include "GameCore/Unit/Experience.hpp"
#include "GameCore/Unit/Instance.hpp"
#include "GameEffects/ArgumentProcessor.hpp"
#include "GameEffects/IPlayerInterface.hpp"
#include "GameEffects/IProposedCombatInterface.hpp"
#include "GameEffects/IModifierObject.hpp"
#include "GameEffects/Instance.hpp"
#include "GameEffects/Modifiers/DynamicModifier.hpp"
#include "GameEffects/ProposedCombat.hpp"
#include "GameEffects/RequirementParameters.hpp"
#include "GameEffects/TypeInfo.hpp"
#include "GameEffects/TypeInfoArgument.hpp"

namespace GameEffects::Requirements {

// Linux XP2 RVA 0x237b730
const char * OpponentIsStronger::GetTypeName() {
    return "REQUIREMENT_OPPONENT_IS_STRONGER";
}

// Linux XP2 RVA 0x237b740
void OpponentIsStronger::GetTypeInfo(GameEffects::TypeInfo &) {}

// Linux XP2 RVA 0x237b750
bool OpponentIsStronger::OnInitialize(const RequirementParameters & parameters) {
    const ArgumentProcessor args(parameters);
    const auto * owner = GetContext()->QueryInterface<IPlayerInterface>();
    auto * subject = GetSubject()->QueryInterface<IProposedCombatInterface>();
    auto state = static_cast<int>(RequirementState::NeverMet);
    if (owner && subject) {
        const auto * player = owner->GetPlayer();
        auto * combat = subject->EditCombat();
        const auto * attackingUnit = combat->AttackingUnit;
        const auto * defendingUnit = combat->DefendingUnit;
        if (attackingUnit && defendingUnit) {
            const auto * attacker = GameCore::Definitions::GetUnitDefinitions().Find(
                static_cast<uint32_t>(attackingUnit->GetType()));
            const auto * defender = GameCore::Definitions::GetUnitDefinitions().Find(
                static_cast<uint32_t>(defendingUnit->GetType()));
            const bool attacking = combat->PlayerIsAttacking(player->GetID());
            const int attackerCombat = attacker->GetCombat();
            const int defenderCombat = defender->GetCombat();
            if (attacking) {
                if (attackerCombat < defenderCombat) state = static_cast<int>(RequirementState::AlwaysMet);
            } else if (attackerCombat > defenderCombat) {
                state = static_cast<int>(RequirementState::AlwaysMet);
            }
        }
    }
    SetState(static_cast<RequirementState>(state));
    return true;
}

} // namespace GameEffects::Requirements
