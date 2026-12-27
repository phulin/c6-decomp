#pragma once

namespace Database {

struct GUID;

// XP2 has only an incomplete DIE. Both host vtables start with these slots.
class IDatabaseUnknown {
public:
    virtual void* QueryInterface(GUID id) = 0;
    virtual void Destroy() = 0;

    static void operator delete(void* p) noexcept {
        if (p) static_cast<IDatabaseUnknown*>(p)->Destroy();
    }
};

} // namespace Database
