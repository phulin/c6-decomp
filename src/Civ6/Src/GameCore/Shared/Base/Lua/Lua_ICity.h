#pragma once

#include "Reconstruction/inc/Libraries.hpp"

namespace GameCore::City { class Instance; }
struct lua_State;

#include "Civ6/Src/GameCore/Shared/Lua_ScopedVirtualInstance.h"
#include "CivTech/Libs/Platform/Windows/Platform_BaseTypes.parts/int32.hpp"

namespace GameCore::Lua {

class ICity : public GameCore::Lua::ScopedVirtualInstance<GameCore::Lua::ICity, GameCore::City::Instance> {
public:
    // XP2 declaration 0x2ca13f0
    static void Register(lua_State * L);
    // XP2 declaration 0x2ca1470
    virtual void PushMethods(lua_State * L, int t);
    // XP2 declaration 0x2ca1460
    static void HandleMissingInstance(lua_State * L);
    // XP2 declaration 0x2ca12e0
    static const char * GetTypeName();
protected:
    // XP2 declaration 0x2ca1970
    static int32 lGetX(lua_State * L);
    // XP2 declaration 0x2ca19b0
    static int32 lGetY(lua_State * L);
    // XP2 declaration 0x2ca19f0
    static int32 lGetLocation(lua_State * L);
    // XP2 declaration 0x2ca1a20
    static int32 lGetPlot(lua_State * L);
    // XP2 declaration 0x2ca1930
    static int32 lGetID(lua_State * L);
    // XP2 declaration 0x2ca1a60
    static int32 lGetOwner(lua_State * L);
    // XP2 declaration 0x2ca1aa0
    static int32 lGetOriginalOwner(lua_State * L);
    // XP2 declaration 0x2ca2150
    static int32 lGetPopulation(lua_State * L);
    // XP2 declaration 0x2ca2160
    static int32 lChangePopulation(lua_State * L);
    // XP2 declaration 0x2ca1ae0
    static int32 lGetName(lua_State * L);
    // XP2 declaration 0x2ca2170
    static int32 lSetName(lua_State * L);
    // XP2 declaration 0x2ca1b30
    static int32 lGetBuildings(lua_State * L);
    // XP2 declaration 0x2ca1b60
    static int32 lGetCitizens(lua_State * L);
    // XP2 declaration 0x2ca1b90
    static int32 lGetGrowth(lua_State * L);
    // XP2 declaration 0x2ca1bc0
    static int32 lGetBuildQueue(lua_State * L);
    // XP2 declaration 0x2ca1bf0
    static int32 lGetDistricts(lua_State * L);
    // XP2 declaration 0x2ca1c20
    static int32 lGetReligion(lua_State * L);
    // XP2 declaration 0x2ca1c50
    static int32 lGetOwnedPlots(lua_State * L);
    // XP2 declaration 0x2ca1d30
    static int32 lGetBuildingFaithPurchaseEnabled(lua_State * L);
    // XP2 declaration 0x2ca1d80
    static int32 lSetBuildingFaithPurchaseEnabled(lua_State * L);
    // XP2 declaration 0x2ca1de0
    static int32 lGetUnitFaithPurchaseEnabled(lua_State * L);
    // XP2 declaration 0x2ca1e30
    static int32 lSetUnitFaithPurchaseEnabled(lua_State * L);
    // XP2 declaration 0x2ca1e90
    static int32 lGetYield(lua_State * L);
    // XP2 declaration 0x2ca1ef0
    static int32 lGetProperty(lua_State * L);
    // XP2 declaration 0x2ca1f20
    static int32 lSetProperty(lua_State * L);
    // XP2 declaration 0x2ca1fa0
    static int32 lGetProperties(lua_State * L);
    // XP2 declaration 0x2ca1ff0
    static int32 lAttachModifierByID(lua_State * L);
};

inline const char * ICity::GetTypeName() { return "City"; }
}
#include "Civ6/Src/GameCore/XP2/Common/City_Instance.h"
#include "CivTech/SDKSources/HavokScript/source/virtualMachine/State.h"
#include "Civ6/Src/GameCore/Shared/Base/Game_Instance.h"
#include "Civ6/Src/GameCore/Core/Common/GameEffects/GameEffects_Instance.h"
namespace GameCore::Lua {
inline int32 ICity::lGetPopulation(lua_State* L) {
    return BasicLuaMethod(L, &City::Instance::GetPopulation);
}
}
namespace GameCore::Lua {
inline int32 ICity::lChangePopulation(lua_State* L) {
    return BasicLuaMethod(L, &City::Instance::ChangePopulation);
}
}
namespace GameCore::Lua {
inline int32 ICity::lSetName(lua_State * L) {
    return BasicLuaMethod(L, &GameCore::City::Instance::SetName);
}
}
