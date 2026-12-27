#include "GameCore/Game/History/OnPlayerGaveInfluenceToken/Functions.hpp"
#include "GameCore/Context/Globals.hpp"
#include "GameCore/Game/Functions.hpp"
#include "GameCore/Game/History/Manager.hpp"
#include "GameCore/Game/History/Moment.hpp"
#include "GameCore/Game/Instance.hpp"
#include "GameCore/Game/Signals.hpp"
#include "GameCore/Message/Signal.inl"
#include "GameCore/Player/Influence.hpp"
#include "GameCore/Player/Instance.hpp"
#include "au/GameCore/Game/History/OnPlayerGaveInfluenceToken/Functions.cpp.h"

namespace GameCore::Game::History::OnPlayerGaveInfluenceToken {

// Linux XP2 RVA 0x29e2430
Message::Handle SubscribeToSignal() {
    return Game::GetInstance().GetSignals().OnPlayerGaveInfluenceToken.Subscribe(&HandleSignal);
}

// Linux XP2 RVA 0x29e24a0
void HandleSignal(const Player::Instance* pkGivingPlayer,
                  const Player::Instance* pkReceivingPlayer,
                  int iNumTokens,
                  PlayerTypes eSuzerainBeforeChange,
                  bool bLevyActiveBeforeChange) {
    if (!Context::Globals::EditGame()) return;
    auto& history = Manager::Edit();
    if (!pkGivingPlayer || !pkReceivingPlayer || !pkGivingPlayer->IsAlive() || !pkReceivingPlayer->IsAlive())
        return;
    const auto suzerain = pkReceivingPlayer->GetInfluence().GetSuzerain();
    const bool levyActive = pkReceivingPlayer->GetInfluence().HasLevyActive();
    if (suzerain == eSuzerainBeforeChange) return;
    if (suzerain == pkGivingPlayer->GetID() && pkReceivingPlayer->GetInfluence().GetSuzerainChangedCount() == 1) {
        Moment moment(MomentTypes::MOMENT_PLAYER_GAVE_ENVOY_BECAME_SUZERAIN_FIRST_IN_WORLD,
                      pkGivingPlayer->GetID(), PlotCoord());
        moment.SetExtraData(MomentDataTypes::MOMENT_DATA_CITY_STATE_PLAYER, static_cast<int>(pkReceivingPlayer->GetID()));
        history.HandleMoment(moment);
    }
    if (eSuzerainBeforeChange == PlayerTypes::NO_PLAYER) return;
    if (bLevyActiveBeforeChange && !levyActive && pkGivingPlayer->GetID() != eSuzerainBeforeChange) {
        Moment moment(MomentTypes::MOMENT_PLAYER_GAVE_ENVOY_CANCELED_LEVY, pkGivingPlayer->GetID(), PlotCoord());
        moment.SetExtraData(MomentDataTypes::MOMENT_DATA_CITY_STATE_PLAYER, static_cast<int>(pkReceivingPlayer->GetID()));
        moment.SetExtraData(MomentDataTypes::MOMENT_DATA_TARGET_PLAYER, static_cast<int>(eSuzerainBeforeChange));
        history.HandleMoment(moment);
    }
    if (pkGivingPlayer->IsAtWarWith(eSuzerainBeforeChange)) {
        Moment moment(MomentTypes::MOMENT_PLAYER_GAVE_ENVOY_CANCELED_SUZERAIN_DURING_WAR,
                      pkGivingPlayer->GetID(), PlotCoord());
        moment.SetExtraData(MomentDataTypes::MOMENT_DATA_CITY_STATE_PLAYER, static_cast<int>(pkReceivingPlayer->GetID()));
        moment.SetExtraData(MomentDataTypes::MOMENT_DATA_TARGET_PLAYER, static_cast<int>(eSuzerainBeforeChange));
        history.HandleMoment(moment);
    }
}

// Linux XP2 RVA 0x29e26f0
void UnsubscribeFromSignal(Message::Handle handle) {
    if (Game::IsInstanced()) Game::GetInstance().GetSignals().OnPlayerGaveInfluenceToken.Unsubscribe(handle);
    handle.clear();
}

} // namespace GameCore::Game::History::OnPlayerGaveInfluenceToken
