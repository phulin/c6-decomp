#pragma once

#include "Libraries.hpp"

namespace GameCore::Messages { class BaseMessage; }

#include "fastdelegate/FastDelegate1.hpp"

namespace GameCore::Messages {

using messageSendFunction = fastdelegate::FastDelegate1<GameCore::Messages::BaseMessage &, void>;

} // namespace GameCore::Messages
