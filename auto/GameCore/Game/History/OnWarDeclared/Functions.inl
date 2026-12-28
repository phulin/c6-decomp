#pragma once
#include "GameCore/Game/History/OnWarDeclared/Functions.hpp"
#include "GameCore/Context/Globals.hpp"
#include "GameCore/Game/Functions.hpp"
#include "GameCore/Game/History/Manager.hpp"
#include "GameCore/Game/History/Moment.hpp"
#include "GameCore/Game/Instance.hpp"
#include "GameCore/Game/Signals.hpp"
#include "GameCore/Message/Signal.inl"
#include "GameCore/Player/Instance.hpp"
namespace GameCore::Game::History::OnWarDeclared {
inline void UnsubscribeFromSignal(Message::Handle handle) {
    if (Game::IsInstanced()) Game::GetInstance().GetSignals().OnWarDeclared.Unsubscribe(handle);
    handle.clear();
}
}
