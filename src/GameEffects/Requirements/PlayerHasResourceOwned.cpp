#include "GameEffects/Requirements/PlayerHasResourceOwned.hpp"
#include "GameCore/AI/ValueManager.hpp"
#include "GameCore/City/Instance.hpp"
#include "GameCore/Map/Improvement/Yields.hpp"
#include "GameCore/Player/Instance.hpp"
#include "GameCore/Player/Resources.hpp"
#include "GameCore/Definitions/GetResourceDefinitions.hpp"
#include "GameCore/Game/Signals.hpp"
#include "GameCore/Message/Signal.inl"
#include "GameEffects/ArgumentProcessor.hpp"
#include "GameEffects/Instance.hpp"
#include "GameEffects/RequirementParameters.hpp"
#include "GameEffects/TypeInfo.hpp"
#include "GameEffects/TypeInfoArgument.hpp"
#include "GameEffects/IModifierObject.hpp"
#include "GameEffects/IPlayerInterface.hpp"
#include "au/GameEffects/Requirements/PlayerHasResourceOwned.cpp.h"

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

// Linux XP2 RVA 0x23be420
bool PlayerHasResourceOwned::OnInitialize(const GameEffects::RequirementParameters & parameters) {
    GameEffects::ArgumentProcessor args(parameters);
    m_ResourceType = GameCore::ResourceTypes(args.GetDefinitionIndex(
        "ResourceType", GameCore::Definitions::GetResourceDefinitions(), UINT32_MAX));
    auto& signals = parameters.GameEffects.GetSignals();
    m_OnPlayerResourcesChanged = signals.OnPlayerResourcesChanged.Subscribe(
        // Linux XP2 RVA 0x2414860
        [this](GameCore::Player::Instance * const& player, GameCore::ResourceTypes resource,
               GameCore::ResourceOwnershipTypes, int) {
            OnPlayerResourcesChanged(player, resource);
        });
    return true;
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

#include "GameEffects/IRequirementFactory.hpp"
#include "GameEffects/AutoRegister.inl"
#include "GameEffects/Factories/RequirementFactory.inl"
#include "GameEffects/Requirements/PlayerHasResourceOwned.hpp"
namespace {
GameEffects::AutoRegister<GameEffects::IRequirementFactory, GameEffects::Factories::RequirementFactory<GameEffects::Requirements::PlayerHasResourceOwned>> autoregPlayerHasResourceOwned;
}
