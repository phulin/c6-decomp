#pragma once

#include "GameCore/Message/Handle.hpp"

namespace GameCore::Message {

class ISignal {
public:
    ISignal();
    virtual bool Unsubscribe(Handle&) = 0;
};

} // namespace GameCore::Message
