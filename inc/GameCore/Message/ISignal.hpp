#pragma once

#include "Libraries.hpp"

namespace GameCore::Message { class Handle; }

namespace GameCore::Message {

class ISignal {
public:
    virtual bool Unsubscribe(GameCore::Message::Handle &) = 0;
};

} // namespace GameCore::Message
