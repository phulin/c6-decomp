#include "GameEffects/Requirements/OpponentUnitPromotionClassMatches.hpp"
#include "GameCore/AI/ValueManager.hpp"
#include "GameCore/City/Instance.hpp"
#include "GameCore/Context/Globals.hpp"
#include "GameCore/Definition/District.hpp"
#include "GameCore/Definition/Era.hpp"
#include "GameCore/Definition/Unit.hpp"
#include "GameCore/Definitions/GetUnitDefinitions.hpp"
#include "GameCore/District/Instance.hpp"
#include "GameCore/Map/Improvement/Yields.hpp"
#include "GameCore/Map/Terrain/Builder.hpp"
#include "GameCore/Player/Religion.hpp"
#include "GameCore/Player/Instance.hpp"
#include "GameCore/Tag/Repository.hpp"
#include "GameCore/Unit/Experience.hpp"
#include "GameCore/Unit/Instance.hpp"
#include "GameEffects/ArgumentProcessor.hpp"
#include "GameEffects/IModifierObject.hpp"
#include "GameEffects/IPlayerInterface.hpp"
#include "GameEffects/IProposedCombatInterface.hpp"
#include "GameEffects/Instance.hpp"
#include "GameEffects/Modifiers/DynamicModifier.hpp"
#include "GameEffects/ProposedCombat.hpp"
#include "GameEffects/RequirementParameters.hpp"
#include "GameEffects/TypeInfo.hpp"
#include "GameEffects/TypeInfoArgument.hpp"
#include "au/GameEffects/Requirements/OpponentUnitPromotionClassMatches.cpp.h"

namespace GameEffects::Requirements {

// Linux XP2 RVA 0x237bb80
const char * OpponentUnitPromotionClassMatches::GetTypeName() {
    return "REQUIREMENT_OPPONENT_UNIT_PROMOTION_CLASS_MATCHES";
}

// Linux XP2 RVA 0x237bb90
void OpponentUnitPromotionClassMatches::GetTypeInfo(GameEffects::TypeInfo &) {}

// Linux XP2 RVA 0x237bba0
bool OpponentUnitPromotionClassMatches::OnInitialize(
    const GameEffects::RequirementParameters & parameters) {
    GameEffects::ArgumentProcessor arguments(parameters);
    const auto promotionClass = arguments.GetStringValue("UnitPromotionClass", "");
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
                const auto * actual = definition->GetPromotionClass();
                if (actual && promotionClass == actual) {
                    state = GameEffects::RequirementState::AlwaysMet;
                }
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
#include "GameEffects/Requirements/OpponentUnitPromotionClassMatches.hpp"
namespace {
GameEffects::AutoRegister<GameEffects::IRequirementFactory, GameEffects::Factories::RequirementFactory<GameEffects::Requirements::OpponentUnitPromotionClassMatches>> autoregOpponentUnitPromotionClassMatches;
}
