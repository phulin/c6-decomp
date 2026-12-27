#include "GameEffects/Requirements/OpponentUnitTypeMatches.hpp"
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
#include "GameCore/Player/Instance.hpp"
#include "GameCore/Player/Religion.hpp"
#include "GameCore/Player/Units.hpp"
#include "GameCore/Tag/Repository.hpp"
#include "GameCore/Unit/Experience.hpp"
#include "GameCore/Unit/IInstance.inl"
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
#include "au/GameEffects/Requirements/OpponentUnitTypeMatches.cpp.h"

namespace GameEffects::Requirements {

// Linux XP2 RVA 0x237bee0
const char * OpponentUnitTypeMatches::GetTypeName() {
    return "REQUIREMENT_OPPONENT_UNIT_TYPE_MATCHES";
}

// Linux XP2 RVA 0x237bef0
void OpponentUnitTypeMatches::GetTypeInfo(GameEffects::TypeInfo &) {}

// Linux XP2 RVA 0x237bf00
bool OpponentUnitTypeMatches::OnInitialize(const GameEffects::RequirementParameters & parameters) {
    ArgumentProcessor args(parameters);
    auto eUnitType = static_cast<GameCore::UnitTypes>(args.GetDefinitionIndex(
        "UnitType", GameCore::Definitions::GetUnitDefinitions(), UINT32_MAX));
    RequirementState state = RequirementState::NeverMet;
    auto * playerInterface = GetContext()->QueryInterface<GameEffects::IPlayerInterface>();
    auto * combatInterface = GetSubject()->QueryInterface<GameEffects::IProposedCombatInterface>();
    if (playerInterface && combatInterface) {
        const auto * player = playerInterface->GetPlayer();
        const auto * combat = combatInterface->GetCombat();
        const auto * unit = combat->PlayerIsAttacking(player->GetID())
            ? combat->DefendingUnit
            : combat->AttackingUnit;
        if (unit) {
            GameCore::Player::Instance & kOwner = GameCore::Context::Globals::GetPlayer(unit->GetOwner());
            if (unit->GetType() == kOwner.GetUnits().GetBuildUnit(eUnitType)) {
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
#include "GameEffects/Requirements/OpponentUnitTypeMatches.hpp"
namespace {
GameEffects::AutoRegister<GameEffects::IRequirementFactory, GameEffects::Factories::RequirementFactory<GameEffects::Requirements::OpponentUnitTypeMatches>> autoregOpponentUnitTypeMatches;
}
