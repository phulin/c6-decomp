#include "Civ6/Src/GameCore/Shared/XP1/GameEffects/GameEffects_Requirements_OpponentEraAtLeast.h"
#include "Civ6/Src/GameCore/XP2/Common/AI/Value_Manager.h"
#include "Civ6/Src/GameCore/XP2/Common/City_Instance.h"
#include "Civ6/Src/GameCore/Core/Common/Context_Globals.h"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_District.h"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_Era.parts/Era.inl"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_Unit.h"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_Infrastructure.parts/DefinitionCollection.inl"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_Infrastructure.parts/DefinitionCollectionWithTypeIndex.inl"
#include "Reconstruction/inc/GameCore/Definitions/Functions.hpp"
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
#include "Civ6/Src/GameCore/XP2/Common/Rules_Era.h"
#include "Reconstruction/inc/GameCore/Rules/Era/Functions.hpp"
#include "au/GameEffects/Requirements/OpponentEraAtLeast.cpp.h"

namespace GameEffects::Requirements {

// Linux XP2 RVA 0x23b65c0
const char * OpponentEraAtLeast::GetTypeName() {
    return "REQUIREMENT_OPPONENT_ERA_AT_LEAST";
}

// Linux XP2 RVA 0x23b65d0
void OpponentEraAtLeast::GetTypeInfo(GameEffects::TypeInfo& info) {
    info.CommonName("OpponentEraAtLeast");
    info.Description("Checks whether the opponent unit is from this era or later");
    info.Argument("MinimumEra")
        .ArgumentType(::GameEffects::ArgumentTypes::DATABASE)
        .DatabaseKind("KIND_ERA")
        .IsRequired();
    info.ContextInterface<GameEffects::IPlayerInterface>();
    info.SubjectInterface<GameEffects::IProposedCombatInterface>();
    info.SubjectInterface<GameEffects::IGameInterface>();
}

// Linux XP2 RVA 0x23b6640
bool OpponentEraAtLeast::OnInitialize(const GameEffects::RequirementParameters& parameters) {
    auto state = GameEffects::RequirementState::NeverMet;
    const GameEffects::ArgumentProcessor args(parameters);
    m_MinimumEra = static_cast<GameCore::EraTypes>(args.GetDefinitionIndex(
        "MinimumEraType", GameCore::Definitions::GetEraDefinitions(), UINT32_MAX));

    const auto* owner = GetContext()->QueryInterface<GameEffects::IPlayerInterface>();
    const auto* subject = GetSubject()->QueryInterface<GameEffects::IProposedCombatInterface>();
    if (owner && subject) {
        const auto* player = owner->GetPlayer();
        const auto* combat = subject->GetCombat();
        GameCore::UnitTypes unit = static_cast<GameCore::UnitTypes>(-1);
        if (combat->PlayerIsAttacking(player->GetID())) {
            if (combat->DefendingUnit) unit = combat->DefendingUnit->GetType();
        } else if (combat->AttackingUnit) {
            unit = combat->AttackingUnit->GetType();
        }
        if (unit != static_cast<GameCore::UnitTypes>(-1)) {
            const auto era = GameCore::Rules::Era::Get().GetEraOfPrereqs(unit);
            if (era != static_cast<GameCore::EraTypes>(-1)) {
                state = era < m_MinimumEra
                    ? GameEffects::RequirementState::NeverMet
                    : GameEffects::RequirementState::AlwaysMet;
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
GameEffects::AutoRegister<GameEffects::IRequirementFactory, GameEffects::Factories::RequirementFactory<GameEffects::Requirements::OpponentEraAtLeast>> autoregOpponentEraAtLeast;
}
