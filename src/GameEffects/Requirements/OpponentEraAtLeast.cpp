#include "GameEffects/Requirements/OpponentEraAtLeast.hpp"
#include "GameCore/AI/ValueManager.hpp"
#include "GameCore/City/Instance.hpp"
#include "GameCore/Context/Globals.hpp"
#include "GameCore/Definition/District.hpp"
#include "GameCore/Definition/Era.inl"
#include "GameCore/Definition/Unit.hpp"
#include "GameCore/Definition/DefinitionCollection.inl"
#include "GameCore/Definition/DefinitionCollectionWithTypeIndex.inl"
#include "GameCore/Definitions/Functions.hpp"
#include "GameCore/District/Instance.hpp"
#include "GameCore/Map/Improvement/Yields.hpp"
#include "GameCore/Map/Terrain/Builder.hpp"
#include "GameCore/Player/Religion.hpp"
#include "GameCore/Tag/Repository.hpp"
#include "GameCore/Unit/Experience.hpp"
#include "GameEffects/ArgumentProcessor.hpp"
#include "GameEffects/Instance.hpp"
#include "GameEffects/Modifiers/DynamicModifier.hpp"
#include "GameEffects/ProposedCombat.hpp"
#include "GameEffects/RequirementParameters.hpp"
#include "GameEffects/TypeInfo.hpp"
#include "GameEffects/TypeInfoArgument.hpp"
#include "GameEffects/IModifierObject.hpp"
#include "GameEffects/IGameInterface.hpp"
#include "GameEffects/IPlayerInterface.hpp"
#include "GameEffects/IProposedCombatInterface.hpp"
#include "GameCore/Player/Instance.hpp"
#include "GameCore/Unit/Instance.hpp"
#include "GameCore/Rules/Era/Instance.hpp"
#include "GameCore/Rules/Era/Functions.hpp"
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

#include "GameEffects/IRequirementFactory.hpp"
#include "GameEffects/AutoRegister.inl"
#include "GameEffects/Factories/RequirementFactory.inl"
#include "GameEffects/Requirements/OpponentEraAtLeast.hpp"
namespace {
GameEffects::AutoRegister<GameEffects::IRequirementFactory, GameEffects::Factories::RequirementFactory<GameEffects::Requirements::OpponentEraAtLeast>> autoregOpponentEraAtLeast;
}
