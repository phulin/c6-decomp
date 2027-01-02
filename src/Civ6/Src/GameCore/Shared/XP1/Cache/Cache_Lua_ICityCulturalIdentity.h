#pragma once

namespace GameCore::Cache::City { class CulturalIdentity; }
struct lua_State;

#include "Civ6/Src/GameCore/Shared/Lua_ScopedVirtualInstance.h"
#include "CivTech/Libs/Platform/Windows/Platform_BaseTypes.h"

namespace GameCore::Cache::Lua {

class ICityCulturalIdentity : public GameCore::Lua::ScopedVirtualInstance<GameCore::Cache::Lua::ICityCulturalIdentity, GameCore::Cache::City::CulturalIdentity> {
public:
    // XP2 declaration 0x2776a90
    static void Register(lua_State * L);
    // XP2 declaration 0x2776b10
    virtual void PushMethods(lua_State * L, int t);
    // XP2 declaration 0x2776b00
    static void HandleMissingInstance(lua_State * L);
    // XP2 declaration 0x2779b40
    static const char * GetTypeName();
protected:
    // XP2 declaration 0x27793a0
    static int32 lGetLoyalty(lua_State * L);
    // XP2 declaration 0x27793b0
    static int32 lGetMaxLoyalty(lua_State * L);
    // XP2 declaration 0x27793c0
    static int32 lGetLoyaltyPerTurn(lua_State * L);
    // XP2 declaration 0x27793d0
    static int32 lGetLoyaltyPerTurnFromIdentityPressureRatio(lua_State * L);
    // XP2 declaration 0x2776dc0
    static int32 lGetLoyaltyPerTurnStatus(lua_State * L);
    // XP2 declaration 0x2776e10
    static int32 lGetPlayerIdentitiesInCity(lua_State * L);
    // XP2 declaration 0x2776f50
    static int32 lGetCityIdentityPressures(lua_State * L);
    // XP2 declaration 0x2777130
    static int32 lGetGovernorIdentityPressures(lua_State * L);
    // XP2 declaration 0x2777290
    static int32 lGetIdentitySourcesBreakdown(lua_State * L);
    // XP2 declaration 0x2777b60
    static int32 lGetIdentitySourcesDetailedBreakdown(lua_State * L);
    // XP2 declaration 0x27793e0
    static int32 lGetPotentialTransferPlayer(lua_State * L);
    // XP2 declaration 0x27793f0
    static int32 lGetConversionOutcome(lua_State * L);
    // XP2 declaration 0x2779400
    static int32 lGetTurnsToConversion(lua_State * L);
    // XP2 declaration 0x2779410
    static int32 lIsAlwaysFullyLoyal(lua_State * L);
    // XP2 declaration 0x2779420
    static int32 lGetLoyaltyLevel(lua_State * L);
};

} // namespace GameCore::Cache::Lua

#include "CivTech/SDKSources/HavokScript/source/virtualMachine/State.h"
#include "Civ6/Src/GameCore/XP2/Cache/Cache_City_CulturalIdentity.h"

namespace GameCore::Cache::Lua {
inline const char * ICityCulturalIdentity::GetTypeName() { return "CacheCityCulturalIdentity"; }
}
namespace GameCore::Cache::Lua {
inline int32 ICityCulturalIdentity::lGetConversionOutcome(lua_State * L) {
    return BasicLuaMethod(L, &GameCore::Cache::City::CulturalIdentity::GetConversionOutcome);
}
}
namespace GameCore::Cache::Lua {
inline int32 ICityCulturalIdentity::lGetLoyalty(lua_State * L) {
    return BasicLuaMethod(L, &GameCore::Cache::City::CulturalIdentity::GetLoyalty);
}
}
namespace GameCore::Cache::Lua {
inline int32 ICityCulturalIdentity::lGetLoyaltyLevel(lua_State * L) {
    return BasicLuaMethod(L, &GameCore::Cache::City::CulturalIdentity::GetLoyaltyLevel);
}
}
namespace GameCore::Cache::Lua {
inline int32 ICityCulturalIdentity::lGetLoyaltyPerTurn(lua_State * L) {
    return BasicLuaMethod(L, &GameCore::Cache::City::CulturalIdentity::GetLoyaltyPerTurn);
}
}
namespace GameCore::Cache::Lua {
inline int32 ICityCulturalIdentity::lGetLoyaltyPerTurnFromIdentityPressureRatio(lua_State * L) {
    return BasicLuaMethod(L, &GameCore::Cache::City::CulturalIdentity::GetLoyaltyPerTurnFromIdentityPressureRatio);
}
}
namespace GameCore::Cache::Lua {
inline int32 ICityCulturalIdentity::lGetMaxLoyalty(lua_State * L) {
    return BasicLuaMethod(L, &GameCore::Cache::City::CulturalIdentity::GetMaxLoyalty);
}
}
namespace GameCore::Cache::Lua {
inline int32 ICityCulturalIdentity::lGetPotentialTransferPlayer(lua_State * L) {
    return BasicLuaMethod(L, &GameCore::Cache::City::CulturalIdentity::GetPotentialTransferPlayer);
}
}
namespace GameCore::Cache::Lua {
inline int32 ICityCulturalIdentity::lGetTurnsToConversion(lua_State * L) {
    return BasicLuaMethod(L, &GameCore::Cache::City::CulturalIdentity::GetTurnsToConversion);
}
}
namespace GameCore::Cache::Lua {
inline int32 ICityCulturalIdentity::lIsAlwaysFullyLoyal(lua_State * L) {
    return BasicLuaMethod(L, &GameCore::Cache::City::CulturalIdentity::IsAlwaysFullyLoyal);
}
}

#include "CivTech/SDKSources/HavokScript/source/lua.h"
#include "Civ6/Src/GameCore/XP2/Cache/Cache_City_Instance.h"
#include "Civ6/Src/GameCore/Core/Cache/Cache_Context_Instance.h"
#include "Civ6/Src/GameCore/XP2/Cache/Cache_Player_Instance.h"
#include "CivTech/Libs/Localization/include/Localization.h"

namespace GameCore::Cache::Lua {

} // namespace GameCore::Cache::Lua
