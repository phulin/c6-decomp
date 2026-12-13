#pragma once

#if 0 // XP2 scaffold
// GameCore::Exports::ScriptSystemUtility
namespace GameCore::Exports {
class ScriptSystemUtility : public GameCore::Interfaces::IScriptSystemUtility1 {
public:
    // XP2 declaration 0x2c92b80
    ScriptSystemUtility();
    // XP2 declaration 0x2c92ba0
    ~ScriptSystemUtility();
    // XP2 declaration 0x2c92bb0
    virtual void * QueryInterface(Types::GUID guidInterface);  // virtual slot 0
    // XP2 declaration 0x2c92c10
    virtual void RegisterScriptLibraries(lua_State * L);  // virtual slot 2
    // XP2 declaration 0x2c92c20
    virtual void RegisterScriptLibrariesForUI(lua_State * pkMainState, lua_State * pkThreadState);  // virtual slot 3
    // XP2 declaration 0x2c92c30
    virtual const GameCore::Interfaces::IPlayer1 * GetPlayer(lua_State * L, int idx);  // virtual slot 4
    // XP2 declaration 0x2c92c90
    virtual const GameCore::Interfaces::IPlot1 * GetPlot(lua_State * L, int idx);  // virtual slot 5
    // XP2 declaration 0x2c92cf0
    virtual const GameCore::Interfaces::IUnit1 * GetUnit(lua_State * L, int idx);  // virtual slot 6
    // XP2 declaration 0x2c92d50
    virtual const GameCore::Interfaces::ICity1 * GetCity(lua_State * L, int idx);  // virtual slot 7
    // XP2 declaration 0x2c92db0
    virtual const GameCore::Interfaces::IDistrict1 * GetDistrict(lua_State * L, int idx);  // virtual slot 8
private:
    // XP2 declaration 0x2c92c00
    virtual void Destroy();  // virtual slot 1
public:
    // XP2 declaration 0x2c92b60
    static void operator delete(void * p);
    // XP2 declaration 0x2c92b70
    static void * operator new(size_t bytes);
};
}
#endif // XP2 scaffold
