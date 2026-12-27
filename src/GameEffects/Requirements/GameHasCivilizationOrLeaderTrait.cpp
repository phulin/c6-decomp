#include "GameEffects/Requirements/GameHasCivilizationOrLeaderTrait.hpp"
#include "GameEffects/ArgumentProcessor.hpp"
#include "GameEffects/RequirementParameters.hpp"
#include "GameEffects/IModifierObject.hpp"
#include "GameEffects/IGameInterface.hpp"
#include "GameCore/Player/Manager.hpp"
#include "GameCore/Player/Instance.hpp"
#include "GameCore/Configuration/Player/Instance.hpp"
#include "GameCore/Definition/Civilization.hpp"
#include "GameCore/Definition/Leader.hpp"
#include "GameCore/Definition/Trait.hpp"
#include "GameCore/Definitions/Functions.hpp"
#include "GameCore/Utilities/Functions.hpp"
#include "GameCore/Definition/DefinitionCollectionWithTypeIndex.inl"
#include "GameCore/Definition/DefinitionReferenceCollection.inl"
#include "au/GameEffects/Requirements/GameHasCivilizationOrLeaderTrait.cpp.h"

namespace GameEffects::Requirements {

// Linux XP2 RVA 0x23b5550
const char * GameHasCivilizationOrLeaderTrait::GetTypeName() { return "REQUIREMENT_GAME_HAS_CIVILIZATION_OR_LEADER_TRAIT"; }

// Linux XP2 RVA 0x23b5560
void GameHasCivilizationOrLeaderTrait::GetTypeInfo(GameEffects::TypeInfo &) {}

// Linux XP2 RVA 0x23b5570
void GameHasCivilizationOrLeaderTrait::PushTextArguments(LocalizedString&) const {}

// Linux XP2 RVA 0x23b5580
bool GameHasCivilizationOrLeaderTrait::OnInitialize(const GameEffects::RequirementParameters & parameters) {
    ArgumentProcessor args(parameters);
    // XP2 stores the temporary's buffer and destroys the string immediately.
    // The pointer is dangling when Test later hashes it.
    m_szTrait = args.GetStringValue("TraitType", "").c_str();
    return true;
}

// Linux XP2 RVA 0x23b5630
GameEffects::RequirementState GameHasCivilizationOrLeaderTrait::Test() {
    const auto * gameInterface = GetSubject()->QueryInterface<GameEffects::IGameInterface>();
    if (!gameInterface || !gameInterface->GetGame()) return GameEffects::RequirementState::NotMet;

    const auto & players = GameCore::Player::Manager::GetInstance().GetAliveMajors();
    for (const auto * player : players) {
        if (!player) continue;

        const auto civilizationId = player->GetConfiguration().GetCivilizationTypeID();
        const auto * civilization = GameCore::Definitions::GetCivilizationDefinitions().Find(
            static_cast<unsigned>(civilizationId));
        const auto leaderId = player->GetConfiguration().GetLeaderTypeID();
        const auto * leader = GameCore::Definitions::GetLeaderDefinitions().Find(
            static_cast<unsigned>(leaderId));
        const auto traitHash = GameCore::Utilities::MakeHash(m_szTrait);
        const auto * trait = GameCore::Definitions::GetTraitDefinitions().Find(traitHash);
        if (trait) {
            if (civilization && civilization->GetTraitCollection().Contains(trait))
                return GameEffects::RequirementState::Met;
            if (leader && leader->GetTraitCollection().Contains(trait))
                return GameEffects::RequirementState::Met;
        }
    }
    return GameEffects::RequirementState::NotMet;
}

} // namespace GameEffects::Requirements

#include "GameEffects/IRequirementFactory.hpp"
#include "GameEffects/AutoRegister.inl"
#include "GameEffects/Factories/RequirementFactory.inl"
#include "GameEffects/Requirements/GameHasCivilizationOrLeaderTrait.hpp"
namespace {
GameEffects::AutoRegister<GameEffects::IRequirementFactory, GameEffects::Factories::RequirementFactory<GameEffects::Requirements::GameHasCivilizationOrLeaderTrait>> autoregGameHasCivilizationOrLeaderTrait;
}
