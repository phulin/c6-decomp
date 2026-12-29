#include "Civ6/Src/GameCore/Shared/Base/GameEffects/GameEffects_Requirements_OpponentIsStronger.h"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_Infrastructure.h"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_District.h"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_Era.h"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_Unit.parts/Unit.inl"
#include "Civ6/Src/GameCore/XP2/Common/District_Instance.h"
#include "Reconstruction/inc/GameCore/Definitions/GetUnitDefinitions.hpp"
#include "Civ6/Src/GameCore/XP2/Common/Improvement_Yields.h"
#include "Civ6/Src/GameCore/XP2/Common/MapGen/Terrain_Builder.h"
#include "Civ6/Src/GameCore/XP2/Common/Player_Instance.h"
#include "Civ6/Src/GameCore/XP2/Common/Player_Religion.h"
#include "Civ6/Src/GameCore/Shared/Tag_Repository.h"
#include "Civ6/Src/GameCore/XP2/Common/Unit_Experience.h"
#include "Civ6/Src/GameCore/XP2/Common/Unit_Instance.h"
#include "Civ6/Src/GameCore/Core/Common/GameEffects/GameEffects_ArgumentProcessing.h"
#include "Civ6/Src/GameCore/XP2/Common/GameEffects/GameEffects_Interfaces_Objects.h"
#include "Civ6/Src/GameCore/Core/Common/GameEffects/GameEffects_Interfaces_ModifierObject.h"
#include "Civ6/Src/GameCore/Core/Common/GameEffects/GameEffects_Instance.h"
#include "Civ6/Src/GameCore/Core/Common/GameEffects/GameEffects_Modifiers_DynamicModifier.h"
#include "Civ6/Src/GameCore/XP2/Common/GameEffects/GameEffects_CombatProposals.h"
#include "Civ6/Src/GameCore/Core/Common/GameEffects/GameEffects_Interfaces.h"
#include "Civ6/Src/GameCore/Core/Common/GameEffects/GameEffects_TypeInfo.h"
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

#include "Civ6/Src/GameCore/Core/Common/GameEffects/GameEffects_Interfaces_Factories.h"
#include "Civ6/Src/GameCore/Core/Common/GameEffects/GameEffects_Registry.parts/AutoRegister.inl"
#include "Civ6/Src/GameCore/Core/Common/GameEffects/GameEffects_Factories_SimpleRequirementFactory.parts/RequirementFactory.inl"
namespace {
GameEffects::AutoRegister<GameEffects::IRequirementFactory, GameEffects::Factories::RequirementFactory<GameEffects::Requirements::OpponentIsStronger>> autoregOpponentIsStronger;
}
