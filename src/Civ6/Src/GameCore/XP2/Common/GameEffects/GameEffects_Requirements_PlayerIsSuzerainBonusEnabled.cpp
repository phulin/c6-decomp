#include "Civ6/Src/GameCore/XP2/Common/GameEffects/GameEffects_Requirements_PlayerIsSuzerainBonusEnabled.h"
#include "Civ6/Src/GameCore/XP2/Common/City_Instance.h"
#include "Civ6/Src/GameCore/XP2/Common/Game_Diplomacy.h"
#include "Civ6/Src/GameCore/XP2/Common/Player_EventManager.h"
#include "Civ6/Src/GameCore/XP2/Common/Player_Instance.h"
#include "Civ6/Src/GameCore/XP2/Common/Player_Stats.h"
#include "Civ6/Src/GameCore/Core/Common/GameEffects/GameEffects_ArgumentProcessing.h"
#include "Civ6/Src/GameCore/Core/Common/GameEffects/GameEffects_Instance.h"
#include "Civ6/Src/GameCore/Core/Common/GameEffects/GameEffects_Interfaces.h"
#include "Civ6/Src/GameCore/Shared/Base/GameEffects/GameEffects_Requirements_PlayerIsSuzerainOfX.h"
#include "Civ6/Src/GameCore/Core/Common/GameEffects/GameEffects_TypeInfo.h"
#include "Civ6/Src/GameCore/XP2/Common/Game_Signals.h"
#include "Civ6/Src/GameCore/Shared/Signals.parts/Signal.inl"
#include "Civ6/Src/GameCore/Core/Common/GameEffects/GameEffects_Interfaces_ModifierObject.h"
#include "Civ6/Src/GameCore/XP2/Common/GameEffects/GameEffects_Interfaces_Objects.h"
#include "Civ6/Src/GameCore/XP2/Common/Player_Influence.h"
#include "au/GameEffects/Requirements/PlayerIsSuzerainBonusEnabled.cpp.h"

namespace GameEffects::Requirements {

// Linux XP2 RVA 0x23f3c50
const char * PlayerIsSuzerainBonusEnabled::GetTypeName() { return "REQUIREMENT_PLAYER_IS_SUZERAIN_BONUS_ENABLED"; }

// Linux XP2 RVA 0x23f3c60
void PlayerIsSuzerainBonusEnabled::GetTypeInfo(GameEffects::TypeInfo &) {}

// Linux XP2 RVA 0x23f3d20
// Linux XP2 RVA 0x23f3d80
PlayerIsSuzerainBonusEnabled::~PlayerIsSuzerainBonusEnabled() {
    m_OnPlayerSuzerainUniqueBonusDisableChangedEventHandle.Unsubscribe();
}

// Linux XP2 RVA 0x23f3c70
bool PlayerIsSuzerainBonusEnabled::OnInitialize(const RequirementParameters& parameters) {
    auto& signals = parameters.GameEffects.GetSignals();
    m_OnPlayerSuzerainUniqueBonusDisableChangedEventHandle = signals.OnPlayerSuzerainUniqueBonusDisableChanged.Subscribe(
        // Linux XP2 RVA 0x241a980
        [this](GameCore::Player::Instance* const& affectedMinorPlayer, bool disabled) {
            OnPlayerSuzerainUniqueBonusDisableChanged(affectedMinorPlayer, disabled);
        });
    return true;
}

// Linux XP2 RVA 0x23f3da0
RequirementState PlayerIsSuzerainBonusEnabled::Test() {
    const auto* view = GetContext()->QueryInterface<IPlayerInterface>();
    const auto* player = view ? view->GetPlayer() : nullptr;
    if (!player) return RequirementState::NeverMet;
    return !player->GetInfluence().IsSuzerainUniqueBonusDisabled()
        ? RequirementState::Met : RequirementState::NotMet;
}

// Linux XP2 RVA 0x23f3de0
void PlayerIsSuzerainBonusEnabled::OnPlayerSuzerainUniqueBonusDisableChanged(
    const GameEffects::PlayerReference& affectedMinorPlayer, bool) {
    const auto* view = GetContext()->QueryInterface<IPlayerInterface>();
    if (view && affectedMinorPlayer) {
        const auto affectedMinorPlayerId = affectedMinorPlayer->GetID();
        if (affectedMinorPlayerId == view->GetPlayerId()) {
            Invalidate();
        }
    }
}

} // namespace GameEffects::Requirements

#include "Civ6/Src/GameCore/Core/Common/GameEffects/GameEffects_Interfaces_Factories.h"
#include "Civ6/Src/GameCore/Core/Common/GameEffects/GameEffects_Registry.parts/AutoRegister.inl"
#include "Civ6/Src/GameCore/Core/Common/GameEffects/GameEffects_Factories_SimpleRequirementFactory.parts/RequirementFactory.inl"
namespace {
GameEffects::AutoRegister<GameEffects::IRequirementFactory, GameEffects::Factories::RequirementFactory<GameEffects::Requirements::PlayerIsSuzerainBonusEnabled>> autoregPlayerIsSuzerainBonusEnabled;
}
