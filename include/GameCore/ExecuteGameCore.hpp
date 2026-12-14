#pragma once

#include "GameCore/Context/Globals.hpp"
#include "GameCore/Interfaces/Functions.hpp"

#include <mutex>

namespace GameCore {

namespace detail {
// A standalone simulation has no engine utility. All closure types and
// callers must still serialize against the same recursive lock.
class GameCoreLock {
    inline static std::recursive_mutex standalone;
public:
    void lock() {
        if (auto* engine = Context::Globals::GetEngineUtility()) engine->GetGameCoreLock();
        else standalone.lock();
    }

    void unlock() {
        if (auto* engine = Context::Globals::GetEngineUtility()) engine->ReleaseGameCoreLock();
        else standalone.unlock();
    }
};
} // namespace detail

// Linux XP2 template GameCore.ExecuteGameCore
template<class T>
void ExecuteGameCore(T func) {
    detail::GameCoreLock lock;
    const std::lock_guard guard(lock);
    func();
}

} // namespace GameCore
