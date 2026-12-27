#include "GameCore/Game/History/OnPantheonFounded/Functions.hpp"
#include "GameCore/Context/Globals.hpp"
#include "GameCore/Game/Functions.hpp"
#include "GameCore/Game/History/Manager.hpp"
#include "GameCore/Game/History/Moment.hpp"
#include "GameCore/Game/Instance.hpp"
#include "GameCore/Game/Signals.hpp"
#include "GameCore/Message/Signal.inl"
#include "GameCore/Player/Instance.hpp"
#include "GameCore/Player/Manager.hpp"
#include "GameCore/Player/Religion.hpp"
#include "au/GameCore/Game/History/OnPantheonFounded/Functions.cpp.h"

namespace GameCore::Game::History::OnPantheonFounded {

// Linux XP2 RVA 0x29e2260
Message::Handle SubscribeToSignal() {
    return Game::GetInstance().GetSignals().OnPantheonFounded.Subscribe(&HandleSignal);
}

// Linux XP2 RVA 0x29e22d0
void HandleSignal(PlayerTypes ePlayer, BeliefTypes eBelief) {
    if (!Context::Globals::EditGame()) return;
    auto& history = Manager::Edit();
    if (ePlayer == PlayerTypes::NO_PLAYER) return;
    auto type = MomentTypes::MOMENT_PANTHEON_FOUNDED_FIRST_IN_WORLD;
    for (const auto* other : Context::Globals::GetPlayerManager().GetAlive()) {
        if (other && other->GetID() != ePlayer && other->GetReligion().HasCreatedPantheon()) {
            type = MomentTypes::MOMENT_PANTHEON_FOUNDED;
            break;
        }
    }
    Moment moment(type, ePlayer, PlotCoord());
    moment.SetExtraData(MomentDataTypes::MOMENT_DATA_BELIEF, static_cast<int>(eBelief));
    history.HandleMoment(moment);
}

// Linux XP2 RVA 0x29e23f0
void UnsubscribeFromSignal(Message::Handle handle) {
    if (Game::IsInstanced()) Game::GetInstance().GetSignals().OnPantheonFounded.Unsubscribe(handle);
    handle.clear();
}

} // namespace GameCore::Game::History::OnPantheonFounded
