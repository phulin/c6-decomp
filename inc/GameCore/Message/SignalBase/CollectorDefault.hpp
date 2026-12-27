#pragma once

#include "Libraries.hpp"

#include "CollectorResult.hpp"

namespace GameCore::Message::SignalBase {

template<class ResultType>
struct CollectorDefault {
    using CollectorResult = void;
    // XP2 declaration 0x2027060
    void Result();
    // XP2 declaration 0x2027090
    bool operator()();
};

} // namespace GameCore::Message::SignalBase
