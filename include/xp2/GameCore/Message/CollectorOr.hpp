#pragma once

#include "xp2/types.hpp"

namespace xp2::GameCore::Message {

template<> class CollectorOr<xp2::Type<"bool">> {
public:
    // XP2 declaration 0x2026e30
    CollectorOr();
    // XP2 declaration 0x2026e40
    // DWARF: CollectorResult Result();
    xp2::Type<"CollectorResult"> Result();
    // XP2 declaration 0x2026e70
    bool operator()(bool r);
private:
    xp2::Type<"CollectorResult"> m_result;  // 0x0
};

} // namespace xp2::GameCore::Message
