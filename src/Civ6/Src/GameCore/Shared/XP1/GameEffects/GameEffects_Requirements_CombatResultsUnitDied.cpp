#include "Civ6/Src/GameCore/Shared/XP1/GameEffects/GameEffects_Requirements_CombatResultsUnitDied.h"
#include "Civ6/Src/GameCore/XP2/Common/Combat_Results.h"
#include "Civ6/Src/GameCore/XP2/Common/Combat_Results.parts/Member.inl"
#include "Civ6/Src/GameCore/XP2/Common/Player_Manager.h"
#include "Civ6/Src/GameCore/Core/Common/GameEffects/GameEffects_ArgumentProcessing.h"
#include "Civ6/Src/GameCore/XP2/Common/GameEffects/GameEffects_Interfaces_Objects.h"
#include "Civ6/Src/GameCore/Core/Common/GameEffects/GameEffects_Interfaces_ModifierObject.h"
#include "Civ6/Src/GameCore/Core/Common/GameEffects/GameEffects_Interfaces.h"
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

#include "Civ6/Src/GameCore/Core/Common/GameEffects/GameEffects_Interfaces_Factories.h"
#include "Civ6/Src/GameCore/Core/Common/GameEffects/GameEffects_Registry.parts/AutoRegister.inl"
#include "Civ6/Src/GameCore/Core/Common/GameEffects/GameEffects_Factories_SimpleRequirementFactory.parts/RequirementFactory.inl"
namespace {
GameEffects::AutoRegister<GameEffects::IRequirementFactory, GameEffects::Factories::RequirementFactory<GameEffects::Requirements::CombatResultsUnitDied>> autoregCombatResultsUnitDied;
}
