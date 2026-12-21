#include "GameEffects/Requirements/PlayerEraAtLeast.hpp"
#include "GameEffects/RequirementParameters.hpp"
#include "GameEffects/TypeInfo.hpp"
#include "GameEffects/TypeInfoArgument.hpp"
#include "GameEffects/IModifierObject.hpp"
#include "GameEffects/IPlayerInterface.hpp"
#include "GameCore/Player/Instance.hpp"
#include "GameCore/Definition/DefinitionCollection.inl"
#include "GameCore/Definition/DefinitionCollectionWithTypeIndex.inl"
#include "GameCore/Definitions/Functions.hpp"
#include "GameCore/Definition/Era.hpp"
#include "GameCore/Game/Eras.hpp"

namespace GameEffects::Requirements {

// Linux XP2 RVA 0x237dfa0
void PlayerEraAtLeast::GetTypeInfo(GameEffects::TypeInfo &) {}

// Linux XP2 RVA 0x237e0f0
// Linux XP2 RVA 0x237e150
PlayerEraAtLeast::~PlayerEraAtLeast() {
    m_OnPlayerChangedEraHandle.Unsubscribe();
}

// Linux XP2 RVA 0x237df90
const char* PlayerEraAtLeast::GetTypeName() {
    return "REQUIREMENT_PLAYER_ERA_AT_LEAST";
}

// Linux XP2 RVA 0x237e1e0
void PlayerEraAtLeast::OnPlayerChangeEra(GameCore::PlayerTypes playerID, GameCore::EraTypes, GameCore::EraTypes) {
    const auto* view = SimpleRequirement::GetContext()->QueryInterface<IPlayerInterface>();
    const auto* player = view ? view->GetPlayer() : nullptr;
    if (player && player->GetID() == playerID) Invalidate();
}

// Linux XP2 RVA 0x237e170
RequirementState PlayerEraAtLeast::Test() {
    const auto* view = GetContext()->QueryInterface<IPlayerInterface>();
    const auto* player = view ? view->GetPlayer() : nullptr;
    if (!player) return RequirementState::NotMet;
    const auto eEra = player->GetEra();
    const auto* era = GameCore::Definitions::GetEraDefinitions().At(static_cast<unsigned>(eEra));
    return era && era->GetChronologyIndex() >= m_EraChronologyIndex
        ? RequirementState::Met : RequirementState::NotMet;
}

} // namespace GameEffects::Requirements
