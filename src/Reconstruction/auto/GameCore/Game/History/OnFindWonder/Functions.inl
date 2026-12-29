#pragma once
#include "Reconstruction/inc/GameCore/Game/History/OnFindWonder/Functions.hpp"
#include "Civ6/Src/GameCore/Core/Common/Context_Globals.h"
#include "Reconstruction/inc/GameCore/Game/Functions.hpp"
#include "Civ6/Src/GameCore/XP2/Common/Game_History_Manager.h"
#include "Civ6/Src/GameCore/XP2/Common/Game_History_Moment.h"
#include "Civ6/Src/GameCore/Shared/Base/Game_Instance.h"
#include "Civ6/Src/GameCore/XP2/Common/Game_Signals.h"
#include "Civ6/Src/GameCore/Shared/Signals.parts/Signal.inl"
#include "Civ6/Src/GameCore/XP2/Common/Player_Instance.h"
#include "Civ6/Src/GameCore/XP2/Common/Player_Manager.h"
namespace GameCore::Game::History::OnFindWonder {
inline void HandleSignal(PlayerTypes ePlayer, FeatureTypes eNaturalWonder, PlotCoord kLocation) {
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
}
namespace GameCore::Game::History::OnFindWonder {
inline void UnsubscribeFromSignal(Message::Handle handle) {
    if (Game::IsInstanced()) Game::GetInstance().GetSignals().OnFindWonder.Unsubscribe(handle);
    handle.clear();
}
}
