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
#include "GameCore/Combat/Results.inl"
#include "GameCore/Unit/IInstance.inl"
#include "GameCore/Unit/Instance.hpp"
#include "GameEffects/IModifierObject.hpp"
#include "au/GameEffects/Requirements/OpponentWasKilled.cpp.h"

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
    ArgumentProcessor args(parameters);
    RequirementState state = RequirementState::NeverMet;
    auto* playerInterface = GetContext()->QueryInterface<IPlayerInterface>();
    auto* combatInterface = GetSubject()->QueryInterface<ICombatResultsInterface>();
    if (playerInterface && combatInterface) {
        auto playerId = playerInterface->GetPlayerId();
        const auto* results = combatInterface->GetCombatResults();
        if (results) {
            auto* const attackingUnit = results->GetUnit(GameCore::Combat::MEMBER_ATTACKER);
            auto* const defendingUnit = results->GetUnit(GameCore::Combat::MEMBER_DEFENDER);
            auto attackerId = attackingUnit ? attackingUnit->GetOwner() : GameCore::PlayerTypes::NO_PLAYER;
            auto defenderId = defendingUnit ? defendingUnit->GetOwner() : GameCore::PlayerTypes::NO_PLAYER;

            if (attackerId == playerId && defendingUnit && defendingUnit->IsDead()) {
                state = RequirementState::AlwaysMet;
            } else if (defenderId == playerId && attackingUnit && attackingUnit->IsDead()) {
                state = RequirementState::AlwaysMet;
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
#include "GameEffects/Requirements/OpponentWasKilled.hpp"
namespace {
GameEffects::AutoRegister<GameEffects::IRequirementFactory, GameEffects::Factories::RequirementFactory<GameEffects::Requirements::OpponentWasKilled>> autoregOpponentWasKilled;
}
