#include "Civ6/Src/GameCore/Shared/Base/GameEffects/GameEffects_Requirements_UnitPromotionClassMatches.h"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_Infrastructure.parts/DefinitionCollectionWithTypeIndex.inl"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_Unit.h"
#include "Reconstruction/inc/GameCore/Definitions/GetUnitDefinitions.hpp"
#include "Civ6/Src/GameCore/XP2/Common/Player_Instance.h"
#include "Civ6/Src/GameCore/XP2/Common/Unit_Instance.h"
#include "Civ6/Src/GameCore/Core/Common/GameEffects/GameEffects_ArgumentProcessing.h"
#include "Civ6/Src/GameCore/Core/Common/GameEffects/GameEffects_Interfaces_ModifierObject.h"
#include "Civ6/Src/GameCore/XP2/Common/GameEffects/GameEffects_Interfaces_Objects.h"
#include "Civ6/Src/GameCore/Core/Common/GameEffects/GameEffects_Instance.h"
#include "Civ6/Src/GameCore/XP2/Common/GameEffects/GameEffects_CombatProposals.h"
#include "Civ6/Src/GameCore/Core/Common/GameEffects/GameEffects_Interfaces.h"
#include "Civ6/Src/GameCore/Core/Common/GameEffects/GameEffects_TypeInfo.h"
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

#include "Civ6/Src/GameCore/Core/Common/GameEffects/GameEffects_Interfaces_Factories.h"
#include "Civ6/Src/GameCore/Core/Common/GameEffects/GameEffects_Registry.parts/AutoRegister.inl"
#include "Civ6/Src/GameCore/Core/Common/GameEffects/GameEffects_Factories_SimpleRequirementFactory.parts/RequirementFactory.inl"
namespace {
GameEffects::AutoRegister<GameEffects::IRequirementFactory, GameEffects::Factories::RequirementFactory<GameEffects::Requirements::UnitPromotionClassMatches>> autoregUnitPromotionClassMatches;
}
