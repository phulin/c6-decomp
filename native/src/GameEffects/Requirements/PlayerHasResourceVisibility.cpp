#include "GameEffects/Requirements/PlayerHasResourceVisibility.hpp"
#include "GameCore/AI/ValueManager.hpp"
#include "GameCore/City/Instance.hpp"
#include "GameCore/Map/Improvement/Yields.hpp"
#include "GameCore/Player/Instance.hpp"
#include "GameCore/Player/Resources.hpp"
#include "GameEffects/RequirementParameters.hpp"
#include "GameEffects/TypeInfo.hpp"
#include "GameEffects/TypeInfoArgument.hpp"
#include "GameEffects/IModifierObject.hpp"
#include "GameEffects/IPlayerInterface.hpp"

namespace GameEffects::Requirements {

// Linux XP2 RVA 0x2384ed0
const char * PlayerHasResourceVisibility::GetTypeName() { return "REQUIREMENT_PLAYER_HAS_RESOURCE_VISIBILITY"; }

// Linux XP2 RVA 0x2384ee0
void PlayerHasResourceVisibility::GetTypeInfo(GameEffects::TypeInfo &) {}

// Linux XP2 RVA 0x2385000
// Linux XP2 RVA 0x2385060
PlayerHasResourceVisibility::~PlayerHasResourceVisibility() {
    m_OnPlayerResourceVisibilityChanged.Unsubscribe();
}

// Linux XP2 RVA 0x23850d0
void PlayerHasResourceVisibility::OnPlayerResourceVisibilityChanged(
    const GameEffects::PlayerReference & a,
    GameCore::ResourceTypes b) {
    const auto* context = SimpleRequirement::GetContext()->QueryInterface<IPlayerInterface>()->GetPlayer();
    if (context == a && m_ResourceType == b) Invalidate();
}

// Linux XP2 RVA 0x2385080
RequirementState PlayerHasResourceVisibility::Test() {
    const auto* player = GetContext()->QueryInterface<IPlayerInterface>()->GetPlayer();
    return player && player->GetResources().IsResourceVisible(m_ResourceType)
        ? RequirementState::Met : RequirementState::NotMet;
}

} // namespace GameEffects::Requirements
