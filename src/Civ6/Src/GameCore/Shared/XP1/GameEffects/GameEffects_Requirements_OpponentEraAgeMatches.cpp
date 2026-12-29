#include "Civ6/Src/GameCore/Shared/XP1/GameEffects/GameEffects_Requirements_OpponentEraAgeMatches.h"
#include "Civ6/Src/GameCore/XP2/Common/AI/Value_Manager.h"
#include "Civ6/Src/GameCore/XP2/Common/City_Instance.h"
#include "Civ6/Src/GameCore/Core/Common/Context_Globals.h"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_District.h"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_Era.h"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_Unit.h"
#include "Civ6/Src/GameCore/XP2/Common/District_Instance.h"
#include "Civ6/Src/GameCore/XP2/Common/Game_Eras.h"
#include "Civ6/Src/GameCore/XP2/Common/Improvement_Yields.h"
#include "Civ6/Src/GameCore/XP2/Common/MapGen/Terrain_Builder.h"
#include "Civ6/Src/GameCore/XP2/Common/Player_Religion.h"
#include "Civ6/Src/GameCore/XP2/Common/Player_Instance.h"
#include "Civ6/Src/GameCore/Shared/Tag_Repository.h"
#include "Civ6/Src/GameCore/Core/Common/Unit_IInstance.parts/IInstance.inl"
#include "Civ6/Src/GameCore/XP2/Common/Unit_Instance.h"
#include "Civ6/Src/GameCore/XP2/Common/Unit_Experience.h"
#include "Civ6/Src/GameCore/Core/Common/GameEffects/GameEffects_ArgumentProcessing.h"
#include "Civ6/Src/GameCore/Core/Common/GameEffects/GameEffects_Interfaces_ModifierObject.h"
#include "Civ6/Src/GameCore/XP2/Common/GameEffects/GameEffects_Interfaces_Objects.h"
#include "Civ6/Src/GameCore/Core/Common/GameEffects/GameEffects_Instance.h"
#include "Civ6/Src/GameCore/Core/Common/GameEffects/GameEffects_Modifiers_DynamicModifier.h"
#include "Civ6/Src/GameCore/XP2/Common/GameEffects/GameEffects_CombatProposals.h"
#include "Civ6/Src/GameCore/Core/Common/GameEffects/GameEffects_Interfaces.h"
#include "Civ6/Src/GameCore/Core/Common/GameEffects/GameEffects_TypeInfo.h"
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

#include "Civ6/Src/GameCore/Core/Common/GameEffects/GameEffects_Interfaces_Factories.h"
#include "Civ6/Src/GameCore/Core/Common/GameEffects/GameEffects_Registry.parts/AutoRegister.inl"
#include "Civ6/Src/GameCore/Core/Common/GameEffects/GameEffects_Factories_SimpleRequirementFactory.parts/RequirementFactory.inl"
namespace {
GameEffects::AutoRegister<GameEffects::IRequirementFactory, GameEffects::Factories::RequirementFactory<GameEffects::Requirements::OpponentEraAgeMatches>> autoregOpponentEraAgeMatches;
}
