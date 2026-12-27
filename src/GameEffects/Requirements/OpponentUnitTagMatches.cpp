#include "GameEffects/Requirements/OpponentUnitTagMatches.hpp"
#include "GameCore/AI/ValueManager.hpp"
#include "GameCore/City/Instance.hpp"
#include "GameCore/Context/Globals.hpp"
#include "GameCore/Definition/District.hpp"
#include "GameCore/Definition/Era.hpp"
#include "GameCore/Definition/Unit.inl"
#include "GameCore/Definitions/GetUnitDefinitions.hpp"
#include "GameCore/District/Instance.hpp"
#include "GameCore/Map/Improvement/Yields.hpp"
#include "GameCore/Map/Terrain/Builder.hpp"
#include "GameCore/Player/Religion.hpp"
#include "GameCore/Tag/Repository.hpp"
#include "GameCore/Unit/Experience.hpp"
#include "GameCore/Player/Instance.hpp"
#include "GameCore/Unit/Instance.hpp"
#include "GameEffects/ArgumentProcessor.hpp"
#include "GameEffects/Instance.hpp"
#include "GameEffects/IModifierObject.hpp"
#include "GameEffects/IPlayerInterface.hpp"
#include "GameEffects/IProposedCombatInterface.hpp"
#include "GameEffects/Modifiers/DynamicModifier.hpp"
#include "GameEffects/ProposedCombat.hpp"
#include "GameEffects/RequirementParameters.hpp"
#include "GameEffects/TypeInfo.hpp"
#include "GameEffects/TypeInfoArgument.hpp"
#include "au/GameEffects/Requirements/OpponentUnitTagMatches.cpp.h"

namespace GameEffects::Requirements {

// Linux XP2 RVA 0x237bd50
const char * OpponentUnitTagMatches::GetTypeName() {
    return "REQUIREMENT_OPPONENT_UNIT_TAG_MATCHES";
}

// Linux XP2 RVA 0x237bd60
void OpponentUnitTagMatches::GetTypeInfo(GameEffects::TypeInfo &) {}

// Linux XP2 RVA 0x237bd70
bool OpponentUnitTagMatches::OnInitialize(const GameEffects::RequirementParameters & parameters) {
    GameEffects::ArgumentProcessor args(parameters);
    const auto tag = args.GetStringValue("Tag", "");
    auto state = GameEffects::RequirementState::NeverMet;
    auto * playerInterface = GetContext()->QueryInterface<GameEffects::IPlayerInterface>();
    auto * combatInterface = GetSubject()->QueryInterface<GameEffects::IProposedCombatInterface>();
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
                const auto typeHash = definition->GetTypeHash();
                const auto * tags = GameCore::Context::Globals::GetTags();
                state = tags->HasTag(typeHash, tag)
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
#include "GameEffects/Requirements/OpponentUnitTagMatches.hpp"
namespace {
GameEffects::AutoRegister<GameEffects::IRequirementFactory, GameEffects::Factories::RequirementFactory<GameEffects::Requirements::OpponentUnitTagMatches>> autoregOpponentUnitTagMatches;
}
