#pragma once

#include "Libraries.hpp"

#include "GameCore/Message/Signal.hpp"
#include "GameCore/Message/SignalBase/CollectorDefault.hpp"

namespace GameEffects {

using Signal = GameCore::Message::Signal<void (), GameCore::Message::SignalBase::CollectorDefault<void> >;

} // namespace GameEffects
