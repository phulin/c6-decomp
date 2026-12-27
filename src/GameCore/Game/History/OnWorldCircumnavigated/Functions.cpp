#include "GameCore/Game/History/OnWorldCircumnavigated/Functions.hpp"
#include "GameCore/Context/Globals.hpp"
#include "GameCore/Game/Functions.hpp"
#include "GameCore/Game/History/Manager.hpp"
#include "GameCore/Game/History/Moment.hpp"
#include "GameCore/Game/Instance.hpp"
#include "GameCore/Game/Signals.hpp"
#include "GameCore/Message/Signal.inl"
#include "GameCore/Player/Instance.hpp"
#include "GameCore/Player/Manager.hpp"
#include "au/GameCore/Game/History/OnWorldCircumnavigated/Functions.cpp.h"

namespace GameCore::Game::History::OnWorldCircumnavigated {

// Linux XP2 RVA 0x29e32f0
Message::Handle SubscribeToSignal() {
    return Game::GetInstance().GetSignals().OnWorldCircumnavigated.Subscribe(&HandleSignal);
}

// Linux XP2 RVA 0x29e3360
void HandleSignal(PlayerTypes ePlayer, const PlotCoord& kLocation) {
    if (!Context::Globals::EditGame()) return;
    auto& history = Manager::Edit();
    auto type = MomentTypes::MOMENT_WORLD_CIRCUMNAVIGATED_FIRST_IN_WORLD;
    for (const auto* other : Context::Globals::GetPlayerManager().GetWasEverAliveMajors()) {
        if (other && other->GetID() != ePlayer && other->HasCircumnavigatedWorld()) {
            type = MomentTypes::MOMENT_WORLD_CIRCUMNAVIGATED;
            break;
        }
    }
    Moment moment(type, ePlayer, kLocation);
    history.HandleMoment(moment);
}

// Linux XP2 RVA 0x29e3460
void UnsubscribeFromSignal(Message::Handle handle) {
    if (Game::IsInstanced()) Game::GetInstance().GetSignals().OnWorldCircumnavigated.Unsubscribe(handle);
    handle.clear();
}

} // namespace GameCore::Game::History::OnWorldCircumnavigated
