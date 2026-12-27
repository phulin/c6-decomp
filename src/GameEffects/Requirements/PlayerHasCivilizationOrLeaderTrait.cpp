#include "GameEffects/Requirements/PlayerHasCivilizationOrLeaderTrait.hpp"
#include "GameEffects/ArgumentProcessor.hpp"
#include "GameEffects/RequirementParameters.hpp"
#include "GameEffects/IModifierObject.hpp"
#include "GameEffects/IPlayerInterface.hpp"
#include "GameCore/Player/Instance.hpp"
#include "GameEffects/IGameInterface.hpp"
#include "GameCore/Configuration/Player/Instance.hpp"
#include "GameCore/Definition/Civilization.hpp"
#include "GameCore/Definition/Leader.hpp"
#include "GameCore/Definition/Trait.hpp"
#include "GameCore/Definitions/Functions.hpp"
#include "GameCore/Utilities/Functions.hpp"
#include "GameCore/Definition/DefinitionCollectionWithTypeIndex.inl"
#include "GameCore/Definition/DefinitionReferenceCollection.inl"
#include "au/GameEffects/Requirements/PlayerHasCivilizationOrLeaderTrait.cpp.h"

namespace GameEffects::Requirements {

// Linux XP2 RVA 0x2380270
const char * PlayerHasCivilizationOrLeaderTrait::GetTypeName() { return "REQUIREMENT_PLAYER_HAS_CIVILIZATION_OR_LEADER_TRAIT"; }

// Linux XP2 RVA 0x2380280
void PlayerHasCivilizationOrLeaderTrait::GetTypeInfo(GameEffects::TypeInfo &) {}

// Linux XP2 RVA 0x2380290
bool PlayerHasCivilizationOrLeaderTrait::OnInitialize(const GameEffects::RequirementParameters & parameters) {
    ArgumentProcessor args(parameters);
    // XP2 stores the temporary's buffer and destroys the string immediately.
    // The pointer is dangling when Test later hashes it.
    m_szTrait = args.GetStringValue("TraitType", "").c_str();
    return true;
}

// Linux XP2 RVA 0x2380340
RequirementState PlayerHasCivilizationOrLeaderTrait::Test() {
    if (!GetContext()->QueryInterface<IGameInterface>()) return RequirementState::NotMet;
    const auto& subject = GetSubject();
    auto* interface = subject->QueryInterface<IPlayerInterface>();
    if (!interface) interface = subject->QueryInterface<IPlayerInterface>();
    if (!interface) return RequirementState::NotMet;
    const auto* player = interface->GetPlayer();
    const auto civilizationId = player->GetConfiguration().GetCivilizationTypeID();
    const auto* civilization = GameCore::Definitions::GetCivilizationDefinitions().Find(static_cast<unsigned>(civilizationId));
    const auto leaderId = player->GetConfiguration().GetLeaderTypeID();
    const auto* leader = GameCore::Definitions::GetLeaderDefinitions().Find(static_cast<unsigned>(leaderId));
    const auto hash = GameCore::Utilities::MakeHash(m_szTrait);
    const auto* trait = GameCore::Definitions::GetTraitDefinitions().Find(hash);
    if (trait) {
        if (civilization) civilization->GetTraitCollection().Contains(trait);
        if (leader) leader->GetTraitCollection().Contains(trait);
    }
    return RequirementState::NotMet;
}

} // namespace GameEffects::Requirements

#include "GameEffects/IRequirementFactory.hpp"
#include "GameEffects/AutoRegister.inl"
#include "GameEffects/Factories/RequirementFactory.inl"
#include "GameEffects/Requirements/PlayerHasCivilizationOrLeaderTrait.hpp"
namespace {
GameEffects::AutoRegister<GameEffects::IRequirementFactory, GameEffects::Factories::RequirementFactory<GameEffects::Requirements::PlayerHasCivilizationOrLeaderTrait>> autoregPlayerHasCivilizationOrLeaderTrait;
}
