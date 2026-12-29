#include "Reconstruction/inc/GameCore/Game/History/OnWorldCircumnavigated/Functions.hpp"
#include "Civ6/Src/GameCore/Core/Common/Context_Globals.h"
#include "Reconstruction/inc/GameCore/Game/Functions.hpp"
#include "Civ6/Src/GameCore/XP2/Common/Game_History_Manager.h"
#include "Civ6/Src/GameCore/XP2/Common/Game_History_Moment.h"
#include "Civ6/Src/GameCore/Shared/Base/Game_Instance.h"
#include "Civ6/Src/GameCore/XP2/Common/Game_Signals.h"
#include "Civ6/Src/GameCore/Shared/Signals.parts/Signal.inl"
#include "Civ6/Src/GameCore/XP2/Common/Player_Instance.h"
#include "Civ6/Src/GameCore/XP2/Common/Player_Manager.h"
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

} // namespace GameCore::Game::History::OnWorldCircumnavigated
