#include "Civ6/Src/GameCore/Shared/XP1/GameEffects/GameEffects_Requirements_CombatDefenderIsPlayer.h"
#include "Civ6/Src/GameCore/XP2/Common/AI/Value_Manager.h"
#include "Civ6/Src/GameCore/XP2/Common/City_Instance.h"
#include "Civ6/Src/GameCore/Core/Common/Context_Globals.h"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_District.h"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_Era.h"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_Unit.h"
#include "Civ6/Src/GameCore/XP2/Common/District_Instance.h"
#include "Civ6/Src/GameCore/XP2/Common/Improvement_Yields.h"
#include "Civ6/Src/GameCore/XP2/Common/MapGen/Terrain_Builder.h"
#include "Civ6/Src/GameCore/XP2/Common/Player_Religion.h"
#include "Civ6/Src/GameCore/Shared/Tag_Repository.h"
#include "Civ6/Src/GameCore/XP2/Common/Unit_Experience.h"
#include "Civ6/Src/GameCore/Core/Common/GameEffects/GameEffects_ArgumentProcessing.h"
#include "Civ6/Src/GameCore/Core/Common/GameEffects/GameEffects_Instance.h"
#include "Civ6/Src/GameCore/Core/Common/GameEffects/GameEffects_Modifiers_DynamicModifier.h"
#include "Civ6/Src/GameCore/XP2/Common/GameEffects/GameEffects_CombatProposals.h"
#include "Civ6/Src/GameCore/Core/Common/GameEffects/GameEffects_Interfaces.h"
#include "Civ6/Src/GameCore/Core/Common/GameEffects/GameEffects_TypeInfo.h"
#include "Civ6/Src/GameCore/Core/Common/GameEffects/GameEffects_Interfaces_ModifierObject.h"
#include "Civ6/Src/GameCore/XP2/Common/GameEffects/GameEffects_Interfaces_Objects.h"
#include "Civ6/Src/GameCore/XP2/Common/Player_Instance.h"
#include "Civ6/Src/GameCore/XP2/Common/Unit_Instance.h"
#include "au/GameEffects/Requirements/CombatDefenderIsPlayer.cpp.h"

namespace GameEffects::Requirements {

// Linux XP2 RVA 0x23b4820
const char * CombatDefenderIsPlayer::GetTypeName() {
    return "REQUIREMENT_COMBAT_DEFENDER_IS_PLAYER";
}

// Linux XP2 RVA 0x23b4830
void CombatDefenderIsPlayer::GetTypeInfo(GameEffects::TypeInfo &) {}

// Linux XP2 RVA 0x23b4840
bool CombatDefenderIsPlayer::OnInitialize(const RequirementParameters&) {
    RequirementState state = RequirementState::NeverMet;
    auto* playerInterface = GetContext()->QueryInterface<IPlayerInterface>();
    auto* combatInterface = GetSubject()->QueryInterface<IProposedCombatInterface>();
    if (playerInterface && combatInterface) {
        auto* player = playerInterface->EditPlayer();
        const auto* combat = combatInterface->GetCombat();
        if (player && combat && (combat->DefendingUnit || combat->DefendingDistrict)) {
            const auto owner = combat->DefendingUnit
                ? combat->DefendingUnit->GetOwner()
                : combat->DefendingDistrict->GetOwner();
            if (owner == player->GetID())
                state = RequirementState::AlwaysMet;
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
GameEffects::AutoRegister<GameEffects::IRequirementFactory, GameEffects::Factories::RequirementFactory<GameEffects::Requirements::CombatDefenderIsPlayer>> autoregCombatDefenderIsPlayer;
}
