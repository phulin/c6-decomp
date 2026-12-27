#include "GameCore/Game/History/OnFindWonder/Functions.hpp"
#include "GameCore/Context/Globals.hpp"
#include "GameCore/Game/Functions.hpp"
#include "GameCore/Game/History/Manager.hpp"
#include "GameCore/Game/History/Moment.hpp"
#include "GameCore/Game/Instance.hpp"
#include "GameCore/Game/Signals.hpp"
#include "GameCore/Message/Signal.inl"
#include "GameCore/Player/Instance.hpp"
#include "GameCore/Player/Manager.hpp"
#include "au/GameCore/Game/History/OnFindWonder/Functions.cpp.h"

namespace GameCore::Game::History::OnFindWonder {

// Linux XP2 RVA 0x29e1d50
Message::Handle SubscribeToSignal() {
    return Game::GetInstance().GetSignals().OnFindWonder.Subscribe(&HandleSignal);
}

// Linux XP2 RVA 0x29e1dc0
void HandleSignal(PlayerTypes ePlayer, FeatureTypes eNaturalWonder, PlotCoord kLocation) {
    if (!Context::Globals::EditGame()) return;
    auto& history = Manager::Edit();
    bool first = true;
    for (const auto* other : Context::Globals::GetPlayerManager().GetWasEverAliveMajors()) {
        if (other && other->GetID() != ePlayer && other->GetRevealedFeature(eNaturalWonder)) {
            first = false;
            break;
        }
    }
    if (first) {
        Moment moment(MomentTypes::MOMENT_FIND_NATURAL_WONDER_FIRST_IN_WORLD, ePlayer, PlotCoord());
        moment.SetExtraData(MomentDataTypes::MOMENT_DATA_FEATURE, static_cast<int>(eNaturalWonder));
        history.HandleMoment(moment);
    } else {
        Moment moment(MomentTypes::MOMENT_FIND_NATURAL_WONDER, ePlayer, PlotCoord());
        moment.SetExtraData(MomentDataTypes::MOMENT_DATA_FEATURE, static_cast<int>(eNaturalWonder));
        history.HandleMoment(moment);
    }
}

// Linux XP2 RVA 0x29e1f10
void UnsubscribeFromSignal(Message::Handle handle) {
    if (Game::IsInstanced()) Game::GetInstance().GetSignals().OnFindWonder.Unsubscribe(handle);
    handle.clear();
}

} // namespace GameCore::Game::History::OnFindWonder
