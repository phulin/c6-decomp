#pragma once

#include "XP2/Types.hpp"
#include "GameCore/Lua/API.hpp"
#include "GameCore/Interfaces/IScriptSystemUtility1.hpp"

namespace GameCore::Exports {

class ScriptSystemUtility : public GameCore::Interfaces::IScriptSystemUtility1 {
public:
    static void operator delete(void * p);
    static void* operator new(size_t bytes);
    ScriptSystemUtility();
    ~ScriptSystemUtility();
    void* QueryInterface(::Types::GUID guidInterface) override;
private:
    void Destroy() override;
public:
    void RegisterScriptLibraries(lua_State* L) override;
    // XP2 declaration 0x2c92c20
    // DWARF: virtual void RegisterScriptLibrariesForUI(lua_State * pkMainState, lua_State * pkThreadState);
    virtual void RegisterScriptLibrariesForUI(lua_State * pkMainState, lua_State * pkThreadState);
    // XP2 declaration 0x2c92c30
    // DWARF: virtual const GameCore::Interfaces::IPlayer1 * GetPlayer(lua_State * L, int idx);
    virtual const GameCore::Interfaces::IPlayer1 * GetPlayer(lua_State * L, int idx);
    // XP2 declaration 0x2c92c90
    // DWARF: virtual const GameCore::Interfaces::IPlot1 * GetPlot(lua_State * L, int idx);
    virtual const GameCore::Interfaces::IPlot1 * GetPlot(lua_State * L, int idx);
    // XP2 declaration 0x2c92cf0
    // DWARF: virtual const GameCore::Interfaces::IUnit1 * GetUnit(lua_State * L, int idx);
    virtual const GameCore::Interfaces::IUnit1 * GetUnit(lua_State * L, int idx);
    // XP2 declaration 0x2c92d50
    // DWARF: virtual const GameCore::Interfaces::ICity1 * GetCity(lua_State * L, int idx);
    virtual const GameCore::Interfaces::ICity1 * GetCity(lua_State * L, int idx);
    // XP2 declaration 0x2c92db0
    // DWARF: virtual const GameCore::Interfaces::IDistrict1 * GetDistrict(lua_State * L, int idx);
    virtual const GameCore::Interfaces::IDistrict1 * GetDistrict(lua_State * L, int idx);
};

} // namespace GameCore::Exports
