#pragma once

#include "GameCore/ExecuteGameCore.hpp"

#include <stdexcept>

namespace Simulation::Test {

class LockedEngine final : public GameCore::Interfaces::IEngineUtility1, private GameCore::Context::Globals {
    IEngineUtility1* previous = ms_pkEngineUtility;
    std::recursive_mutex mutex;

public:
    int depth = 0;
    int acquisitions = 0;

    LockedEngine() { ms_pkEngineUtility = this; }
    ~LockedEngine() { ms_pkEngineUtility = previous; }

    void GetGameCoreLock() override {
        mutex.lock();
        ++depth;
        ++acquisitions;
    }
    void ReleaseGameCoreLock() override {
        if (!depth) throw std::logic_error("unbalanced game core release");
        --depth;
        mutex.unlock();
    }
    bool HasGameCoreLock() override { throw std::logic_error("unexpected lock query"); }
    void SendCacheEvent(unsigned, GameCore::Events::CacheEventStreamID) override {
        throw std::logic_error("unexpected cache event");
    }
    void BeginEventBlock(unsigned) override { throw std::logic_error("unexpected event block"); }
    void EndEventBlock(unsigned) override { throw std::logic_error("unexpected event block"); }
};

} // namespace Simulation::Test
