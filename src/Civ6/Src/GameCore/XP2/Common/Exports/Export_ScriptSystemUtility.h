#pragma once

#include "Reconstruction/inc/Libraries.hpp"

namespace GameCore::Interfaces { class ICity1; }
namespace GameCore::Interfaces { class IDistrict1; }
namespace GameCore::Interfaces { class IPlayer1; }
namespace GameCore::Interfaces { class IPlot1; }
namespace GameCore::Interfaces { class IUnit1; }
struct lua_State;

#include "Civ6/Src/GameCore/Interfaces/GameCore_IScriptSystem.h"
#include "CivTech/Libs/Types/Types_GUID.h"

namespace GameCore::Exports {

class ScriptSystemUtility : public GameCore::Interfaces::IScriptSystemUtility1 {
public:
    // XP2 declaration 0x2c92b80
    ScriptSystemUtility();
    // XP2 declaration 0x2c92ba0
    ~ScriptSystemUtility();
    // XP2 declaration 0x2c92bb0
    virtual void * QueryInterface(::Types::GUID guidInterface);
    // XP2 declaration 0x2c92c10
    virtual void RegisterScriptLibraries(lua_State * L);
    // XP2 declaration 0x2c92c20
    virtual void RegisterScriptLibrariesForUI(lua_State * pkMainState, lua_State * pkThreadState);
    // XP2 declaration 0x2c92c30
    virtual const GameCore::Interfaces::IPlayer1 * GetPlayer(lua_State * L, int idx);
    // XP2 declaration 0x2c92c90
    virtual const GameCore::Interfaces::IPlot1 * GetPlot(lua_State * L, int idx);
    // XP2 declaration 0x2c92cf0
    virtual const GameCore::Interfaces::IUnit1 * GetUnit(lua_State * L, int idx);
    // XP2 declaration 0x2c92d50
    virtual const GameCore::Interfaces::ICity1 * GetCity(lua_State * L, int idx);
    // XP2 declaration 0x2c92db0
    virtual const GameCore::Interfaces::IDistrict1 * GetDistrict(lua_State * L, int idx);
private:
    // XP2 declaration 0x2c92c00
    virtual void Destroy();
public:
    // XP2 declaration 0x2c92b60
    static void operator delete(void * p);
    // XP2 declaration 0x2c92b70
    static void * operator new(size_t bytes);
};

} // namespace GameCore::Exports
