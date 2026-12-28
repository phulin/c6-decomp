#include "GameEffects/Requirements/PlayerHasResourceVisibility.hpp"
#include "GameCore/AI/ValueManager.hpp"
#include "GameCore/City/Instance.hpp"
#include "GameCore/Map/Improvement/Yields.hpp"
#include "GameCore/Player/Instance.hpp"
#include "GameCore/Player/Resources.hpp"
#include "GameEffects/RequirementParameters.hpp"
#include "GameEffects/ArgumentProcessor.hpp"
#include "GameEffects/TypeInfo.hpp"
#include "GameEffects/TypeInfoArgument.hpp"
#include "GameEffects/IModifierObject.hpp"
#include "GameEffects/IPlayerInterface.hpp"
#include "GameEffects/Instance.hpp"
#include "GameCore/Definitions/Functions.hpp"
#include "GameCore/Definition/Resource.hpp"
#include "GameCore/Definition/DefinitionCollectionWithTypeIndex.inl"
#include "GameCore/Game/Signals.hpp"
#include "GameCore/Message/Signal.inl"
#include "au/GameEffects/Requirements/PlayerHasResourceVisibility.cpp.h"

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
    const auto* context = GetContext()->QueryInterface<IPlayerInterface>()->GetPlayer();
    if (context == a && m_ResourceType == b) Invalidate();
}

// Linux XP2 RVA 0x2384ef0
bool PlayerHasResourceVisibility::OnInitialize(const RequirementParameters& parameters) {
    ArgumentProcessor args(parameters);
    m_ResourceType = GameCore::ResourceTypes(
        args.GetDefinitionIndex("ResourceType", GameCore::Definitions::GetResourceDefinitions(), UINT32_MAX));
    auto& signals = parameters.GameEffects.GetSignals();
    m_OnPlayerResourceVisibilityChanged = signals.OnPlayerResourceVisibilityChanged.Subscribe(
        // Linux XP2 RVA 0x2403a30
        [this](GameCore::Player::Instance* const& player, GameCore::ResourceTypes resource) {
            OnPlayerResourceVisibilityChanged(player, resource);
        });
    return true;
}

// Linux XP2 RVA 0x2385080
RequirementState PlayerHasResourceVisibility::Test() {
    const auto* player = GetContext()->QueryInterface<IPlayerInterface>()->GetPlayer();
    if (player && player->GetResources().IsResourceVisible(m_ResourceType))
        return RequirementState::Met;
    return RequirementState::NotMet;
}

} // namespace GameEffects::Requirements

#include "GameEffects/IRequirementFactory.hpp"
#include "GameEffects/AutoRegister.inl"
#include "GameEffects/Factories/RequirementFactory.inl"
#include "GameEffects/Requirements/PlayerHasResourceVisibility.hpp"
namespace {
GameEffects::AutoRegister<GameEffects::IRequirementFactory, GameEffects::Factories::RequirementFactory<GameEffects::Requirements::PlayerHasResourceVisibility>> autoregPlayerHasResourceVisibility;
}
