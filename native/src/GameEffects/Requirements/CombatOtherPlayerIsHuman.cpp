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

namespace GameEffects::Requirements {

// Linux XP2 RVA 0x2377d10
const char * CombatOtherPlayerIsHuman::GetTypeName() { return "REQUIREMENT_COMBAT_OTHER_PLAYER_IS_HUMAN"; }

// Linux XP2 RVA 0x2377d20
void CombatOtherPlayerIsHuman::GetTypeInfo(GameEffects::TypeInfo &) {}

// Linux XP2 RVA 0x2377d30
bool CombatOtherPlayerIsHuman::OnInitialize(const GameEffects::RequirementParameters &) {
    return true;
}

// Linux XP2 RVA 0x2377d40
CombatOtherPlayerIsHuman::~CombatOtherPlayerIsHuman() = default;

// Linux XP2 RVA 0x2377d60
RequirementState CombatOtherPlayerIsHuman::Test() {
    const auto* context = GetContext()->QueryInterface<IPlayerInterface>();
    const auto* subject = GetSubject()->QueryInterface<IProposedCombatInterface>();
    if (context && subject) {
        const auto* player = context->GetPlayer();
        const auto* combat = subject->GetCombat();
        if (player && combat) {
            auto other = GameCore::PlayerTypes::NO_PLAYER;
            if ((combat->AttackingDistrict && combat->AttackingDistrict->GetOwner() == player->GetID()) ||
                (combat->AttackingUnit && combat->AttackingUnit->GetOwner() == player->GetID())) {
                if (combat->DefendingDistrict) other = combat->DefendingDistrict->GetOwner();
                else if (combat->DefendingUnit) other = combat->DefendingUnit->GetOwner();
            } else if ((combat->DefendingDistrict && combat->DefendingDistrict->GetOwner() == player->GetID()) ||
                       (combat->DefendingUnit && combat->DefendingUnit->GetOwner() == player->GetID())) {
                if (combat->AttackingDistrict) other = combat->AttackingDistrict->GetOwner();
                else if (combat->AttackingUnit) other = combat->AttackingUnit->GetOwner();
            }
            if (other != GameCore::PlayerTypes::NO_PLAYER &&
                GameCore::Context::Globals::GetPlayer(other).IsValid() &&
                GameCore::Context::Globals::GetPlayer(other).IsHuman())
                return RequirementState::Met;
        }
    }
    return RequirementState::NotMet;
}

} // namespace GameEffects::Requirements
