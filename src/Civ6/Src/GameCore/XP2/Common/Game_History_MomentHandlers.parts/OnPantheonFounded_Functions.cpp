#include "Reconstruction/inc/GameCore/Game/History/OnPantheonFounded/Functions.hpp"
#include "Civ6/Src/GameCore/Core/Common/Context_Globals.h"
#include "Reconstruction/inc/GameCore/Game/Functions.hpp"
#include "Civ6/Src/GameCore/XP2/Common/Game_History_Manager.h"
#include "Civ6/Src/GameCore/XP2/Common/Game_History_Moment.h"
#include "Civ6/Src/GameCore/Shared/Base/Game_Instance.h"
#include "Civ6/Src/GameCore/XP2/Common/Game_Signals.h"
#include "Civ6/Src/GameCore/Shared/Signals.parts/Signal.inl"
#include "Civ6/Src/GameCore/XP2/Common/Player_Instance.h"
#include "Civ6/Src/GameCore/XP2/Common/Player_Manager.h"
#include "Civ6/Src/GameCore/XP2/Common/Player_Religion.h"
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

} // namespace GameCore::Game::History::OnPantheonFounded
