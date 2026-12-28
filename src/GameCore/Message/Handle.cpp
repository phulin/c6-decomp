#include "GameCore/Message/Handle.hpp"
#include "GameCore/Message/ISignal.hpp"
#include "au/GameCore/Message/Handle.cpp.h"

#include <utility>

namespace GameCore::Message {

// Linux XP2 RVA 0x2d52050
Handle::Handle() : m_handle(0), m_event(nullptr) {}

// Linux XP2 RVA 0x2d52060
Handle::Handle(std::size_t handle, ISignal* sig) : m_handle(handle), m_event(sig) {}

// Linux XP2 RVA 0x2d52070
Handle::~Handle() { Unsubscribe(); }

// Linux XP2 RVA 0x2d52080
bool Handle::Unsubscribe() {
    if (m_event) return m_event->Unsubscribe(*this);
    return false;
}

// Linux XP2 RVA 0x2d520a0
Handle::Handle(Handle&& rhs) : m_handle(rhs.m_handle), m_event(rhs.m_event) {
    rhs.m_handle = 0;
    rhs.m_event = nullptr;
}

// Linux XP2 RVA 0x2d520c0
Handle& Handle::operator=(Handle&& rhs) {
    // XP2 overwrites the previous pair without unsubscribing it.
    m_handle = rhs.m_handle;
    m_event = rhs.m_event;
    rhs.m_handle = 0;
    rhs.m_event = nullptr;
    return *this;
}

// Linux XP2 RVA 0x2d520e0
std::size_t Handle::clear() {
    const std::size_t handle = m_handle;
    m_handle = 0;
    m_event = nullptr;
    return handle;
}



} // namespace GameCore::Message
