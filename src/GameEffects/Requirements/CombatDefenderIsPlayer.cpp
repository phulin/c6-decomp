#include "GameEffects/Requirements/CombatDefenderIsPlayer.hpp"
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
#include "GameEffects/IModifierObject.hpp"
#include "GameEffects/IPlayerInterface.hpp"
#include "GameCore/Player/Instance.hpp"
#include "GameEffects/IProposedCombatInterface.hpp"
#include "GameCore/Unit/Instance.hpp"
#include "au/GameEffects/Requirements/CombatDefenderIsPlayer.cpp.h"

namespace GameEffects::Requirements {

// Linux XP2 RVA 0x23b4820
const char * CombatDefenderIsPlayer::GetTypeName() {
    return "REQUIREMENT_COMBAT_DEFENDER_IS_PLAYER";
}

// Linux XP2 RVA 0x23b4830
void CombatDefenderIsPlayer::GetTypeInfo(GameEffects::TypeInfo &) {}

// Linux XP2 RVA 0x23b4840
bool CombatDefenderIsPlayer::OnInitialize(const RequirementParameters&) {
    RequirementState state = RequirementState::NeverMet;
    auto* playerInterface = GetContext()->QueryInterface<IPlayerInterface>();
    auto* combatInterface = GetSubject()->QueryInterface<IProposedCombatInterface>();
    if (playerInterface && combatInterface) {
        auto* player = playerInterface->EditPlayer();
        const auto* combat = combatInterface->GetCombat();
        if (player && combat && (combat->DefendingUnit || combat->DefendingDistrict)) {
            const auto owner = combat->DefendingUnit
                ? combat->DefendingUnit->GetOwner()
                : combat->DefendingDistrict->GetOwner();
            if (owner == player->GetID())
                state = RequirementState::AlwaysMet;
        }
    }
    SetState(state);
    return true;
}

} // namespace GameEffects::Requirements

#include "GameEffects/IRequirementFactory.hpp"
#include "GameEffects/AutoRegister.inl"
#include "GameEffects/Factories/RequirementFactory.inl"
#include "GameEffects/Requirements/CombatDefenderIsPlayer.hpp"
namespace {
GameEffects::AutoRegister<GameEffects::IRequirementFactory, GameEffects::Factories::RequirementFactory<GameEffects::Requirements::CombatDefenderIsPlayer>> autoregCombatDefenderIsPlayer;
}
