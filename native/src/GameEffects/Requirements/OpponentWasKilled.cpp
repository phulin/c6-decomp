#include "GameEffects/Requirements/OpponentWasKilled.hpp"
#include "GameCore/AI/ValueManager.hpp"
#include "GameCore/City/Instance.hpp"
#include "GameCore/Context/Globals.hpp"
#include "GameCore/Definition/District.hpp"
#include "GameCore/Definition/Era.hpp"
#include "GameCore/Definition/Unit.hpp"
#include "GameCore/District/Instance.hpp"
#include "GameCore/Map/Improvement/Yields.hpp"
#include "GameCore/Map/Terrain/Builder.hpp"
#include "GameCore/Player/Religion.hpp"
#include "GameCore/Tag/Repository.hpp"
#include "GameCore/Unit/Experience.hpp"
#include "GameEffects/ArgumentProcessor.hpp"
#include "GameEffects/Instance.hpp"
#include "GameEffects/Modifiers/DynamicModifier.hpp"
#include "GameEffects/ProposedCombat.hpp"
#include "GameEffects/RequirementParameters.hpp"
#include "GameEffects/TypeInfo.hpp"
#include "GameEffects/TypeInfoArgument.hpp"
#include "GameEffects/ICombatResultsInterface.hpp"
#include "GameEffects/IPlayerInterface.hpp"
#include "GameCore/Combat/Results.hpp"
#include "GameCore/Unit/Instance.hpp"
#include "GameEffects/IModifierObject.hpp"

namespace GameEffects::Requirements {

// Linux XP2 RVA 0x23b6ce0
const char * OpponentWasKilled::GetTypeName() {
    return "REQUIREMENT_OPPONENT_WAS_KILLED";
}

// Linux XP2 RVA 0x23b6cf0
void OpponentWasKilled::GetTypeInfo(GameEffects::TypeInfo& info) {
    info.CommonName("PlayerIsVictorious");
    info.Description("Is the player in the context the victor in the provided combat results?");
    info.ContextInterface<GameEffects::IPlayerInterface>();
    info.SubjectInterface<GameEffects::ICombatResultsInterface>();
}

// Linux XP2 RVA 0x23b6d20
bool OpponentWasKilled::OnInitialize(const GameEffects::RequirementParameters& parameters) {
    const GameEffects::ArgumentProcessor args(parameters);
    const auto* context = GetContext()->QueryInterface<GameEffects::IPlayerInterface>();
    const auto* subject = GetSubject()->QueryInterface<GameEffects::ICombatResultsInterface>();

    GameEffects::RequirementState state;
    if (context && subject) {
        const auto player = context->GetPlayerId();
        const auto* results = subject->GetCombatResults();
        if (results) {
            const auto* attacker = results->GetUnit(GameCore::Combat::MEMBER_ATTACKER);
            const auto* defender = results->GetUnit(GameCore::Combat::MEMBER_DEFENDER);

            auto defenderOwner = GameCore::PlayerTypes::NO_PLAYER;
            auto attackerOwner = GameCore::PlayerTypes::NO_PLAYER;
            if (attacker) attackerOwner = attacker->GetOwner();
            if (defender) defenderOwner = defender->GetOwner();

            if (defender && attackerOwner == player && defender->IsDead()) {
                state = GameEffects::RequirementState::AlwaysMet;
            } else if (attacker && defenderOwner == player) {
                state = attacker->IsDead() ? GameEffects::RequirementState::AlwaysMet
                                           : GameEffects::RequirementState::NeverMet;
            } else {
                state = GameEffects::RequirementState::NeverMet;
            }
        } else {
            state = GameEffects::RequirementState::NeverMet;
        }
    } else {
        state = GameEffects::RequirementState::NeverMet;
    }
    SetState(state);
    return true;
}

} // namespace GameEffects::Requirements
