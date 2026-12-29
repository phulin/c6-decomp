#include "Civ6/Src/GameCore/Shared/XP1/GameEffects/GameEffects_Requirements_OpponentIsFreeCity.h"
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
#include "Civ6/Src/GameCore/Core/Common/GameEffects/GameEffects_Interfaces_ModifierObject.h"
#include "Civ6/Src/GameCore/XP2/Common/GameEffects/GameEffects_Interfaces_Objects.h"
#include "Civ6/Src/GameCore/XP2/Common/Player_Instance.h"
#include "Civ6/Src/GameCore/XP2/Common/Player_Manager.h"
#include "Civ6/Src/GameCore/XP2/Common/Unit_Instance.h"
#include "au/GameEffects/Requirements/OpponentIsFreeCity.cpp.h"

namespace GameEffects::Requirements {

// Linux XP2 RVA 0x23b6a10
const char * OpponentIsFreeCity::GetTypeName() {
    return "REQUIREMENT_OPPONENT_IS_FREE_CITY";
}

// Linux XP2 RVA 0x23b6a20
void OpponentIsFreeCity::GetTypeInfo(GameEffects::TypeInfo &) {}

// Linux XP2 RVA 0x23b6a30
bool OpponentIsFreeCity::OnInitialize(const GameEffects::RequirementParameters & parameters) {
    const GameEffects::ArgumentProcessor args(parameters);
    const auto * owner = GetContext()->QueryInterface<GameEffects::IPlayerInterface>();
    if (!owner) {
        return false;
    }
    const auto * subject = GetSubject()->TryQueryInterface<GameEffects::IProposedCombatInterface>();
    if (!subject) {
        return false;
    }
    const auto * player = owner->GetPlayer();
    auto state = GameEffects::RequirementState::NeverMet;
    const auto * combat = subject->GetCombat();
    if (combat->PlayerIsAttacking(player->GetID())) {
        if (combat->DefendingDistrict &&
            GameCore::Player::Manager::GetInstance().IsFreeCities(combat->DefendingDistrict->GetOwner())) {
            state = GameEffects::RequirementState::AlwaysMet;
        } else if (combat->DefendingUnit) {
            state = GameCore::Player::Manager::GetInstance().IsFreeCities(combat->DefendingUnit->GetOwner())
                ? GameEffects::RequirementState::AlwaysMet
                : GameEffects::RequirementState::NeverMet;
        }
    } else {
        if (combat->AttackingDistrict &&
            GameCore::Player::Manager::GetInstance().IsFreeCities(combat->AttackingDistrict->GetOwner())) {
            state = GameEffects::RequirementState::AlwaysMet;
        } else if (combat->AttackingUnit) {
            state = GameCore::Player::Manager::GetInstance().IsFreeCities(combat->AttackingUnit->GetOwner())
                ? GameEffects::RequirementState::AlwaysMet
                : GameEffects::RequirementState::NeverMet;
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
GameEffects::AutoRegister<GameEffects::IRequirementFactory, GameEffects::Factories::RequirementFactory<GameEffects::Requirements::OpponentIsFreeCity>> autoregOpponentIsFreeCity;
}
