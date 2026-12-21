#include "GameEffects/Requirements/CombatResultsUnitDied.hpp"
#include "GameCore/Combat/CombatMemberTypes.hpp"
#include "GameCore/Combat/Member.hpp"
#include "GameCore/Combat/Results.hpp"
#include "GameCore/Player/Manager.hpp"
#include "GameEffects/ArgumentProcessor.hpp"
#include "GameEffects/ICombatResultsInterface.hpp"
#include "GameEffects/IModifierObject.hpp"
#include "GameEffects/RequirementParameters.hpp"

namespace GameEffects::Requirements {

// Linux XP2 RVA 0x23b4a70
const char * CombatResultsUnitDied::GetTypeName() {
    return "REQUIREMENT_COMBAT_RESULTS_UNIT_DIED";
}

// Linux XP2 RVA 0x23b4a80
void CombatResultsUnitDied::GetTypeInfo(GameEffects::TypeInfo &) {}

// Linux XP2 RVA 0x23b4a90
bool CombatResultsUnitDied::OnInitialize(const GameEffects::RequirementParameters & parameters) {
    const GameEffects::ArgumentProcessor arguments(parameters);
    const bool onlyBarbs = arguments.GetBooleanValue("OnlyBarbs", false);
    const bool excludeBarbs = arguments.GetBooleanValue("ExcludeBarbs", false);

    GameEffects::RequirementState state = GameEffects::RequirementState::NeverMet;
    if (const auto * combatResultsInterface =
            GetSubject()->QueryInterface<GameEffects::ICombatResultsInterface>()) {
        const auto * results = combatResultsInterface->GetCombatResults();
        const auto * defender = results->GetCombatMember(GameCore::Combat::MEMBER_DEFENDER);
        const auto * attacker = results->GetCombatMember(GameCore::Combat::MEMBER_ATTACKER);
        if (defender->IsUnit() && defender->GetMaxHitPoints() <= defender->GetFinalDamageTo()) {
            bool special = GameCore::Player::Manager::GetInstance().IsBarbarian(defender->GetPlayer());
            if (!special) {
                special = GameCore::Player::Manager::GetInstance().IsFreeCities(defender->GetPlayer());
            }
            const bool excluded = excludeBarbs & special;
            const bool met = (!onlyBarbs | special) ^ excluded;
            state = static_cast<GameEffects::RequirementState>(3 - static_cast<int>(met));
        } else if (attacker->IsUnit() && attacker->GetMaxHitPoints() <= attacker->GetFinalDamageTo()) {
            bool special = GameCore::Player::Manager::GetInstance().IsBarbarian(attacker->GetPlayer());
            if (!special) {
                special = GameCore::Player::Manager::GetInstance().IsFreeCities(attacker->GetPlayer());
            }
            const bool excluded = excludeBarbs & special;
            const bool met = (!onlyBarbs | special) ^ excluded;
            state = static_cast<GameEffects::RequirementState>(3 - static_cast<int>(met));
        }
    }
    SetState(state);
    return true;
}

} // namespace GameEffects::Requirements
