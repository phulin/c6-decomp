#include "Civ6/Src/GameCore/Shared/Base/GameEffects/GameEffects_Requirements_CombatOtherPlayerIsHuman.h"
#include "Civ6/Src/GameCore/Core/Common/Context_Globals.h"
#include "Civ6/Src/GameCore/XP2/Common/District_Instance.h"
#include "Civ6/Src/GameCore/XP2/Common/Player_Instance.h"
#include "Civ6/Src/GameCore/XP2/Common/Unit_Instance.h"
#include "Civ6/Src/GameCore/Core/Common/GameEffects/GameEffects_Interfaces_ModifierObject.h"
#include "Civ6/Src/GameCore/XP2/Common/GameEffects/GameEffects_Interfaces_Objects.h"
#include "Civ6/Src/GameCore/XP2/Common/GameEffects/GameEffects_CombatProposals.h"
#include "Civ6/Src/GameCore/Core/Common/GameEffects/GameEffects_Interfaces.h"
#include "Civ6/Src/GameCore/Core/Common/GameEffects/GameEffects_TypeInfo.h"

namespace GameEffects::Requirements {

// Linux XP2 RVA 0x2377d10
const char * CombatOtherPlayerIsHuman::GetTypeName() { return "REQUIREMENT_COMBAT_OTHER_PLAYER_IS_HUMAN"; }

// Linux XP2 RVA 0x2377d20
void CombatOtherPlayerIsHuman::GetTypeInfo(GameEffects::TypeInfo &) {}

// Linux XP2 RVA 0x2377d30
bool CombatOtherPlayerIsHuman::OnInitialize(const GameEffects::RequirementParameters &) {
    return true;
}

// Linux XP2 RVA 0x2377d60
RequirementState CombatOtherPlayerIsHuman::Test() {
    auto state = RequirementState::NotMet;
    auto* ownerPlayerInterface = GetContext()->QueryInterface<IPlayerInterface>();
    auto* combatInterface = GetSubject()->QueryInterface<IProposedCombatInterface>();
    if (ownerPlayerInterface && combatInterface) {
        const auto* ownerPlayer = ownerPlayerInterface->GetPlayer();
        const auto* combat = combatInterface->GetCombat();
        auto otherPlayer = GameCore::PlayerTypes::NO_PLAYER;
        if (ownerPlayer && combat) {
            if ((combat->AttackingDistrict && combat->AttackingDistrict->GetOwner() == ownerPlayer->GetID()) ||
                (combat->AttackingUnit && combat->AttackingUnit->GetOwner() == ownerPlayer->GetID())) {
                otherPlayer = combat->DefendingDistrict ? combat->DefendingDistrict->GetOwner() :
                    (combat->DefendingUnit ? combat->DefendingUnit->GetOwner() : GameCore::PlayerTypes::NO_PLAYER);
            } else if ((combat->DefendingDistrict && combat->DefendingDistrict->GetOwner() == ownerPlayer->GetID()) ||
                       (combat->DefendingUnit && combat->DefendingUnit->GetOwner() == ownerPlayer->GetID())) {
                otherPlayer = combat->AttackingDistrict ? combat->AttackingDistrict->GetOwner() :
                    (combat->AttackingUnit ? combat->AttackingUnit->GetOwner() : GameCore::PlayerTypes::NO_PLAYER);
            }
        }
        if (otherPlayer != GameCore::PlayerTypes::NO_PLAYER &&
            GameCore::Context::Globals::GetPlayer(otherPlayer).IsValid() &&
            GameCore::Context::Globals::GetPlayer(otherPlayer).IsHuman()) {
            state = RequirementState::Met;
        }
    }
    return state;
}

} // namespace GameEffects::Requirements

#include "Civ6/Src/GameCore/Core/Common/GameEffects/GameEffects_Interfaces_Factories.h"
#include "Civ6/Src/GameCore/Core/Common/GameEffects/GameEffects_Registry.h"
#include "Civ6/Src/GameCore/Core/Common/GameEffects/GameEffects_Factories_SimpleRequirementFactory.h"
namespace {
GameEffects::AutoRegister<GameEffects::IRequirementFactory, GameEffects::Factories::RequirementFactory<GameEffects::Requirements::CombatOtherPlayerIsHuman>> autoregCombatOtherPlayerIsHuman;
}

namespace GameEffects::Requirements {

CombatOtherPlayerIsHuman::~CombatOtherPlayerIsHuman() {}

} // namespace GameEffects::Requirements
