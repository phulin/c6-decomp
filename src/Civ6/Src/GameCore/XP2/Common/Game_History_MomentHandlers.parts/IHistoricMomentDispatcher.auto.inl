#pragma once
#include "Civ6/Src/GameCore/XP2/Common/Game_History_MomentHandlers.h"
#include "Civ6/Src/GameCore/Core/Common/Context_Globals.h"
#include "Civ6/Src/GameCore/XP2/Common/Game_History_Manager.h"
#include "Civ6/Src/GameCore/XP2/Common/Game_History_Moment.h"
namespace GameCore::Game::History {
inline void IHistoricMomentDispatcher::HandleMoment(GameCore::Game::History::Moment & moment) {
    if (Context::Globals::EditGame()) {
        auto& manager = Manager::Edit();
        manager.HandleMoment(moment);
    }
}
}
namespace GameCore::Game::History {
inline void IHistoricMomentDispatcher::Shutdown() {
    for (auto& handle : m_Handles) handle.Unsubscribe();
}
}
