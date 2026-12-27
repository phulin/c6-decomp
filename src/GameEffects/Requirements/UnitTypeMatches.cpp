#include "GameCore/Unit/IInstance.inl"
#include "GameEffects/Requirements/UnitTypeMatches.hpp"
#include "GameCore/City/Instance.hpp"
#include "GameCore/Congress/Manager.hpp"
#include "GameCore/Context/Globals.hpp"
#include "GameCore/Definition/DefinitionCollectionWithTypeIndex.inl"
#include "GameCore/Definition/Era.hpp"
#include "GameCore/Definition/Unit.hpp"
#include "GameCore/Definitions/GetUnitDefinitions.hpp"
#include "GameCore/Game/GreatPeople.hpp"
#include "GameCore/Map/Plot/Instance.hpp"
#include "GameCore/Player/EventManager.hpp"
#include "GameCore/Player/Instance.hpp"
#include "GameCore/Player/Units.hpp"
#include "GameCore/Tag/Repository.hpp"
#include "GameCore/Unit/HealthModifiers.hpp"
#include "GameCore/Unit/Instance.hpp"
#include "GameCore/Unit/Operations/Fortify.hpp"
#include "GameCore/Unit/Operations/TeleportTo.hpp"
#include "GameEffects/ArgumentProcessor.hpp"
#include "GameEffects/IModifierObject.hpp"
#include "GameEffects/IPlayerInterface.hpp"
#include "GameEffects/IProposedCombatInterface.hpp"
#include "GameEffects/IUnitInterface.hpp"
#include "GameEffects/Instance.hpp"
#include "GameEffects/ProposedCombat.hpp"
#include "GameEffects/RequirementParameters.hpp"
#include "GameEffects/Requirements/UnitHasPromotion.hpp"
#include "GameEffects/TypeInfo.hpp"
#include "GameEffects/TypeInfoArgument.hpp"
#include "au/GameEffects/Requirements/UnitTypeMatches.cpp.h"

namespace GameEffects::Requirements {

// Linux XP2 RVA 0x23988a0
const char * UnitTypeMatches::GetTypeName() { return "REQUIREMENT_UNIT_TYPE_MATCHES"; }

// Linux XP2 RVA 0x23988b0
void UnitTypeMatches::GetTypeInfo(GameEffects::TypeInfo &) {}

// Linux XP2 RVA 0x23988c0
bool UnitTypeMatches::OnInitialize(const GameEffects::RequirementParameters & parameters) {
    ArgumentProcessor args(parameters);
    auto eUnitType = static_cast<GameCore::UnitTypes>(args.GetDefinitionIndex(
        "UnitType", GameCore::Definitions::GetUnitDefinitions(), UINT32_MAX));
    bool bInvert = args.GetBooleanValue("Invert", false);
    auto state = RequirementState::NeverMet;

    const GameCore::Unit::Instance * unit = nullptr;
    auto * unitInterface = GetSubject()->TryQueryInterface<IUnitInterface>();
    if (unitInterface) {
        unit = unitInterface->GetUnit();
    } else {
        auto * playerInterface = GetContext()->TryQueryInterface<IPlayerInterface>();
        auto * combatInterface = GetSubject()->TryQueryInterface<IProposedCombatInterface>();
        if (playerInterface && combatInterface) {
            const auto * player = playerInterface->GetPlayer();
            const auto * combat = combatInterface->GetCombat();
            unit = combat->PlayerIsAttacking(player->GetID())
                ? combat->AttackingUnit
                : combat->DefendingUnit;
        }
    }
    if (!unit) return false;

    auto & kOwner = GameCore::Context::Globals::GetPlayer(unit->GetOwner());
    if (unit->GetType() == eUnitType ||
        unit->GetType() == kOwner.GetUnits().GetBuildUnit(eUnitType)) {
        state = bInvert ? RequirementState::NeverMet : RequirementState::AlwaysMet;
    }
    SetState(state);
    return true;
}

} // namespace GameEffects::Requirements

#include "GameEffects/IRequirementFactory.hpp"
#include "GameEffects/AutoRegister.inl"
#include "GameEffects/Factories/RequirementFactory.inl"
#include "GameEffects/Requirements/UnitTypeMatches.hpp"
namespace {
GameEffects::AutoRegister<GameEffects::IRequirementFactory, GameEffects::Factories::RequirementFactory<GameEffects::Requirements::UnitTypeMatches>> autoregUnitTypeMatches;
}
