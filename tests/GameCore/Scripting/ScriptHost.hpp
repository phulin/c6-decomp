#pragma once

#include "GameCore/Context/Globals.hpp"
#include "GameCore/Interfaces/ScriptSystem.hpp"

#include <stdexcept>

namespace Simulation::Test {

// Default to a missing file to check that callers continue after a failed load.
struct ScriptHost : GameCore::Interfaces::IScriptSystem1, private GameCore::Context::Globals {
    GameCore::Interfaces::IScriptSystem1* previous = ms_pkScriptSystem;
    ScriptHost() { ms_pkScriptSystem = this; }
    ~ScriptHost() { ms_pkScriptSystem = previous; }

    unsigned int queries = 0;
    unsigned int GetGameplayScriptCount() override { ++queries; return 1; }
    const wchar_t* GetGameplayScript(unsigned int) override { return L"Scripts/Missing.lua"; }
    bool FileExists(const wchar_t*, bool) override { return false; }

    lua_State* CreateLuaThread(const char*, bool) override { throw std::logic_error("unexpected create"); }
    void FreeLuaThread(lua_State*) override { throw std::logic_error("unexpected free"); }
    void ExposeStateToTuner(lua_State*) override { throw std::logic_error("unexpected expose"); }
    bool LoadFile(lua_State*, const wchar_t*) override { throw std::logic_error("unexpected load"); }
    GameCore::Interfaces::IScriptSystemArgs1* CreateArgs() override { throw std::logic_error("unexpected args"); }
    GameCore::Interfaces::IScriptSystemArgs1* CreateArgs(unsigned int) override { throw std::logic_error("unexpected reserve"); }
    bool CallProcessor(const char*, GameCore::Interfaces::IScriptSystemArgs1*, Data::TypedVariantMap&) override {
        throw std::logic_error("unexpected processor");
    }
    bool CallTestAll(const char*, GameCore::Interfaces::IScriptSystemArgs1*, bool&) override {
        throw std::logic_error("unexpected test all");
    }
    bool CallTestAny(const char*, GameCore::Interfaces::IScriptSystemArgs1*, bool&) override {
        throw std::logic_error("unexpected test any");
    }
    bool SendLuaEvent(EventTarget, const char*, GameCore::Interfaces::IScriptSystemArgs1*) override {
        throw std::logic_error("unexpected event");
    }
    void DestroyArgs(GameCore::Interfaces::IScriptSystemArgs1*) override { throw std::logic_error("unexpected destroy"); }
    bool CallHook(const char*, GameCore::Interfaces::IScriptSystemArgs1*, bool&) override {
        throw std::logic_error("unexpected hook");
    }
};

} // namespace Simulation::Test
