#pragma once
#include "GameCore/Game/History/OnPlayerLevyMilitary/Functions.hpp"
#include "GameCore/Context/Globals.hpp"
#include "GameCore/Game/Functions.hpp"
#include "GameCore/Game/History/Manager.hpp"
#include "GameCore/Game/History/Moment.hpp"
#include "GameCore/Game/Instance.hpp"
#include "GameCore/Game/Signals.hpp"
#include "GameCore/Message/Signal.inl"
#include "GameCore/City/Instance.hpp"
#include "GameCore/Map/Instance.hpp"
#include "GameCore/Map/Plot/Instance.hpp"
#include "GameCore/Player/Cities.hpp"
#include "GameCore/Player/Instance.hpp"
#include "GameCore/Player/Manager.hpp"
namespace GameCore::Game::History::OnPlayerLevyMilitary {
inline void UnsubscribeFromSignal(Message::Handle handle) {
    if (Game::IsInstanced()) Game::GetInstance().GetSignals().OnPlayerLevyMilitary.Unsubscribe(handle);
    handle.clear();
}
}
