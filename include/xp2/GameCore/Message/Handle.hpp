#pragma once

#include "xp2/types.hpp"

namespace xp2::GameCore::Message {

class Handle {
public:
    // XP2 declaration 0x200d9c0
    size_t get() const;
private:
    size_t m_handle;  // 0x0
    GameCore::Message::ISignal * m_event;  // 0x8
};

} // namespace xp2::GameCore::Message
