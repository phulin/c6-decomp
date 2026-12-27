#include "GameEffects/Requirements/UnitTagMatches.hpp"
#include "GameCore/City/Instance.hpp"
#include "GameCore/Congress/Manager.hpp"
#include "GameCore/Context/Globals.hpp"
#include "GameCore/Definition/DefinitionCollectionWithTypeIndex.inl"
#include "GameCore/Definition/Era.hpp"
#include "GameCore/Definition/Unit.inl"
#include "GameCore/Definitions/Functions.hpp"
#include "GameCore/Game/GreatPeople.hpp"
#include "GameCore/Map/Plot/Instance.hpp"
#include "GameCore/Player/EventManager.hpp"
#include "GameCore/Player/Instance.hpp"
#include "GameCore/Tag/Repository.hpp"
#include "GameCore/Unit/HealthModifiers.hpp"
#include "GameCore/Unit/Instance.hpp"
#include "GameCore/Unit/Operations/Fortify.hpp"
#include "GameCore/Unit/Operations/TeleportTo.hpp"
#include "GameEffects/ArgumentProcessor.hpp"
#include "GameEffects/Instance.hpp"
#include "GameEffects/IModifierObject.hpp"
#include "GameEffects/IPlayerInterface.hpp"
#include "GameEffects/IProposedCombatInterface.hpp"
#include "GameEffects/IUnitInterface.hpp"
#include "GameEffects/ProposedCombat.hpp"
#include "GameEffects/RequirementParameters.hpp"
#include "GameEffects/Requirements/UnitHasPromotion.hpp"
#include "GameEffects/TypeInfo.hpp"
#include "GameEffects/TypeInfoArgument.hpp"
#include "au/GameEffects/Requirements/UnitTagMatches.cpp.h"

namespace GameEffects::Requirements {

// Linux XP2 RVA 0x23986d0
const char * UnitTagMatches::GetTypeName() { return "REQUIREMENT_UNIT_TAG_MATCHES"; }

// Linux XP2 RVA 0x23986e0
void UnitTagMatches::GetTypeInfo(GameEffects::TypeInfo &) {}

// Linux XP2 RVA 0x23986f0
bool UnitTagMatches::OnInitialize(const GameEffects::RequirementParameters & parameters) {
    GameEffects::ArgumentProcessor args(parameters);
    auto state = GameEffects::RequirementState::NeverMet;
    auto tag = args.GetStringValue("Tag", "");
    if (tag.empty()) return false;

    const GameCore::Unit::Instance * unit = nullptr;
    auto * unitInterface = GetSubject()->TryQueryInterface<GameEffects::IUnitInterface>();
    if (unitInterface) {
        unit = unitInterface->GetUnit();
    } else {
        auto * playerInterface =
            GetContext()->TryQueryInterface<GameEffects::IPlayerInterface>();
        auto * combatInterface =
            GetSubject()->TryQueryInterface<GameEffects::IProposedCombatInterface>();
        if (playerInterface && combatInterface) {
            const auto * player = playerInterface->GetPlayer();
            const auto * combat = combatInterface->GetCombat();
            unit = combat->PlayerIsAttacking(player->GetID())
                ? combat->AttackingUnit
                : combat->DefendingUnit;
        }
    }

    if (!unit) return false;

    const auto * const pkUnitDefinition = GameCore::Definitions::GetUnitDefinitions().At(
        static_cast<uint32_t>(unit->GetType()));
    if (pkUnitDefinition) {
        const unsigned int unitType = pkUnitDefinition->GetTypeHash();
        const auto * tags = GameCore::Context::Globals::GetTags();
        state = tags->HasTag(unitType, tag)
            ? GameEffects::RequirementState::AlwaysMet
            : GameEffects::RequirementState::NeverMet;
    }
    SetState(state);
    return true;
}

} // namespace GameEffects::Requirements

#include "GameEffects/IRequirementFactory.hpp"
#include "GameEffects/AutoRegister.inl"
#include "GameEffects/Factories/RequirementFactory.inl"
#include "GameEffects/Requirements/UnitTagMatches.hpp"
namespace {
GameEffects::AutoRegister<GameEffects::IRequirementFactory, GameEffects::Factories::RequirementFactory<GameEffects::Requirements::UnitTagMatches>> autoregUnitTagMatches;
}
