#include "GameEffects/Requirements/PlayerIsAttacking.hpp"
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
#include "au/GameEffects/Requirements/PlayerIsAttacking.cpp.h"

namespace GameEffects::Requirements {

// Linux XP2 RVA 0x2385df0
const char * PlayerIsAttacking::GetTypeName() { return "REQUIREMENT_PLAYER_IS_ATTACKING"; }

// Linux XP2 RVA 0x2385e00
void PlayerIsAttacking::GetTypeInfo(GameEffects::TypeInfo &) {}

// Linux XP2 RVA 0x2385e10
bool PlayerIsAttacking::OnInitialize(const RequirementParameters&) {
    const auto* owner = GetContext()->QueryInterface<IPlayerInterface>();
    const auto* subject = GetSubject()->QueryInterface<IProposedCombatInterface>();
    bool met = false;
    if (owner && subject) {
        const auto* player = owner->GetPlayer();
        const auto* combat = subject->GetCombat();
        met = combat->PlayerIsAttacking(player->GetID());
    }
    SetState(met ? RequirementState::AlwaysMet : RequirementState::NeverMet);
    return true;
}

} // namespace GameEffects::Requirements

#include "GameEffects/IRequirementFactory.hpp"
#include "GameEffects/AutoRegister.inl"
#include "GameEffects/Factories/RequirementFactory.inl"
#include "GameEffects/Requirements/PlayerIsAttacking.hpp"
namespace {
GameEffects::AutoRegister<GameEffects::IRequirementFactory, GameEffects::Factories::RequirementFactory<GameEffects::Requirements::PlayerIsAttacking>> autoregPlayerIsAttacking;
}
