#include "Civ6/Src/GameCore/Shared/XP1/GameEffects/GameEffects_Requirements_OpponentIsMinorCiv.h"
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
#include "au/GameEffects/Requirements/OpponentIsMinorCiv.cpp.h"

namespace GameEffects::Requirements {

// Linux XP2 RVA 0x23b6ba0
const char * OpponentIsMinorCiv::GetTypeName() {
    return "REQUIREMENT_OPPONENT_IS_MINOR_CIV";
}

// Linux XP2 RVA 0x23b6bb0
void OpponentIsMinorCiv::GetTypeInfo(GameEffects::TypeInfo &) {}

// Linux XP2 RVA 0x23b6bc0
bool OpponentIsMinorCiv::OnInitialize(const GameEffects::RequirementParameters &) {
    auto state = GameEffects::RequirementState::NeverMet;
    const auto * owner = GetContext()->QueryInterface<GameEffects::IPlayerInterface>();
    const auto * subject = GetSubject()->QueryInterface<GameEffects::IProposedCombatInterface>();
    if (owner && subject) {
        const auto * player = owner->GetPlayer();
        const auto * combat = subject->GetCombat();
        const bool attacking = combat->PlayerIsAttacking(player->GetID());
        if (attacking) {
            if (combat->DefendingDistrict &&
                GameCore::Player::Manager::GetInstance().IsMinor(combat->DefendingDistrict->GetOwner())) {
                state = GameEffects::RequirementState::AlwaysMet;
            } else if (combat->DefendingUnit) {
                state = GameCore::Player::Manager::GetInstance().IsMinor(combat->DefendingUnit->GetOwner())
                    ? GameEffects::RequirementState::AlwaysMet
                    : GameEffects::RequirementState::NeverMet;
            }
        } else {
            if (combat->AttackingDistrict &&
                GameCore::Player::Manager::GetInstance().IsMinor(combat->AttackingDistrict->GetOwner())) {
                state = GameEffects::RequirementState::AlwaysMet;
            } else if (combat->AttackingUnit) {
                state = GameCore::Player::Manager::GetInstance().IsMinor(combat->AttackingUnit->GetOwner())
                    ? GameEffects::RequirementState::AlwaysMet
                    : GameEffects::RequirementState::NeverMet;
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
GameEffects::AutoRegister<GameEffects::IRequirementFactory, GameEffects::Factories::RequirementFactory<GameEffects::Requirements::OpponentIsMinorCiv>> autoregOpponentIsMinorCiv;
}
