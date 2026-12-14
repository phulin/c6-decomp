#pragma once

#include <cstddef>

namespace GameCore::Message {

class ISignal;

// Signals_Interface.h:28. The signal must outlive its outstanding handles.
class Handle {
public:
    Handle();
    Handle(std::size_t handle, ISignal* sig);
    ~Handle();
    Handle(Handle&&) noexcept;
    Handle& operator=(Handle&&) noexcept;

    std::size_t clear();
    std::size_t get() const;
    bool Unsubscribe();

private:
    std::size_t m_handle;
    ISignal* m_event;
};

} // namespace GameCore::Message
