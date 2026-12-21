#pragma once

#include <cstddef>

struct lua_State;
namespace Data { class TypedVariantKeyedContainer; }

namespace GameCore::Interfaces {

class IScriptSystemArg1;

// Host ScriptSystemArgs vtable at 0x53a62f0, through the table overloads.
// XP2 0x2b560c0 pushes a player as int (+0x20) followed by the map (+0x40).
class IScriptSystemArgs1 {
public:
    virtual ~IScriptSystemArgs1() = default;
    virtual void Push(bool) = 0;
    virtual void Push(const char*, std::size_t) = 0;
    virtual void Push(int) = 0;
    virtual void Push(float) = 0;
    virtual void PushNULL() = 0;
    virtual void Push(IScriptSystemArg1*) = 0;
    virtual void Push(const Data::TypedVariantKeyedContainer&) = 0;
    virtual void Push(Data::TypedVariantKeyedContainer&&) = 0;
};

// Host ScriptSystem vtable at 0x53a6398, through CallTestAny. Type names
// and argument order come from exports. Return types are inferred from callers.
class IScriptSystem1 {
public:
    virtual lua_State* CreateLuaThread(const char*, bool) = 0;
    virtual void FreeLuaThread(lua_State*) = 0;
    virtual void ExposeStateToTuner(lua_State*) = 0;
    virtual bool LoadFile(lua_State*, const wchar_t*) = 0;
    virtual bool FileExists(const wchar_t*, bool) = 0;
    virtual unsigned int GetGameplayScriptCount() = 0;
    virtual const wchar_t* GetGameplayScript(unsigned int) = 0;
    virtual IScriptSystemArgs1* CreateArgs() = 0;
    virtual IScriptSystemArgs1* CreateArgs(unsigned int) = 0;
    virtual void DestroyArgs(IScriptSystemArgs1*) = 0;

    virtual bool CallCFunction(lua_State*, int (*)(lua_State*), void*) = 0;
    virtual bool CallFunction(lua_State*, unsigned int, unsigned int) = 0;
    virtual bool CallHook(const char*, IScriptSystemArgs1*, bool&) = 0;
    virtual bool CallProcessor(const char*, IScriptSystemArgs1*, Data::TypedVariantKeyedContainer&) = 0;
    virtual bool CallAccumulator(const char*, IScriptSystemArgs1*, int&) = 0;
    virtual bool CallAccumulator(const char*, IScriptSystemArgs1*, float&) = 0;
    virtual bool CallTestAll(const char*, IScriptSystemArgs1*, bool&) = 0;
    virtual bool CallTestAny(const char*, IScriptSystemArgs1*, bool&) = 0;
};

} // namespace GameCore::Interfaces
