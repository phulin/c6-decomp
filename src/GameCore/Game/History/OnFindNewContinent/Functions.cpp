#include "GameCore/Game/History/OnFindNewContinent/Functions.hpp"
#include "GameCore/Context/Globals.hpp"
#include "GameCore/Game/Functions.hpp"
#include "GameCore/Game/History/Manager.hpp"
#include "GameCore/Game/History/Moment.hpp"
#include "GameCore/Game/Instance.hpp"
#include "GameCore/Game/Signals.hpp"
#include "GameCore/Message/Signal.inl"
#include "GameCore/Player/Instance.hpp"
#include "GameCore/Player/Manager.hpp"
#include "au/GameCore/Game/History/OnFindNewContinent/Functions.cpp.h"

namespace GameCore::Game::History::OnFindNewContinent {

// Linux XP2 RVA 0x29e1b90
Message::Handle SubscribeToSignal() {
    return Game::GetInstance().GetSignals().OnFindNewContinent.Subscribe(&HandleSignal);
}

// Linux XP2 RVA 0x29e1c00
void HandleSignal(PlayerTypes ePlayer, ContinentTypes eContinent) {
    if (!Context::Globals::GetPlayer(ePlayer).HasFoundAnyNewContinent()) return;
    if (!Context::Globals::EditGame()) return;
    auto& history = Manager::Edit();
    for (const auto* other : Context::Globals::GetPlayerManager().GetWasEverAliveMajors()) {
        if (other && other->GetID() != ePlayer && other->HasFoundContinent(eContinent)) return;
    }
    Moment moment(MomentTypes::MOMENT_FIND_NEW_CONTINENT_FIRST_IN_WORLD, ePlayer, PlotCoord());
    moment.SetExtraData(MomentDataTypes::MOMENT_DATA_CONTINENT, static_cast<int>(eContinent));
    history.HandleMoment(moment);
}

// Linux XP2 RVA 0x29e1d10
void UnsubscribeFromSignal(Message::Handle handle) {
    if (Game::IsInstanced()) Game::GetInstance().GetSignals().OnFindNewContinent.Unsubscribe(handle);
    handle.clear();
}

} // namespace GameCore::Game::History::OnFindNewContinent
