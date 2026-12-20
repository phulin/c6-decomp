#include "GameEffects/Requirements/PlayerHasResourceImproved.hpp"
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

// Linux XP2 RVA 0x23f3090
const char * PlayerHasResourceImproved::GetTypeName() { return "REQUIREMENT_PLAYER_HAS_RESOURCE_IMPROVED"; }

// Linux XP2 RVA 0x23f30a0
void PlayerHasResourceImproved::GetTypeInfo(GameEffects::TypeInfo &) {}

// Linux XP2 RVA 0x23f31c0
// Linux XP2 RVA 0x23f3220
PlayerHasResourceImproved::~PlayerHasResourceImproved() {
    m_OnPlayerResourcesChanged.Unsubscribe();
}

// Linux XP2 RVA 0x23f3330
void PlayerHasResourceImproved::OnPlayerResourcesChanged(
    const GameEffects::PlayerReference & a,
    GameCore::ResourceTypes b) {
    const auto* context = GetContext()->QueryInterface<IPlayerInterface>()->GetPlayer();
    if (context == a && m_ResourceType == b) Invalidate();
}

} // namespace GameEffects::Requirements
