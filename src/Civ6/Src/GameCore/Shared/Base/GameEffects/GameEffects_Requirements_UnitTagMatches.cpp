#include "Civ6/Src/GameCore/Shared/Base/GameEffects/GameEffects_Requirements_UnitTagMatches.h"
#include "Civ6/Src/GameCore/XP2/Common/City_Instance.h"
#include "Civ6/Src/GameCore/XP2/Common/World_Congress.h"
#include "Civ6/Src/GameCore/Core/Common/Context_Globals.h"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_Infrastructure.parts/DefinitionCollectionWithTypeIndex.inl"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_Era.h"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_Unit.parts/Unit.inl"
#include "Reconstruction/inc/GameCore/Definitions/Functions.hpp"
#include "Civ6/Src/GameCore/XP2/Common/Game_GreatPeople.h"
#include "Civ6/Src/GameCore/Core/Common/Plot_Instance.h"
#include "Civ6/Src/GameCore/XP2/Common/Player_EventManager.h"
#include "Civ6/Src/GameCore/XP2/Common/Player_Instance.h"
#include "Civ6/Src/GameCore/Shared/Tag_Repository.h"
#include "Civ6/Src/GameCore/XP2/Common/Unit_Instance.parts/HealthModifiers.hpp"
#include "Civ6/Src/GameCore/XP2/Common/Unit_Instance.h"
#include "Civ6/Src/GameCore/Shared/Base/UnitOperations/Unit_Operations_Fortify.h"
#include "Civ6/Src/GameCore/Shared/Base/UnitOperations/Unit_Operations_TeleportTo.h"
#include "Civ6/Src/GameCore/Core/Common/GameEffects/GameEffects_ArgumentProcessing.h"
#include "Civ6/Src/GameCore/Core/Common/GameEffects/GameEffects_Instance.h"
#include "Civ6/Src/GameCore/Core/Common/GameEffects/GameEffects_Interfaces_ModifierObject.h"
#include "Civ6/Src/GameCore/XP2/Common/GameEffects/GameEffects_Interfaces_Objects.h"
#include "Civ6/Src/GameCore/XP2/Common/GameEffects/GameEffects_CombatProposals.h"
#include "Civ6/Src/GameCore/Core/Common/GameEffects/GameEffects_Interfaces.h"
#include "Civ6/Src/GameCore/Shared/Base/GameEffects/GameEffects_Requirements_UnitHasPromotion.h"
#include "Civ6/Src/GameCore/Core/Common/GameEffects/GameEffects_TypeInfo.h"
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

#include "Civ6/Src/GameCore/Core/Common/GameEffects/GameEffects_Interfaces_Factories.h"
#include "Civ6/Src/GameCore/Core/Common/GameEffects/GameEffects_Registry.parts/AutoRegister.inl"
#include "Civ6/Src/GameCore/Core/Common/GameEffects/GameEffects_Factories_SimpleRequirementFactory.parts/RequirementFactory.inl"
namespace {
GameEffects::AutoRegister<GameEffects::IRequirementFactory, GameEffects::Factories::RequirementFactory<GameEffects::Requirements::UnitTagMatches>> autoregUnitTagMatches;
}
