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
    GameEffects::RequirementState state;
    const auto* playerInterface = GetContext()->QueryInterface<GameEffects::IPlayerInterface>();
    const auto* combatInterface = GetSubject()->QueryInterface<GameEffects::ICombatResultsInterface>();
    state = GameEffects::RequirementState::NeverMet;
    if (playerInterface && combatInterface) {
        const GameCore::PlayerTypes playerId = playerInterface->GetPlayerId();
        const auto* results = combatInterface->GetCombatResults();
        if (results) {
            auto* const attackingUnit = results->GetUnit(GameCore::Combat::MEMBER_ATTACKER);
            auto* const defendingUnit = results->GetUnit(GameCore::Combat::MEMBER_DEFENDER);

            GameCore::PlayerTypes defenderId = GameCore::PlayerTypes::NO_PLAYER;
            GameCore::PlayerTypes attackerId = GameCore::PlayerTypes::NO_PLAYER;
            if (attackingUnit) attackerId = attackingUnit->GetOwner();
            if (defendingUnit) defenderId = defendingUnit->GetOwner();

            if (defendingUnit && attackerId == playerId && defendingUnit->IsDead()) {
                state = GameEffects::RequirementState::AlwaysMet;
                goto set_state;
            }
            if (attackingUnit && defenderId == playerId) {
                state = attackingUnit->IsDead() ? GameEffects::RequirementState::AlwaysMet
                                                : GameEffects::RequirementState::NeverMet;
            }
        }
    }
set_state:
    SetState(state);
    return true;
}

} // namespace GameEffects::Requirements
