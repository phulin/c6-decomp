#include "GameEffects/Requirements/PlayerHasResourceOwned.hpp"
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

// Linux XP2 RVA 0x23be400
const char * PlayerHasResourceOwned::GetTypeName() { return "REQUIREMENT_PLAYER_HAS_RESOURCE_OWNED"; }

// Linux XP2 RVA 0x23be410
void PlayerHasResourceOwned::GetTypeInfo(GameEffects::TypeInfo &) {}

// Linux XP2 RVA 0x23be530
// Linux XP2 RVA 0x23be590
PlayerHasResourceOwned::~PlayerHasResourceOwned() {
    m_OnPlayerResourcesChanged.Unsubscribe();
}

// Linux XP2 RVA 0x23be600
void PlayerHasResourceOwned::OnPlayerResourcesChanged(
    const GameEffects::PlayerReference & a,
    GameCore::ResourceTypes b) {
    const auto* context = GetContext()->QueryInterface<IPlayerInterface>()->GetPlayer();
    if (context == a && m_ResourceType == b) Invalidate();
}

// Linux XP2 RVA 0x23be5b0
RequirementState PlayerHasResourceOwned::Test() {
    const auto* player = GetContext()->QueryInterface<IPlayerInterface>()->GetPlayer();
    if (player) {
        if (player->GetResources().HasResource(m_ResourceType, GameCore::ResourceOwnershipTypes::RESOURCE_OWNERSHIP_OWNED))
            return RequirementState::Met;
    }
    return RequirementState::NotMet;
}

} // namespace GameEffects::Requirements
