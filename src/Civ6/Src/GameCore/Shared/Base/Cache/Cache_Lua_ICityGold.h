#pragma once

#include "Reconstruction/inc/Libraries.hpp"

namespace GameCore::Cache::City { class Gold; }
struct lua_State;

#include "Civ6/Src/GameCore/Shared/Lua_ScopedVirtualInstance.h"
#include "CivTech/Libs/Platform/Windows/Platform_BaseTypes.parts/int32.hpp"

namespace GameCore::Cache::Lua {

class ICityGold : public GameCore::Lua::ScopedVirtualInstance<GameCore::Cache::Lua::ICityGold, GameCore::Cache::City::Gold> {
public:
    // XP2 declaration 0x277abe0
    static void Register(lua_State * L);
    // XP2 declaration 0x277ac60
    virtual void PushMethods(lua_State * L, int t);
    // XP2 declaration 0x277ac50
    static void HandleMissingInstance(lua_State * L);
    // XP2 declaration 0x2773e60
    static const char * GetTypeName();
protected:
    // XP2 declaration 0x277ad50
    static int32 lGetPurchaseCost(lua_State * L);
    // XP2 declaration 0x277ade0
    static int32 lGetPlotPurchaseCost(lua_State * L);
    // XP2 declaration 0x277ae70
    static int32 lCanPlaceUnit(lua_State * L);
    // XP2 declaration 0x277aec0
    static int32 lIsBuildingFaithPurchaseEnabled(lua_State * L);
    // XP2 declaration 0x277af10
    static int32 lIsUnitFaithPurchaseEnabled(lua_State * L);
};

} // namespace GameCore::Cache::Lua

namespace GameCore::Cache::Lua {
inline const char * ICityGold::GetTypeName() { return "CacheCityGold"; }
}
#include "CivTech/SDKSources/HavokScript/source/virtualMachine/State.h"
namespace GameCore::Cache::Lua {
inline void ICityGold::HandleMissingInstance(lua_State * L) { DefaultHandleMissingInstance(L); }
}
