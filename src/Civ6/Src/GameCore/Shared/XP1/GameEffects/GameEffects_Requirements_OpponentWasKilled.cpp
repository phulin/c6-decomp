#include "Civ6/Src/GameCore/Shared/XP1/GameEffects/GameEffects_Requirements_OpponentWasKilled.h"
#include "Civ6/Src/GameCore/XP2/Common/AI/Value_Manager.h"
#include "Civ6/Src/GameCore/XP2/Common/City_Instance.h"
#include "Civ6/Src/GameCore/Core/Common/Context_Globals.h"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_District.h"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_Era.h"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_Unit.h"
#include "Civ6/Src/GameCore/XP2/Common/District_Instance.h"
#include "Civ6/Src/GameCore/XP2/Common/Improvement_Yields.h"
#include "Civ6/Src/GameCore/XP2/Common/MapGen/Terrain_Builder.h"
#include "Civ6/Src/GameCore/XP2/Common/Player_Religion.h"
#include "Civ6/Src/GameCore/Shared/Tag_Repository.h"
#include "Civ6/Src/GameCore/XP2/Common/Unit_Experience.h"
#include "Civ6/Src/GameCore/Core/Common/GameEffects/GameEffects_ArgumentProcessing.h"
#include "Civ6/Src/GameCore/Core/Common/GameEffects/GameEffects_Instance.h"
#include "Civ6/Src/GameCore/Core/Common/GameEffects/GameEffects_Modifiers_DynamicModifier.h"
#include "Civ6/Src/GameCore/XP2/Common/GameEffects/GameEffects_CombatProposals.h"
#include "Civ6/Src/GameCore/Core/Common/GameEffects/GameEffects_Interfaces.h"
#include "Civ6/Src/GameCore/Core/Common/GameEffects/GameEffects_TypeInfo.h"
#include "Civ6/Src/GameCore/XP2/Common/GameEffects/GameEffects_Interfaces_Objects.h"
#include "Civ6/Src/GameCore/XP2/Common/Combat_Results.parts/Results.inl"
#include "Civ6/Src/GameCore/Core/Common/Unit_IInstance.parts/IInstance.inl"
#include "Civ6/Src/GameCore/XP2/Common/Unit_Instance.h"
#include "Civ6/Src/GameCore/Core/Common/GameEffects/GameEffects_Interfaces_ModifierObject.h"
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

#include "Civ6/Src/GameCore/Core/Common/GameEffects/GameEffects_Interfaces_Factories.h"
#include "Civ6/Src/GameCore/Core/Common/GameEffects/GameEffects_Registry.parts/AutoRegister.inl"
#include "Civ6/Src/GameCore/Core/Common/GameEffects/GameEffects_Factories_SimpleRequirementFactory.parts/RequirementFactory.inl"
namespace {
GameEffects::AutoRegister<GameEffects::IRequirementFactory, GameEffects::Factories::RequirementFactory<GameEffects::Requirements::OpponentWasKilled>> autoregOpponentWasKilled;
}
