#pragma once

#include <functional>

namespace GameCore::Message {

// The owner must outlive calls through every copy of the slot.
template<class Owner, class R, class... Args>
// Linux XP2 template Message.SlotPointer
std::function<R(Args...)> Slot(Owner* object, R (Owner::*method)(Args...)) {
    // Linux XP2 template Message.SlotPointerCallback
    return [object, method](Args... args) -> R {
        return (object->*method)(args...);
    };
}

template<class Object, class Owner, class R, class... Args>
// Linux XP2 template Message.SlotReference
std::function<R(Args...)> Slot(Object& object, R (Owner::*method)(Args...)) {
    // Linux XP2 template Message.SlotReferenceCallback
    return [&object, method](Args... args) -> R {
        return (object.*method)(args...);
    };
}

} // namespace GameCore::Message
