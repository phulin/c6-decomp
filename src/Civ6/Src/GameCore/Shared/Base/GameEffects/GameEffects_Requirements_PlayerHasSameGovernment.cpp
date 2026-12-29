#include "Civ6/Src/GameCore/Shared/Base/GameEffects/GameEffects_Requirements_PlayerHasSameGovernment.h"
#include "Civ6/Src/GameCore/XP2/Common/City_BuildQueue.h"
#include "Civ6/Src/GameCore/XP2/Common/City_Districts.h"
#include "Civ6/Src/GameCore/XP2/Common/City_Instance.h"
#include "Civ6/Src/GameCore/XP2/Common/Configuration_Game.h"
#include "Civ6/Src/GameCore/XP2/Common/World_Congress.h"
#include "Civ6/Src/GameCore/Core/Common/Context_Globals.h"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_Difficulty.h"
#include "Civ6/Src/GameCore/XP2/Common/Game_Eras.h"
#include "Civ6/Src/GameCore/XP2/Common/Player_EventManager.h"
#include "Civ6/Src/GameCore/XP2/Common/Player_Instance.h"
#include "Civ6/Src/GameCore/XP2/Common/Player_Stats.h"
#include "Civ6/Src/GameCore/Core/Common/GameEffects/GameEffects_ArgumentProcessing.h"
#include "Civ6/Src/GameCore/Core/Common/GameEffects/GameEffects_Instance.h"
#include "Civ6/Src/GameCore/Core/Common/GameEffects/GameEffects_Interfaces.h"
#include "Civ6/Src/GameCore/Shared/XP1/GameEffects/GameEffects_Requirements_PlayerDistrictThreshold.h"
#include "Civ6/Src/GameCore/Shared/Base/GameEffects/GameEffects_Requirements_PlayerTypeMatches.h"
#include "Civ6/Src/GameCore/Core/Common/GameEffects/GameEffects_TypeInfo.h"
#include "Civ6/Src/GameCore/XP2/Common/Game_Signals.h"
#include "Civ6/Src/GameCore/Shared/Signals.parts/Signal.inl"
#include "Civ6/Src/GameCore/Core/Common/GameEffects/GameEffects_Interfaces_ModifierObject.h"
#include "Civ6/Src/GameCore/XP2/Common/GameEffects/GameEffects_Interfaces_Objects.h"
#include "Civ6/Src/GameCore/XP2/Common/Player_Culture.h"
#include "au/GameEffects/Requirements/PlayerHasSameGovernment.cpp.h"

namespace GameEffects::Requirements {

// Linux XP2 RVA 0x2385120
const char * PlayerHasSameGovernment::GetTypeName() { return "REQUIREMENT_PLAYER_HAS_SAME_GOVERNMENT"; }

// Linux XP2 RVA 0x2385130
void PlayerHasSameGovernment::GetTypeInfo(GameEffects::TypeInfo &) {}

// Linux XP2 RVA 0x23851f0
// Linux XP2 RVA 0x2385250
PlayerHasSameGovernment::~PlayerHasSameGovernment() {
    m_OnGovernmentChangedEventHandle.Unsubscribe();
}

// Linux XP2 RVA 0x2385140
bool PlayerHasSameGovernment::OnInitialize(const RequirementParameters& parameters) {
    auto& signals = parameters.GameEffects.GetSignals();
    m_OnGovernmentChangedEventHandle = signals.OnGovernmentEnacted.Subscribe(
        // Linux XP2 RVA 0x2403b10
        [this](const GameCore::Player::Instance* player, GameCore::GovernmentTypes government) {
            OnGovernmentChanged(player, government);
        });
    return true;
}

// Linux XP2 RVA 0x2385270
RequirementState PlayerHasSameGovernment::Test() {
    auto* owner = GetContext()->QueryInterface<IPlayerInterface>();
    auto* target = GetSubject()->QueryInterface<IPlayerInterface>();
    if (owner) {
        if (target) {
            const auto* context = owner->GetPlayer();
            const auto* subject = target->GetPlayer();
            const auto government = context->GetCulture().GetCurrentGovernment();
            if (government == subject->GetCulture().GetCurrentGovernment())
                return RequirementState::Met;
        }
    }
    return RequirementState::NotMet;
}

// Linux XP2 RVA 0x23852f0
void PlayerHasSameGovernment::OnGovernmentChanged(const GameCore::Player::Instance* player, GameCore::GovernmentTypes) {
    const auto playerID = player->GetID();
    auto* owner = GetContext()->QueryInterface<IPlayerInterface>();
    auto* target = GetSubject()->QueryInterface<IPlayerInterface>();
    if (owner) {
        if (target) {
            if (owner->GetPlayerId() == playerID || target->GetPlayerId() == playerID)
                Invalidate();
        }
    }
}

} // namespace GameEffects::Requirements

#include "Civ6/Src/GameCore/Core/Common/GameEffects/GameEffects_Interfaces_Factories.h"
#include "Civ6/Src/GameCore/Core/Common/GameEffects/GameEffects_Registry.parts/AutoRegister.inl"
#include "Civ6/Src/GameCore/Core/Common/GameEffects/GameEffects_Factories_SimpleRequirementFactory.parts/RequirementFactory.inl"
namespace {
GameEffects::AutoRegister<GameEffects::IRequirementFactory, GameEffects::Factories::RequirementFactory<GameEffects::Requirements::PlayerHasSameGovernment>> autoregPlayerHasSameGovernment;
}
