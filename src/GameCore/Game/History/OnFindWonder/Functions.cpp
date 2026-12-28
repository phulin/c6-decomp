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





} // namespace GameCore::Game::History::OnFindWonder
