#include "GameEffects/Requirements/PlayerIsSuzerainBonusEnabled.hpp"
#include "GameCore/City/Instance.hpp"
#include "GameCore/Game/DiplomaticRelations.hpp"
#include "GameCore/Player/EventManager.hpp"
#include "GameCore/Player/Instance.hpp"
#include "GameCore/Player/Stats.hpp"
#include "GameEffects/ArgumentProcessor.hpp"
#include "GameEffects/Instance.hpp"
#include "GameEffects/RequirementParameters.hpp"
#include "GameEffects/Requirements/PlayerIsSuzerainOfX.hpp"
#include "GameEffects/TypeInfo.hpp"
#include "GameEffects/TypeInfoArgument.hpp"
#include "GameCore/Game/Signals.hpp"
#include "GameCore/Message/Signal.inl"
#include "GameEffects/IModifierObject.hpp"
#include "GameEffects/IPlayerInterface.hpp"
#include "GameCore/Player/Influence.hpp"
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

#include "GameEffects/IRequirementFactory.hpp"
#include "GameEffects/AutoRegister.inl"
#include "GameEffects/Factories/RequirementFactory.inl"
#include "GameEffects/Requirements/PlayerIsSuzerainBonusEnabled.hpp"
namespace {
GameEffects::AutoRegister<GameEffects::IRequirementFactory, GameEffects::Factories::RequirementFactory<GameEffects::Requirements::PlayerIsSuzerainBonusEnabled>> autoregPlayerIsSuzerainBonusEnabled;
}
