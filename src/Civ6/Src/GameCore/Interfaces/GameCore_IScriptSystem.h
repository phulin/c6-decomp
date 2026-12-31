#pragma once

namespace GameCore::Interfaces { class ICity1; }
namespace GameCore::Interfaces { class IDistrict1; }
namespace GameCore::Interfaces { class IPlayer1; }
namespace GameCore::Interfaces { class IPlot1; }
namespace GameCore::Interfaces { class IUnit1; }
struct lua_State;

#include "Civ6/Src/GameCore/Interfaces/GameCore_Interfaces.h"
#include "CivTech/Libs/Types/Types_IOPath.h"
#include "CivTech/Libs/Types/Types_GUID.h"

namespace GameCore::Interfaces {

class IScriptSystemUtility1 : public GameCore::Interfaces::ICvUnknown {
public:
    // XP2 declaration 0x2c92e30
    static ::Types::GUID GetInterfaceId();
    virtual void RegisterScriptLibraries(lua_State *) = 0;
    virtual void RegisterScriptLibrariesForUI(lua_State *, lua_State *) = 0;
    virtual const GameCore::Interfaces::IPlayer1 * GetPlayer(lua_State *, int) = 0;
    virtual const GameCore::Interfaces::IPlot1 * GetPlot(lua_State *, int) = 0;
    virtual const GameCore::Interfaces::IUnit1 * GetUnit(lua_State *, int) = 0;
    virtual const GameCore::Interfaces::ICity1 * GetCity(lua_State *, int) = 0;
    virtual const GameCore::Interfaces::IDistrict1 * GetDistrict(lua_State *, int) = 0;
};

inline ::Types::GUID IScriptSystemUtility1::GetInterfaceId() {
    static const ::Types::GUID id = {0xc6d97ecb, 0x78f6, 0x4fff,
            {0x87, 0x77, 0x26, 0x75, 0x49, 0xdd, 0x73, 0xbb}};
    return id;
}
}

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
    virtual bool LoadFile(lua_State*, const ::Types::IOPath*) = 0;
    virtual bool FileExists(const ::Types::IOPath*, bool) = 0;
    virtual unsigned int GetGameplayScriptCount() = 0;
    virtual const ::Types::IOPath* GetGameplayScript(unsigned int) = 0;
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
