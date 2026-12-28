#include "GameEffects/Requirements/OpponentEraAgeMatches.hpp"
#include "GameCore/AI/ValueManager.hpp"
#include "GameCore/City/Instance.hpp"
#include "GameCore/Context/Globals.hpp"
#include "GameCore/Definition/District.hpp"
#include "GameCore/Definition/Era.hpp"
#include "GameCore/Definition/Unit.hpp"
#include "GameCore/District/Instance.hpp"
#include "GameCore/Game/Eras.hpp"
#include "GameCore/Map/Improvement/Yields.hpp"
#include "GameCore/Map/Terrain/Builder.hpp"
#include "GameCore/Player/Religion.hpp"
#include "GameCore/Player/Instance.hpp"
#include "GameCore/Tag/Repository.hpp"
#include "GameCore/Unit/IInstance.inl"
#include "GameCore/Unit/Instance.hpp"
#include "GameCore/Unit/Experience.hpp"
#include "GameEffects/ArgumentProcessor.hpp"
#include "GameEffects/IModifierObject.hpp"
#include "GameEffects/IGameInterface.hpp"
#include "GameEffects/IPlayerInterface.hpp"
#include "GameEffects/IProposedCombatInterface.hpp"
#include "GameEffects/Instance.hpp"
#include "GameEffects/Modifiers/DynamicModifier.hpp"
#include "GameEffects/ProposedCombat.hpp"
#include "GameEffects/RequirementParameters.hpp"
#include "GameEffects/TypeInfo.hpp"
#include "GameEffects/TypeInfoArgument.hpp"
#include "GameEffects/IGameInterface.hpp"
#include "GameEffects/IPlayerInterface.hpp"
#include "GameEffects/IProposedCombatInterface.hpp"
#include "au/GameEffects/Requirements/OpponentEraAgeMatches.cpp.h"

namespace GameEffects::Requirements {

// Linux XP2 RVA 0x23b6220
const char * OpponentEraAgeMatches::GetTypeName() {
    return "REQUIREMENT_OPPONENT_ERA_AGE_MATCHES";
}

// Linux XP2 RVA 0x23b6230
void OpponentEraAgeMatches::GetTypeInfo(GameEffects::TypeInfo& info) {
    info.CommonName("OpponentEraAgeMatches");
    info.Description("Checks whether the opponent is in a Golden or Dark age (or neither)");
    info.Argument("Type")
        .Description("Type of Age: GOLDEN, DARK, NONE")
        .ArgumentType(::GameEffects::ArgumentTypes::TEXT)
        .DefaultValue("NONE")
        .IsRequired();
    info.ContextInterface<GameEffects::IPlayerInterface>();
    info.SubjectInterface<GameEffects::IProposedCombatInterface>();
    info.SubjectInterface<GameEffects::IGameInterface>();
}

// Linux XP2 RVA 0x23b62b0
bool OpponentEraAgeMatches::OnInitialize(const GameEffects::RequirementParameters& parameters) {
    auto state = RequirementState::NeverMet;
    ArgumentProcessor args(parameters);
    const auto age = args.GetStringValue("Type", "NONE");
    if (age == "NONE") m_Type = -1;
    else if (age == "DARK") m_Type = -2;
    else if (age == "GOLDEN") m_Type = -3;
    else return false;

    auto* playerInterface = GetContext()->QueryInterface<IPlayerInterface>();
    const auto& subject = GetSubject();
    auto* combatInterface = subject->QueryInterface<IProposedCombatInterface>();
    if (playerInterface && combatInterface) {
        const auto* player = playerInterface->GetPlayer();
        const auto* combat = combatInterface->GetCombat();
        auto opponent = GameCore::PlayerTypes::NO_PLAYER;
        if (combat->PlayerIsAttacking(player->GetID())) {
            if (combat->DefendingDistrict) {
                opponent = combat->DefendingDistrict->GetOwner();
            } else if (combat->DefendingUnit) {
                opponent = combat->DefendingUnit->GetOwner();
            }
        } else {
            if (combat->AttackingDistrict) {
                opponent = combat->AttackingDistrict->GetOwner();
            } else if (combat->AttackingUnit) {
                opponent = combat->AttackingUnit->GetOwner();
            }
        }

        auto* gameInterface = subject->QueryInterface<IGameInterface>();
        const auto* game = gameInterface->GetGame();
        if (game) {
            const auto& eras = GameCore::Game::Eras::Get();
            if (m_Type == -2 && eras.HasDarkAge(opponent)) {
                state = RequirementState::AlwaysMet;
            } else if (m_Type == -3 && eras.HasGoldenAge(opponent)) {
                state = RequirementState::AlwaysMet;
            } else if (m_Type == -1) {
                if (!eras.HasGoldenAge(opponent) && !eras.HasDarkAge(opponent)) {
                    state = RequirementState::AlwaysMet;
                }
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
#include "GameEffects/Requirements/OpponentEraAgeMatches.hpp"
namespace {
GameEffects::AutoRegister<GameEffects::IRequirementFactory, GameEffects::Factories::RequirementFactory<GameEffects::Requirements::OpponentEraAgeMatches>> autoregOpponentEraAgeMatches;
}
