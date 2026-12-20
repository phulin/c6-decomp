#pragma once

#include "GameCore/Interfaces/Functions.hpp"
#include "GameCore/Player/Operations/Manager.hpp"
#include "Data/TypedVariant.hpp"
#include <algorithm>

struct lua_State;

namespace GameCore::Lua {

using Parameters = Data::TypedVariantMap;

std::string FunctionName(const Parameters&, std::uint32_t key);

inline std::string FunctionName(const auto& values, std::uint32_t key) {
    const auto it = values.find(key);
    if (it == values.end()) return {};
    if (auto* name = std::get_if<std::string>(&it->second)) return name->c_str();
    if (auto* bytes = std::get_if<std::vector<std::uint8_t>>(&it->second))
        return {bytes->begin(), std::find(bytes->begin(), bytes->end(), 0)};
    return {};
}

} // namespace GameCore::Lua

namespace GameCore::Interfaces {

// The script system owns each argument list between CreateArgs and DestroyArgs.
struct IScriptSystemArgs1 {
    // ScriptSystemArgs vtable at Civ6 VA 0x53a62f0, slots +0x10 and +0x20.
    virtual void Push(bool) = 0;
    virtual void Push(int) = 0;
    virtual void Push(const Simulation::PlayerOperations::Parameters&) = 0;
    virtual void Push(const Lua::Parameters&) = 0;
};

struct IScriptSystem1 {
    enum class EventTarget : int { GAMECORE = 0, UI = 1, ALL = 2 };

    // First seven host slots (+0x00 through +0x30) used by Scripting::Manager.
    virtual lua_State* CreateLuaThread(const char* title, bool) = 0;
    virtual void FreeLuaThread(lua_State*) = 0;
    virtual void ExposeStateToTuner(lua_State*) = 0;
    virtual bool LoadFile(lua_State*, const wchar_t* path) = 0;
    virtual bool FileExists(const wchar_t* path, bool allowRedirection) = 0;
    virtual unsigned int GetGameplayScriptCount() = 0;
    virtual const wchar_t* GetGameplayScript(unsigned int index) = 0;

    virtual IScriptSystemArgs1* CreateArgs() = 0;
    virtual IScriptSystemArgs1* CreateArgs(unsigned int reserve) = 0;
    virtual void DestroyArgs(IScriptSystemArgs1*) = 0;
    virtual bool CallHook(const char*, IScriptSystemArgs1*, bool&) = 0;
    virtual bool CallProcessor(const char*, IScriptSystemArgs1*, ::Data::TypedVariantMap&) = 0;
    virtual bool CallTestAll(const char*, IScriptSystemArgs1*, bool&) = 0;
    virtual bool CallTestAny(const char*, IScriptSystemArgs1*, bool&) = 0;
    virtual bool SendLuaEvent(EventTarget, const char*, IScriptSystemArgs1*) = 0;
};

} // namespace GameCore::Interfaces

namespace GameCore::Lua {

// Non-owning view of the two global services.
struct Host {
    virtual Interfaces::IScriptSystem1& GetScriptSystem() = 0;
    virtual Interfaces::IEngineUtility1& GetEngineUtility() = 0;
};

} // namespace GameCore::Lua
