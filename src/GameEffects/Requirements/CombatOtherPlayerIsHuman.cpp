#include "GameEffects/Requirements/CombatOtherPlayerIsHuman.hpp"
#include "GameCore/Context/Globals.hpp"
#include "GameCore/District/Instance.hpp"
#include "GameCore/Player/Instance.hpp"
#include "GameCore/Unit/Instance.hpp"
#include "GameEffects/IModifierObject.hpp"
#include "GameEffects/IPlayerInterface.hpp"
#include "GameEffects/IProposedCombatInterface.hpp"
#include "GameEffects/ProposedCombat.hpp"
#include "GameEffects/RequirementParameters.hpp"
#include "GameEffects/TypeInfo.hpp"
#include "GameEffects/TypeInfoArgument.hpp"
#include "au/GameEffects/Requirements/CombatOtherPlayerIsHuman.cpp.h"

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

#include "GameEffects/IRequirementFactory.hpp"
#include "GameEffects/AutoRegister.inl"
#include "GameEffects/Factories/RequirementFactory.inl"
#include "GameEffects/Requirements/CombatOtherPlayerIsHuman.hpp"
namespace {
GameEffects::AutoRegister<GameEffects::IRequirementFactory, GameEffects::Factories::RequirementFactory<GameEffects::Requirements::CombatOtherPlayerIsHuman>> autoregCombatOtherPlayerIsHuman;
}
