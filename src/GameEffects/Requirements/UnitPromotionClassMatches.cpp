#include "GameEffects/Requirements/UnitPromotionClassMatches.hpp"
#include "GameCore/Definition/DefinitionCollectionWithTypeIndex.inl"
#include "GameCore/Definition/Unit.hpp"
#include "GameCore/Definitions/GetUnitDefinitions.hpp"
#include "GameCore/Player/Instance.hpp"
#include "GameCore/Unit/Instance.hpp"
#include "GameEffects/ArgumentProcessor.hpp"
#include "GameEffects/IModifierObject.hpp"
#include "GameEffects/IPlayerInterface.hpp"
#include "GameEffects/IProposedCombatInterface.hpp"
#include "GameEffects/IUnitInterface.hpp"
#include "GameEffects/Instance.hpp"
#include "GameEffects/ProposedCombat.hpp"
#include "GameEffects/RequirementParameters.hpp"
#include "GameEffects/RequirementState.hpp"
#include "GameEffects/TypeInfo.hpp"
#include "au/GameEffects/Requirements/UnitPromotionClassMatches.cpp.h"

namespace GameEffects::Requirements {

// Linux XP2 RVA 0x23984d0
const char * UnitPromotionClassMatches::GetTypeName() { return "REQUIREMENT_UNIT_PROMOTION_CLASS_MATCHES"; }

// Linux XP2 RVA 0x23984e0
void UnitPromotionClassMatches::GetTypeInfo(GameEffects::TypeInfo &) {}

// Linux XP2 RVA 0x23984f0
bool UnitPromotionClassMatches::OnInitialize(
    const GameEffects::RequirementParameters & parameters) {
    GameEffects::ArgumentProcessor arguments(parameters);
    const auto promotionClass = arguments.GetStringValue("UnitPromotionClass", "");
    auto state = GameEffects::RequirementState::NeverMet;

    const GameCore::Unit::Instance * unit = nullptr;
    const auto & subject = GetSubject();
    auto * unitInterface = subject->TryQueryInterface<GameEffects::IUnitInterface>();
    if (unitInterface) {
        unit = unitInterface->GetUnit();
    } else {
        auto * playerInterface =
            GetContext()->TryQueryInterface<GameEffects::IPlayerInterface>();
        auto * combatInterface =
            subject->TryQueryInterface<GameEffects::IProposedCombatInterface>();
        if (playerInterface && combatInterface) {
            const auto * player = playerInterface->GetPlayer();
            const auto * combat = combatInterface->GetCombat();
            unit = combat->PlayerIsAttacking(player->GetID())
                ? combat->AttackingUnit
                : combat->DefendingUnit;
        }
    }

    if (unit) {
        const auto & unitDefinitions = GameCore::Definitions::GetUnitDefinitions();
        const auto * definition = unitDefinitions.At(static_cast<uint32_t>(unit->GetType()));
        if (definition) {
            const auto * actual = definition->GetPromotionClass();
            if (actual && promotionClass == actual) {
                state = GameEffects::RequirementState::AlwaysMet;
            }
        }
        SetState(state);
        return true;
    }
    return false;
}

} // namespace GameEffects::Requirements

#include "GameEffects/IRequirementFactory.hpp"
#include "GameEffects/AutoRegister.inl"
#include "GameEffects/Factories/RequirementFactory.inl"
#include "GameEffects/Requirements/UnitPromotionClassMatches.hpp"
namespace {
GameEffects::AutoRegister<GameEffects::IRequirementFactory, GameEffects::Factories::RequirementFactory<GameEffects::Requirements::UnitPromotionClassMatches>> autoregUnitPromotionClassMatches;
}
