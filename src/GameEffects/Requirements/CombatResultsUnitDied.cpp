#include "GameEffects/Requirements/CombatResultsUnitDied.hpp"
#include "GameCore/Combat/CombatMemberTypes.hpp"
#include "GameCore/Combat/Member.inl"
#include "GameCore/Combat/Results.hpp"
#include "GameCore/Player/Manager.hpp"
#include "GameEffects/ArgumentProcessor.hpp"
#include "GameEffects/ICombatResultsInterface.hpp"
#include "GameEffects/IModifierObject.hpp"
#include "GameEffects/RequirementParameters.hpp"
#include "au/GameEffects/Requirements/CombatResultsUnitDied.cpp.h"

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
    auto * combatResultsInterface = GetSubject()->QueryInterface<GameEffects::ICombatResultsInterface>();
    if (combatResultsInterface) {
        const auto * results = combatResultsInterface->GetCombatResults();
        const GameCore::Combat::Member * defender;
        const GameCore::Combat::Member * attacker;
        defender = results->GetCombatMember(GameCore::Combat::MEMBER_DEFENDER);
        attacker = results->GetCombatMember(GameCore::Combat::MEMBER_ATTACKER);
        if (defender->IsUnit() && defender->GetMaxHitPoints() <= defender->GetFinalDamageTo()) {
            state = GameEffects::RequirementState::AlwaysMet;
            const bool isBarb = GameCore::Player::Manager::GetInstance().IsBarbarian(defender->GetPlayer()) ||
                                GameCore::Player::Manager::GetInstance().IsFreeCities(defender->GetPlayer());
            if ((excludeBarbs && isBarb) || (onlyBarbs && !isBarb)) {
                state = GameEffects::RequirementState::NeverMet;
            }
        } else if (attacker->IsUnit() && attacker->GetMaxHitPoints() <= attacker->GetFinalDamageTo()) {
            state = GameEffects::RequirementState::AlwaysMet;
            const bool isBarb = GameCore::Player::Manager::GetInstance().IsBarbarian(attacker->GetPlayer()) ||
                                GameCore::Player::Manager::GetInstance().IsFreeCities(attacker->GetPlayer());
            if ((excludeBarbs && isBarb) || (onlyBarbs && !isBarb)) {
                state = GameEffects::RequirementState::NeverMet;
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
#include "GameEffects/Requirements/CombatResultsUnitDied.hpp"
namespace {
GameEffects::AutoRegister<GameEffects::IRequirementFactory, GameEffects::Factories::RequirementFactory<GameEffects::Requirements::CombatResultsUnitDied>> autoregCombatResultsUnitDied;
}
