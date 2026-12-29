#pragma once

#include "Reconstruction/inc/Libraries.hpp"

namespace GameCore::Cache::Map { class CityPlots; }
struct lua_State;

#include "Civ6/Src/GameCore/Shared/Lua_ScopedVirtualInstance.h"
#include "CivTech/Libs/Platform/Windows/Platform_BaseTypes.parts/int32.hpp"

namespace GameCore::Cache::Lua {

class IMapCityPlots : public GameCore::Lua::ScopedVirtualInstance<GameCore::Cache::Lua::IMapCityPlots, GameCore::Cache::Map::CityPlots> {
public:
    // XP2 declaration 0x27997d0
    static void Register(lua_State * L);
    // XP2 declaration 0x2799850
    virtual void PushMethods(lua_State * L, int t);
    // XP2 declaration 0x2799840
    static void HandleMissingInstance(lua_State * L);
    // XP2 declaration 0x27997b0
    static const char * GetTypeName();
protected:
    // XP2 declaration 0x2799970
    static int32 lGetWorkingCity(lua_State * L);
    // XP2 declaration 0x27999f0
    static int32 lGetWorkingCityID(lua_State * L);
    // XP2 declaration 0x2799a80
    static int32 lGetPurchasedByCity(lua_State * L);
    // XP2 declaration 0x2799b00
    static int32 lGetPurchasedByCityID(lua_State * L);
    // XP2 declaration 0x2799b90
    static int32 lGetPurchasedPlots(lua_State * L);
    // XP2 declaration 0x2799ca0
    static int32 lGetVisiblePurchasedPlots(lua_State * L);
};

} // namespace GameCore::Cache::Lua

#include "CivTech/SDKSources/HavokScript/source/virtualMachine/State.h"
namespace GameCore::Cache::Lua {
inline const char * IMapCityPlots::GetTypeName() { return "CityPlots"; }
}
