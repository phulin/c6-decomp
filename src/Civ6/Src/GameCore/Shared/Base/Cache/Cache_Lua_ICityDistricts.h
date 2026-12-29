#pragma once

#include "Reconstruction/inc/Libraries.hpp"

namespace GameCore::Cache::City { class Districts; }
struct lua_State;

#include "Civ6/Src/GameCore/Shared/Lua_ScopedVirtualInstance.h"
#include "CivTech/Libs/Platform/Windows/Platform_BaseTypes.parts/int32.hpp"

namespace GameCore::Cache::Lua {

class ICityDistricts : public GameCore::Lua::ScopedVirtualInstance<GameCore::Cache::Lua::ICityDistricts, GameCore::Cache::City::Districts> {
public:
    // XP2 declaration 0x277a070
    static void Register(lua_State * L);
    // XP2 declaration 0x277a0f0
    virtual void PushMethods(lua_State * L, int t);
    // XP2 declaration 0x277a0e0
    static void HandleMissingInstance(lua_State * L);
    // XP2 declaration 0x2773e50
    static const char * GetTypeName();
protected:
    // XP2 declaration 0x277a3a0
    static int32 lMembers(lua_State * L);
    // XP2 declaration 0x277a300
    static int32 lMembersAux(lua_State * L);
    // XP2 declaration 0x277a3d0
    static int32 lGetCount(lua_State * L);
    // XP2 declaration 0x277a410
    static int32 lFindID(lua_State * L);
    // XP2 declaration 0x277a460
    static int32 lGetDistrict(lua_State * L);
    // XP2 declaration 0x277a4d0
    static int32 lIsComplete(lua_State * L);
    // XP2 declaration 0x277a540
    static int32 lIsPillaged(lua_State * L);
    // XP2 declaration 0x277a5d0
    static int32 lHasDistrict(lua_State * L);
    // XP2 declaration 0x277a5e0
    static int32 lGetNumZonedDistrictsRequiringPopulation(lua_State * L);
    // XP2 declaration 0x277a5f0
    static int32 lGetNumAllowedDistrictsRequiringPopulation(lua_State * L);
    // XP2 declaration 0x277a600
    static int32 lIsContaminated(lua_State * L);
    // XP2 declaration 0x277a610
    static int32 lGetNumDistricts(lua_State * L);
};

} // namespace GameCore::Cache::Lua

namespace GameCore::Cache::Lua {
inline const char * ICityDistricts::GetTypeName() { return "CacheCityDistricts"; }
}
#include "CivTech/SDKSources/HavokScript/source/virtualMachine/State.h"
#include "Civ6/Src/GameCore/XP2/Cache/Cache_City_Districts.h"
namespace GameCore::Cache::Lua {
inline void ICityDistricts::HandleMissingInstance(lua_State * L) { DefaultHandleMissingInstance(L); }
}
namespace GameCore::Cache::Lua {
inline int32 ICityDistricts::lHasDistrict(lua_State* L) {
    return BasicLuaMethod(L, &City::Districts::HasDistrict);
}
}
namespace GameCore::Cache::Lua {
inline int32 ICityDistricts::lGetNumZonedDistrictsRequiringPopulation(lua_State* L) {
    return BasicLuaMethod(L, &City::Districts::GetNumZonedDistrictsRequiringPopulation);
}
}
namespace GameCore::Cache::Lua {
inline int32 ICityDistricts::lGetNumAllowedDistrictsRequiringPopulation(lua_State* L) {
    return BasicLuaMethod(L, &City::Districts::GetNumAllowedDistrictsRequiringPopulation);
}
}
namespace GameCore::Cache::Lua {
inline int32 ICityDistricts::lIsContaminated(lua_State* L) {
    return BasicLuaMethod(L, &City::Districts::IsContaminated);
}
}
namespace GameCore::Cache::Lua {
inline int32 ICityDistricts::lGetNumDistricts(lua_State* L) {
    return BasicLuaMethod(L, &City::Districts::GetNumDistricts);
}
}
