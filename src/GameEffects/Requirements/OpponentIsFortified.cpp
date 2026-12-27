#include "GameEffects/Requirements/OpponentIsFortified.hpp"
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
#include "au/GameEffects/Requirements/OpponentIsFortified.cpp.h"

namespace GameEffects::Requirements {

// Linux XP2 RVA 0x237b420
const char * OpponentIsFortified::GetTypeName() {
    return "REQUIREMENT_OPPONENT_IS_FORTIFIED";
}

// Linux XP2 RVA 0x237b430
void OpponentIsFortified::GetTypeInfo(GameEffects::TypeInfo &) {}

// Linux XP2 RVA 0x237b440
bool OpponentIsFortified::OnInitialize(const RequirementParameters& parameters) {
    const ArgumentProcessor args(parameters);
    bool met = false;
    const auto* owner = GetContext()->QueryInterface<IPlayerInterface>();
    const auto* subject = GetSubject()->QueryInterface<IProposedCombatInterface>();
    if (owner && subject) {
        const auto* player = owner->GetPlayer();
        const auto* combat = subject->GetCombat();
        met = combat->PlayerIsAttacking(player->GetID()) &&
            combat->DefendingUnit && combat->DefendingUnit->GetFortifyTurns() > 0;
    }
    SetState(met ? RequirementState::AlwaysMet : RequirementState::NeverMet);
    return true;
}

} // namespace GameEffects::Requirements

#include "GameEffects/IRequirementFactory.hpp"
#include "GameEffects/AutoRegister.inl"
#include "GameEffects/Factories/RequirementFactory.inl"
#include "GameEffects/Requirements/OpponentIsFortified.hpp"
namespace {
GameEffects::AutoRegister<GameEffects::IRequirementFactory, GameEffects::Factories::RequirementFactory<GameEffects::Requirements::OpponentIsFortified>> autoregOpponentIsFortified;
}
