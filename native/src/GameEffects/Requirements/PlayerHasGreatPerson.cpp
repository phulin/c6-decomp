#include "GameEffects/Requirements/PlayerHasGreatPerson.hpp"
#include "GameCore/Definition/GreatPersonClass.hpp"
#include "GameCore/Definition/GreatPersonIndividual.hpp"
#include "GameCore/Player/EventManager.hpp"
#include "GameCore/Player/Instance.hpp"
#include "GameCore/Unit/Instance.hpp"
#include "GameEffects/RequirementParameters.hpp"
#include "GameEffects/TypeInfo.hpp"
#include "GameEffects/TypeInfoArgument.hpp"
#include "GameCore/Definitions/Functions.hpp"
#include "GameCore/Player/Units.hpp"
#include "GameCore/Unit/GreatPerson.hpp"
#include "GameEffects/IModifierObject.hpp"
#include "GameEffects/IPlayerInterface.hpp"
#include "GameCore/Definition/DefinitionCollectionWithTypeIndex.inl"
#include "RecycledIDContainer.inl"

namespace GameEffects::Requirements {

// Linux XP2 RVA 0x23bd7b0
void PlayerHasGreatPerson::GetTypeInfo(GameEffects::TypeInfo &) {}

// Linux XP2 RVA 0x23bda60
// Linux XP2 RVA 0x23bdb30
PlayerHasGreatPerson::~PlayerHasGreatPerson() {
    m_OnGreatPersonCreated.Unsubscribe();
    m_OnGreatPersonActivated.Unsubscribe();
    m_OnUnitRetreated.Unsubscribe();
    m_OnUnitDestroyed.Unsubscribe();
}

// Linux XP2 RVA 0x23bd7a0
const char* PlayerHasGreatPerson::GetTypeName() {
    return "REQUIREMENT_PLAYER_HAS_GREAT_PERSON";
}

// Linux XP2 RVA 0x23bdb50
RequirementState PlayerHasGreatPerson::Test() {
    const auto* context = GetContext()->QueryInterface<IPlayerInterface>();
    if (!context) return RequirementState::NotMet;
    const auto* player = context->GetPlayer();
    if (!player) return RequirementState::NotMet;
    for (auto unit = player->GetUnits().Begin(); unit != player->GetUnits().End(); ++unit) {
        if (!unit->IsGreatPerson() || unit->IsDelayedDeath()) continue;
        const auto person = unit->GetGreatPerson();
        const auto* type = GameCore::Definitions::GetGreatPersonClassDefinitions().Find(
            static_cast<unsigned>(m_eGreatPerson));
        const auto individual = person.GetIndividual();
        if (static_cast<unsigned>(individual) == type->GetCollectionIndex()) return RequirementState::Met;
    }
    return RequirementState::NotMet;
}

} // namespace GameEffects::Requirements
