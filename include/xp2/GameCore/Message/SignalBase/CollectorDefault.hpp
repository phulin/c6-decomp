#pragma once

#include "xp2/types.hpp"

namespace xp2::GameCore::Message::SignalBase {

template<> class CollectorDefault<xp2::Type<"void">> {
public:
    // XP2 declaration 0x2027060
    void Result();
    // XP2 declaration 0x2027090
    bool operator()();
};

} // namespace xp2::GameCore::Message::SignalBase
