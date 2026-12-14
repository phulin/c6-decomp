#pragma once

#include "xp2/types.hpp"
#include "xp2/GameCore/Interfaces/IScriptSystemUtility1.hpp"

namespace xp2::GameCore::Exports {

class ScriptSystemUtility : public GameCore::Interfaces::IScriptSystemUtility1 {
public:
    // XP2 declaration 0x2c92b60
    static void operator delete(void * p);
    // XP2 declaration 0x2c92b70
    static void* operator new(size_t bytes);
    // XP2 declaration 0x2c92b80
    ScriptSystemUtility();
    // XP2 declaration 0x2c92ba0
    ~ScriptSystemUtility();
    // XP2 declaration 0x2c92bb0
    virtual void * QueryInterface(Types::GUID guidInterface);
private:
    // XP2 declaration 0x2c92c00
    virtual void Destroy();
public:
    // XP2 declaration 0x2c92c10
    // DWARF: virtual void RegisterScriptLibraries(lua_State * L);
    virtual void RegisterScriptLibraries(xp2::Type<"lua_State"> * L);
    // XP2 declaration 0x2c92c20
    // DWARF: virtual void RegisterScriptLibrariesForUI(lua_State * pkMainState, lua_State * pkThreadState);
    virtual void RegisterScriptLibrariesForUI(xp2::Type<"lua_State"> * pkMainState, xp2::Type<"lua_State"> * pkThreadState);
    // XP2 declaration 0x2c92c30
    // DWARF: virtual const GameCore::Interfaces::IPlayer1 * GetPlayer(lua_State * L, int idx);
    virtual const GameCore::Interfaces::IPlayer1 * GetPlayer(xp2::Type<"lua_State"> * L, int idx);
    // XP2 declaration 0x2c92c90
    // DWARF: virtual const GameCore::Interfaces::IPlot1 * GetPlot(lua_State * L, int idx);
    virtual const GameCore::Interfaces::IPlot1 * GetPlot(xp2::Type<"lua_State"> * L, int idx);
    // XP2 declaration 0x2c92cf0
    // DWARF: virtual const GameCore::Interfaces::IUnit1 * GetUnit(lua_State * L, int idx);
    virtual const GameCore::Interfaces::IUnit1 * GetUnit(xp2::Type<"lua_State"> * L, int idx);
    // XP2 declaration 0x2c92d50
    // DWARF: virtual const GameCore::Interfaces::ICity1 * GetCity(lua_State * L, int idx);
    virtual const GameCore::Interfaces::ICity1 * GetCity(xp2::Type<"lua_State"> * L, int idx);
    // XP2 declaration 0x2c92db0
    // DWARF: virtual const GameCore::Interfaces::IDistrict1 * GetDistrict(lua_State * L, int idx);
    virtual const GameCore::Interfaces::IDistrict1 * GetDistrict(xp2::Type<"lua_State"> * L, int idx);
};

} // namespace xp2::GameCore::Exports
