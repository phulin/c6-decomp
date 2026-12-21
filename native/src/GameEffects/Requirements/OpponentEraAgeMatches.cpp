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
#include "GameCore/Unit/IInstance.hpp"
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
        .ArgumentType("text")
        .DefaultValue("NONE")
        .IsRequired();
    info.ContextInterface<GameEffects::IPlayerInterface>();
    info.SubjectInterface<GameEffects::IProposedCombatInterface>();
    info.SubjectInterface<GameEffects::IGameInterface>();
}

// Linux XP2 RVA 0x23b62b0
bool OpponentEraAgeMatches::OnInitialize(const GameEffects::RequirementParameters& parameters) {
    const GameEffects::ArgumentProcessor args(parameters);
    const auto age = args.GetStringValue("Type", "NONE");
    if (age == "NONE") m_Type = -1;
    else if (age == "DARK") m_Type = -2;
    else if (age == "GOLDEN") m_Type = -3;
    else return false;

    const auto* context = GetContext()->QueryInterface<GameEffects::IPlayerInterface>();
    const auto& subjectObject = GetSubject();
    const auto* subject = subjectObject->QueryInterface<GameEffects::IProposedCombatInterface>();
    GameEffects::RequirementState state;
    if (!context || !subject) {
        state = GameEffects::RequirementState::NeverMet;
        goto set_state;
    }

    {
        const auto* player = context->GetPlayer();
        const auto* combat = subject->GetCombat();
        auto opponent = GameCore::PlayerTypes::NO_PLAYER;
        const GameCore::Unit::IInstance* unit = nullptr;
        if (combat->PlayerIsAttacking(player->GetID())) {
            if (combat->DefendingDistrict) {
                opponent = combat->DefendingDistrict->GetOwner();
                goto opponent_selected;
            }
            unit = combat->DefendingUnit;
            if (!unit) {
                opponent = GameCore::PlayerTypes::NO_PLAYER;
                goto opponent_selected;
            }
            goto unit_owner;
unit_owner:
            opponent = unit->GetOwner();
            goto opponent_selected;
        }
        if (combat->AttackingDistrict) opponent = combat->AttackingDistrict->GetOwner();
        else {
            unit = combat->AttackingUnit;
            if (unit) goto unit_owner;
        }
opponent_selected:

        const auto* game = subjectObject->QueryInterface<GameEffects::IGameInterface>();
        if (!game->GetGame()) {
            state = GameEffects::RequirementState::NeverMet;
            goto set_state;
        }

        const auto& eras = GameCore::Game::Eras::Get();
        if (m_Type == -2 && eras.HasDarkAge(opponent)) {
            state = GameEffects::RequirementState::AlwaysMet;
            goto set_state;
        }
        if (m_Type == -3 && eras.HasGoldenAge(opponent)) {
            state = GameEffects::RequirementState::AlwaysMet;
            goto set_state;
        }
        if (m_Type == -1) {
            if (eras.HasGoldenAge(opponent)) {
                state = GameEffects::RequirementState::NeverMet;
                goto set_state;
            }
            state = eras.HasDarkAge(opponent)
                ? GameEffects::RequirementState::NeverMet
                : GameEffects::RequirementState::AlwaysMet;
            goto set_state;
        }
        state = GameEffects::RequirementState::NeverMet;
    }

set_state:
    SetState(state);
    return true;
}

} // namespace GameEffects::Requirements
