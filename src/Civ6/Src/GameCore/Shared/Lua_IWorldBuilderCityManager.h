#pragma once

#include "Reconstruction/inc/Libraries.hpp"

namespace GameCore::Requirements { struct Results; }
namespace GameCore::WorldBuilder::City { class Manager; }
struct lua_State;

#include "Civ6/Src/GameCore/Shared/Lua_ScopedInstance.h"
#include "CivTech/Libs/Platform/Windows/Platform_BaseTypes.parts/int32.hpp"

namespace GameCore::Lua {

class IWorldBuilderCityManager : public GameCore::Lua::ScopedInstance<GameCore::Lua::IWorldBuilderCityManager, GameCore::WorldBuilder::City::Manager> {
public:
    // XP2 declaration 0x2d3ecd0
    static void PushMethods(lua_State * L, int t);
    // XP2 declaration 0x2d3fb70
    static void HandleMissingInstance(lua_State * L);
    // XP2 declaration 0x2d40390
    static const char * GetTypeName();
protected:
    // XP2 declaration 0x2d3ef70
    static int32 lGetCity(lua_State * L);
    // XP2 declaration 0x2d3f000
    static int32 lCreate(lua_State * L);
    // XP2 declaration 0x2d3f0d0
    static int32 lRemove(lua_State * L);
    // XP2 declaration 0x2d3f140
    static int32 lRemoveAt(lua_State * L);
    // XP2 declaration 0x2d3f1c0
    static int32 lRemoveAll(lua_State * L);
    // XP2 declaration 0x2d3f210
    static int32 lSetPlotOwner(lua_State * L);
    // XP2 declaration 0x2d3f2d0
    static int32 lGetPlotOwner(lua_State * L);
    // XP2 declaration 0x2d3f3f0
    static int32 lCreateBuilding(lua_State * L);
    // XP2 declaration 0x2d3f4e0
    static int32 lRemoveBuilding(lua_State * L);
    // XP2 declaration 0x2d3f570
    static int32 lCreateDistrict(lua_State * L);
    // XP2 declaration 0x2d3f660
    static int32 lRemoveDistrict(lua_State * L);
    // XP2 declaration 0x2d3f720
    static int32 lGetCityValue(lua_State * L);
    // XP2 declaration 0x2d3f820
    static int32 lSetCityValue(lua_State * L);
    // XP2 declaration 0x2d3f930
    static int32 lGetDistrictValue(lua_State * L);
    // XP2 declaration 0x2d3fa20
    static int32 lSetDistrictValue(lua_State * L);
private:
    // XP2 declaration 0x2d3fb80
    static void PushRequirementsResults(lua_State * L, GameCore::Requirements::Results * pResults);
};

} // namespace GameCore::Lua

#include "CivTech/SDKSources/HavokScript/source/virtualMachine/State.h"

namespace GameCore::Lua {
inline const char * IWorldBuilderCityManager::GetTypeName() { return "WorldBuilderCityManager"; }
}
