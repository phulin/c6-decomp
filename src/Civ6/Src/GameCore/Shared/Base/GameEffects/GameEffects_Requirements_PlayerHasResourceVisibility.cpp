#include "Civ6/Src/GameCore/Shared/Base/GameEffects/GameEffects_Requirements_PlayerHasResourceVisibility.h"
#include "Civ6/Src/GameCore/XP2/Common/AI/Value_Manager.h"
#include "Civ6/Src/GameCore/XP2/Common/City_Instance.h"
#include "Civ6/Src/GameCore/XP2/Common/Improvement_Yields.h"
#include "Civ6/Src/GameCore/XP2/Common/Player_Instance.h"
#include "Civ6/Src/GameCore/XP2/Common/Player_Resources.h"
#include "Civ6/Src/GameCore/Core/Common/GameEffects/GameEffects_Interfaces.h"
#include "Civ6/Src/GameCore/Core/Common/GameEffects/GameEffects_ArgumentProcessing.h"
#include "Civ6/Src/GameCore/Core/Common/GameEffects/GameEffects_TypeInfo.h"
#include "Civ6/Src/GameCore/Core/Common/GameEffects/GameEffects_Interfaces_ModifierObject.h"
#include "Civ6/Src/GameCore/XP2/Common/GameEffects/GameEffects_Interfaces_Objects.h"
#include "Civ6/Src/GameCore/Core/Common/GameEffects/GameEffects_Instance.h"
#include "Reconstruction/inc/GameCore/Definitions/Functions.hpp"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_Resource.h"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_Infrastructure.parts/DefinitionCollectionWithTypeIndex.inl"
#include "Civ6/Src/GameCore/XP2/Common/Game_Signals.h"
#include "Civ6/Src/GameCore/Shared/Signals.parts/Signal.inl"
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

#include "Civ6/Src/GameCore/Core/Common/GameEffects/GameEffects_Interfaces_Factories.h"
#include "Civ6/Src/GameCore/Core/Common/GameEffects/GameEffects_Registry.parts/AutoRegister.inl"
#include "Civ6/Src/GameCore/Core/Common/GameEffects/GameEffects_Factories_SimpleRequirementFactory.parts/RequirementFactory.inl"
namespace {
GameEffects::AutoRegister<GameEffects::IRequirementFactory, GameEffects::Factories::RequirementFactory<GameEffects::Requirements::PlayerHasResourceVisibility>> autoregPlayerHasResourceVisibility;
}
