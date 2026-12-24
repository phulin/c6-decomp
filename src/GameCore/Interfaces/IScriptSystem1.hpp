#pragma once

#include <cstddef>

struct lua_State;
namespace Data {
class TypedVariant;
class TypedVariantKeyedContainer;
class TypedVariantManager;
class TypedVariantMap;
class TypedVariantVectorMap;
}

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

// Host ScriptSystem vtable at 0x53a6398, through Log. Type names
// and argument order come from exports. Return types are inferred from callers.
class IScriptSystem1 {
public:
    enum class EventTarget : int { GAMECORE = 0, UI = 1, ALL = 2 };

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
    virtual bool SendLuaEvent(EventTarget, const char*, IScriptSystemArgs1*) = 0;
    virtual void LuaStackToString(lua_State*, char*, std::size_t) = 0;
    virtual void PushDataVariantValue(lua_State*, const Data::TypedVariant&) = 0;
    virtual void PushDataVariantMap(lua_State*, const Data::TypedVariantKeyedContainer&, bool) = 0;
    virtual void PushDataVariantMapOrNil(lua_State*, const Data::TypedVariantKeyedContainer&, bool) = 0;
    virtual void ToVariantValue(lua_State*, Data::TypedVariant*, Data::TypedVariantManager*, int) = 0;
    virtual void TableToTypedVariantMap(lua_State*, int, Data::TypedVariantMap*) = 0;
    virtual void TableToTypedVariantMap(lua_State*, int, Data::TypedVariantVectorMap*) = 0;

    // XP2 map generation logs the seed and locks around lua_gc (0x2d01c30).
    virtual void LockAccess() = 0;
    virtual void UnlockAccess() = 0;
    virtual void PumpGarbage(lua_State*) = 0;
    virtual void Log(const char*) = 0;
};

} // namespace GameCore::Interfaces
