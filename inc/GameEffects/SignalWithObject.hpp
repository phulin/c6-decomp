#pragma once

#include "Libraries.hpp"

namespace GameEffects { class IModifierObject; }

#include "GameCore/Message/Signal.hpp"
#include "GameCore/Message/SignalBase/CollectorDefault.hpp"

namespace GameEffects {

using SignalWithObject = GameCore::Message::Signal<void (std::shared_ptr<GameEffects::IModifierObject> &), GameCore::Message::SignalBase::CollectorDefault<void> >;

} // namespace GameEffects
