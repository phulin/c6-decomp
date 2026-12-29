#pragma once

#include "Reconstruction/inc/Libraries.hpp"

namespace GameCore::City { class Districts; }
struct lua_State;

#include "Civ6/Src/GameCore/Shared/Lua_ScopedInstance.h"
#include "CivTech/Libs/Platform/Windows/Platform_BaseTypes.parts/int32.hpp"

namespace GameCore::Lua {

class ICityDistricts : public GameCore::Lua::ScopedInstance<GameCore::Lua::ICityDistricts, GameCore::City::Districts> {
public:
    // XP2 declaration 0x2ca4720
    static void PushMethods(lua_State * L, int t);
    // XP2 declaration 0x2ca4c90
    static void HandleMissingInstance(lua_State * L);
    // XP2 declaration 0x2ca30b0
    static const char * GetTypeName();
protected:
    // XP2 declaration 0x2ca4ca0
    static int32 lGetPrereqDistrictPlotID(lua_State * L);
    // XP2 declaration 0x2ca4940
    static int32 lGetDistrictLocation(lua_State * L);
    // XP2 declaration 0x2ca4cb0
    static int32 lGetNumDistricts(lua_State * L);
    // XP2 declaration 0x2ca4cc0
    static int32 lGetNumDistrictsOfType(lua_State * L);
    // XP2 declaration 0x2ca4cd0
    static int32 lHasDistrict(lua_State * L);
    // XP2 declaration 0x2ca4c10
    static int32 lSetDistrictPillaged(lua_State * L);
    // XP2 declaration 0x2ca49e0
    static int32 lGetDistrict(lua_State * L);
    // XP2 declaration 0x2ca49f0
    static int32 lGetDistrictByType(lua_State * L);
    // XP2 declaration 0x2ca4a80
    static int32 lGetDistrictByIndex(lua_State * L);
    // XP2 declaration 0x2ca4ad0
    static int32 lGetDistrictByID(lua_State * L);
    // XP2 declaration 0x2ca4b20
    static int32 lGetDistrictAtLocation(lua_State * L);
    // XP2 declaration 0x2ca4b90
    static int32 lRemoveDistrict(lua_State * L);
};

} // namespace GameCore::Lua

#include "CivTech/SDKSources/HavokScript/source/virtualMachine/State.h"
#include "Civ6/Src/GameCore/XP2/Common/City_Districts.h"
namespace GameCore::Lua {
inline const char * ICityDistricts::GetTypeName() { return "CityDistricts"; }
}
namespace GameCore::Lua {
inline void ICityDistricts::HandleMissingInstance(lua_State * L) { DefaultHandleMissingInstance(L); }
}
namespace GameCore::Lua {
inline int32 ICityDistricts::lGetNumDistricts(lua_State * L) {
    return BasicLuaMethod(L, &GameCore::City::Districts::GetNumDistricts);
}
}
namespace GameCore::Lua {
inline int32 ICityDistricts::lGetNumDistrictsOfType(lua_State * L) {
    return BasicLuaMethod(L, &GameCore::City::Districts::GetNumDistrictsOfType);
}
}
namespace GameCore::Lua {
inline int32 ICityDistricts::lGetPrereqDistrictPlotID(lua_State * L) {
    return BasicLuaMethod(L, &GameCore::City::Districts::GetPrereqDistrictPlotID);
}
}
namespace GameCore::Lua {
inline int32 ICityDistricts::lHasDistrict(lua_State * L) {
    return BasicLuaMethod(L, &GameCore::City::Districts::HasDistrict);
}
}
