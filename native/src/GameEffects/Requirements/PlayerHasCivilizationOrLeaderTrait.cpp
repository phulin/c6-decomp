#include "GameEffects/Requirements/PlayerHasCivilizationOrLeaderTrait.hpp"
#include "GameEffects/ArgumentDefinition.hpp"
#include "GameEffects/IRequirementDefinition.hpp"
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

namespace GameEffects::Requirements {

// Linux XP2 RVA 0x2380270
const char * PlayerHasCivilizationOrLeaderTrait::GetTypeName() { return "REQUIREMENT_PLAYER_HAS_CIVILIZATION_OR_LEADER_TRAIT"; }

// Linux XP2 RVA 0x2380280
void PlayerHasCivilizationOrLeaderTrait::GetTypeInfo(GameEffects::TypeInfo &) {}

// Linux XP2 RVA 0x2380320
PlayerHasCivilizationOrLeaderTrait::~PlayerHasCivilizationOrLeaderTrait() = default;

// Linux XP2 RVA 0x2380290
bool PlayerHasCivilizationOrLeaderTrait::OnInitialize(const GameEffects::RequirementParameters & parameters) {
    // GetStringValue returns a temporary. Borrow the same value from the retained definition.
    m_szTrait = "";
    for (const auto& argument : parameters.Definition->GetArguments()) {
        if (argument.Name == "TraitType") {
            m_szTrait = argument.Value.c_str();
            break;
        }
    }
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
