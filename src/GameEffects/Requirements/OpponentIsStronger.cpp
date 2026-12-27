#include "GameEffects/Requirements/OpponentIsStronger.hpp"
#include "GameCore/Definition/DefinitionCollectionWithTypeIndex.hpp"
#include "GameCore/Definition/District.hpp"
#include "GameCore/Definition/Era.hpp"
#include "GameCore/Definition/Unit.inl"
#include "GameCore/District/Instance.hpp"
#include "GameCore/Definitions/GetUnitDefinitions.hpp"
#include "GameCore/Map/Improvement/Yields.hpp"
#include "GameCore/Map/Terrain/Builder.hpp"
#include "GameCore/Player/Instance.hpp"
#include "GameCore/Player/Religion.hpp"
#include "GameCore/Tag/Repository.hpp"
#include "GameCore/Unit/Experience.hpp"
#include "GameCore/Unit/Instance.hpp"
#include "GameEffects/ArgumentProcessor.hpp"
#include "GameEffects/IPlayerInterface.hpp"
#include "GameEffects/IProposedCombatInterface.hpp"
#include "GameEffects/IModifierObject.hpp"
#include "GameEffects/Instance.hpp"
#include "GameEffects/Modifiers/DynamicModifier.hpp"
#include "GameEffects/ProposedCombat.hpp"
#include "GameEffects/RequirementParameters.hpp"
#include "GameEffects/TypeInfo.hpp"
#include "GameEffects/TypeInfoArgument.hpp"
#include "au/GameEffects/Requirements/OpponentIsStronger.cpp.h"

namespace GameEffects::Requirements {

// Linux XP2 RVA 0x237b730
const char * OpponentIsStronger::GetTypeName() {
    return "REQUIREMENT_OPPONENT_IS_STRONGER";
}

// Linux XP2 RVA 0x237b740
void OpponentIsStronger::GetTypeInfo(GameEffects::TypeInfo &) {}

// Linux XP2 RVA 0x237b750
bool OpponentIsStronger::OnInitialize(const RequirementParameters & parameters) {
    const ArgumentProcessor args(parameters);
    RequirementState state = RequirementState::NeverMet;
    const auto * owner = GetContext()->QueryInterface<IPlayerInterface>();
    auto * subject = GetSubject()->QueryInterface<IProposedCombatInterface>();
    if (owner && subject) {
        const auto * player = owner->GetPlayer();
        auto * combat = subject->EditCombat();
        const auto * attackingUnit = combat->AttackingUnit;
        const auto * defendingUnit = combat->DefendingUnit;
        if (attackingUnit && defendingUnit) {
            const auto & unitAttackingDefinitions = GameCore::Definitions::GetUnitDefinitions();
            const auto * attacker = unitAttackingDefinitions.Find(
                static_cast<uint32_t>(attackingUnit->GetType()));
            const auto & unitDefendingDefinitions = GameCore::Definitions::GetUnitDefinitions();
            const auto * defender = unitDefendingDefinitions.Find(
                static_cast<uint32_t>(defendingUnit->GetType()));
            if (combat->PlayerIsAttacking(player->GetID())) {
                if (attacker->GetCombat() < defender->GetCombat()) state = RequirementState::AlwaysMet;
            } else if (attacker->GetCombat() > defender->GetCombat()) {
                state = RequirementState::AlwaysMet;
            }
        }
    }
    SetState(state);
    return true;
}

} // namespace GameEffects::Requirements

#include "GameEffects/IRequirementFactory.hpp"
#include "GameEffects/AutoRegister.inl"
#include "GameEffects/Factories/RequirementFactory.inl"
#include "GameEffects/Requirements/OpponentIsStronger.hpp"
namespace {
GameEffects::AutoRegister<GameEffects::IRequirementFactory, GameEffects::Factories::RequirementFactory<GameEffects::Requirements::OpponentIsStronger>> autoregOpponentIsStronger;
}
