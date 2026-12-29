#pragma once

#include "Reconstruction/inc/Libraries.hpp"

namespace GameCore::Message { class Handle; }

namespace GameCore::Message {

class ISignal {
public:
    virtual bool Unsubscribe(GameCore::Message::Handle &) = 0;
};

} // namespace GameCore::Message

namespace GameCore::Message { class ISignal; }

namespace GameCore::Message {

class Handle {
    size_t m_handle;
    GameCore::Message::ISignal * m_event;
public:
    // XP2 declaration 0x2d52050
    Handle();
    // XP2 declaration 0x2d52060
    Handle(size_t handle, GameCore::Message::ISignal * sig);
    // XP2 declaration 0x2d52070
    ~Handle();
    // XP2 declaration 0x2d520a0
    Handle(GameCore::Message::Handle && rhs);
    // XP2 declaration 0x2d520c0
    GameCore::Message::Handle & operator=(GameCore::Message::Handle && rhs);
    // XP2 declaration 0x2d520e0
    size_t clear();
    // XP2 declaration 0x200d9c0
    size_t get() const;
    // XP2 declaration 0x2d52080
    bool Unsubscribe();
};

inline std::size_t Handle::get() const { return m_handle; }
}
