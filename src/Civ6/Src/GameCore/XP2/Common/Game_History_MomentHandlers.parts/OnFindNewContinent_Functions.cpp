#include "Reconstruction/inc/GameCore/Game/History/OnFindNewContinent/Functions.hpp"
#include "Civ6/Src/GameCore/Core/Common/Context_Globals.h"
#include "Reconstruction/inc/GameCore/Game/Functions.hpp"
#include "Civ6/Src/GameCore/XP2/Common/Game_History_Manager.h"
#include "Civ6/Src/GameCore/XP2/Common/Game_History_Moment.h"
#include "Civ6/Src/GameCore/Shared/Base/Game_Instance.h"
#include "Civ6/Src/GameCore/XP2/Common/Game_Signals.h"
#include "Civ6/Src/GameCore/Shared/Signals.parts/Signal.inl"
#include "Civ6/Src/GameCore/XP2/Common/Player_Instance.h"
#include "Civ6/Src/GameCore/XP2/Common/Player_Manager.h"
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

} // namespace GameCore::Game::History::OnFindNewContinent
