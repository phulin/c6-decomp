#pragma once

#if 0 // XP2 scaffold
// GameCore::Interfaces::IScriptSystemUtility1
namespace GameCore::Interfaces {
class IScriptSystemUtility1 : public GameCore::Interfaces::ICvUnknown {
public:
    // XP2 declaration 0x2c92e10
    IScriptSystemUtility1();
    // XP2 declaration 0x2c92e30
    static Types::GUID GetInterfaceId();
    // No separate body
    virtual void RegisterScriptLibraries(lua_State *) = 0;  // virtual slot 2
    // No separate body
    virtual void RegisterScriptLibrariesForUI(lua_State *, lua_State *) = 0;  // virtual slot 3
    // No separate body
    virtual const GameCore::Interfaces::IPlayer1 * GetPlayer(lua_State *, int) = 0;  // virtual slot 4
    // No separate body
    virtual const GameCore::Interfaces::IPlot1 * GetPlot(lua_State *, int) = 0;  // virtual slot 5
    // No separate body
    virtual const GameCore::Interfaces::IUnit1 * GetUnit(lua_State *, int) = 0;  // virtual slot 6
    // No separate body
    virtual const GameCore::Interfaces::ICity1 * GetCity(lua_State *, int) = 0;  // virtual slot 7
    // No separate body
    virtual const GameCore::Interfaces::IDistrict1 * GetDistrict(lua_State *, int) = 0;  // virtual slot 8
};
}
#endif // XP2 scaffold
