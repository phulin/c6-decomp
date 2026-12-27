#pragma once

#include "Libraries.hpp"

#include "CollectorResult.hpp"

namespace GameCore::Message {

template<class TResult>
struct CollectorOr {
    using CollectorResult = TResult;
private:
    CollectorResult m_result;
public:
    // XP2 declaration 0x2026e30
    CollectorOr();
    // XP2 declaration 0x2026e70
    TResult operator()(TResult r);
    // XP2 declaration 0x2026e40
    CollectorResult Result();
};

} // namespace GameCore::Message
