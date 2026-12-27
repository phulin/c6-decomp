#include "GameEffects/IModifierObject.hpp"
#include "GameEffects/Requirements/OpponentUnitDomainMatches.hpp"
#include "GameCore/AI/ValueManager.hpp"
#include "GameCore/City/Instance.hpp"
#include "GameCore/Context/Globals.hpp"
#include "GameCore/Definition/District.hpp"
#include "GameCore/Definition/DefinitionCollectionWithTypeIndex.hpp"
#include "GameCore/Definition/Era.hpp"
#include "GameCore/Definition/Unit.hpp"
#include "GameCore/Definitions/GetUnitDefinitions.hpp"
#include "GameCore/District/Instance.hpp"
#include "GameCore/Map/Improvement/Yields.hpp"
#include "GameCore/Map/Terrain/Builder.hpp"
#include "GameCore/Player/Religion.hpp"
#include "GameCore/Tag/Repository.hpp"
#include "GameCore/Unit/Experience.hpp"
#include "GameCore/Unit/Instance.hpp"
#include "GameCore/Player/Instance.hpp"
#include "GameEffects/ArgumentProcessor.hpp"
#include "GameEffects/Instance.hpp"
#include "GameEffects/IPlayerInterface.hpp"
#include "GameEffects/IProposedCombatInterface.hpp"
#include "GameEffects/Modifiers/DynamicModifier.hpp"
#include "GameEffects/ProposedCombat.hpp"
#include "GameEffects/RequirementParameters.hpp"
#include "GameEffects/TypeInfo.hpp"
#include "GameEffects/TypeInfoArgument.hpp"
#include "au/GameEffects/Requirements/OpponentUnitDomainMatches.cpp.h"

namespace GameEffects::Requirements {

// Linux XP2 RVA 0x237b9b0
const char * OpponentUnitDomainMatches::GetTypeName() {
    return "REQUIREMENT_OPPONENT_UNIT_DOMAIN_MATCHES";
}

// Linux XP2 RVA 0x237b9c0
void OpponentUnitDomainMatches::GetTypeInfo(GameEffects::TypeInfo &) {}


// Linux XP2 RVA 0x237b9d0
bool OpponentUnitDomainMatches::OnInitialize(const GameEffects::RequirementParameters & parameters) {
    const GameEffects::ArgumentProcessor args(parameters);
    const auto domain = args.GetStringValue("UnitDomain", "");
    const auto * playerInterface = GetContext()->QueryInterface<GameEffects::IPlayerInterface>();
    const auto * combatInterface = GetSubject()->QueryInterface<GameEffects::IProposedCombatInterface>();
    auto state = GameEffects::RequirementState::NeverMet;
    if (playerInterface && combatInterface) {
        const auto * player = playerInterface->GetPlayer();
        const auto * combat = combatInterface->GetCombat();
        const auto * unit = combat->PlayerIsAttacking(player->GetID())
            ? combat->DefendingUnit
            : combat->AttackingUnit;
        if (unit) {
            const auto * definition = GameCore::Definitions::GetUnitDefinitions().At(
                static_cast<uint32_t>(unit->GetType()));
            if (definition) {
                const auto * actualDomain = definition->GetDomain();
                state = actualDomain && domain == actualDomain
                    ? GameEffects::RequirementState::AlwaysMet
                    : GameEffects::RequirementState::NeverMet;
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
#include "GameEffects/Requirements/OpponentUnitDomainMatches.hpp"
namespace {
GameEffects::AutoRegister<GameEffects::IRequirementFactory, GameEffects::Factories::RequirementFactory<GameEffects::Requirements::OpponentUnitDomainMatches>> autoregOpponentUnitDomainMatches;
}
