#pragma once
#include "GameCore/Game/History/IHistoricMomentDispatcher.hpp"
#include "GameCore/Context/Globals.hpp"
#include "GameCore/Game/History/Manager.hpp"
#include "GameCore/Game/History/Moment.hpp"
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
namespace GameCore::Game::History {
inline IHistoricMomentDispatcher::~IHistoricMomentDispatcher() = default;
}
