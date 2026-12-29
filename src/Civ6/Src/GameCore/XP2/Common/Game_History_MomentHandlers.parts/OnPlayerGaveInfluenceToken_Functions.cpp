#include "Reconstruction/inc/GameCore/Game/History/OnPlayerGaveInfluenceToken/Functions.hpp"
#include "Civ6/Src/GameCore/Core/Common/Context_Globals.h"
#include "Reconstruction/inc/GameCore/Game/Functions.hpp"
#include "Civ6/Src/GameCore/XP2/Common/Game_History_Manager.h"
#include "Civ6/Src/GameCore/XP2/Common/Game_History_Moment.h"
#include "Civ6/Src/GameCore/Shared/Base/Game_Instance.h"
#include "Civ6/Src/GameCore/XP2/Common/Game_Signals.h"
#include "Civ6/Src/GameCore/Shared/Signals.parts/Signal.inl"
#include "Civ6/Src/GameCore/XP2/Common/Player_Influence.h"
#include "Civ6/Src/GameCore/XP2/Common/Player_Instance.h"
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
    if (eSuzerainBeforeChange == suzerain) return;
    if (suzerain == pkGivingPlayer->GetID() && pkReceivingPlayer->GetInfluence().GetSuzerainChangedCount() == 1) {
        Moment moment(MomentTypes::MOMENT_PLAYER_GAVE_ENVOY_BECAME_SUZERAIN_FIRST_IN_WORLD,
                      pkGivingPlayer->GetID(), PlotCoord());
        moment.SetExtraData(MomentDataTypes::MOMENT_DATA_CITY_STATE_PLAYER, static_cast<int>(pkReceivingPlayer->GetID()));
        history.HandleMoment(moment);
    }
    if (eSuzerainBeforeChange == PlayerTypes::NO_PLAYER) return;
    if (bLevyActiveBeforeChange && !levyActive && eSuzerainBeforeChange != pkGivingPlayer->GetID()) {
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

} // namespace GameCore::Game::History::OnPlayerGaveInfluenceToken
