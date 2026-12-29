#pragma once

#include "Civ6/Src/GameCore/Shared/XP1/Cache/Cache_Lua_ICityCulturalIdentity.h"
#include "CivTech/SDKSources/HavokScript/source/virtualMachine/State.h"
#include "Civ6/Src/GameCore/XP2/Cache/Cache_City_CulturalIdentity.h"
namespace GameCore::Cache::Lua {
inline void ICityCulturalIdentity::HandleMissingInstance(lua_State * L) { DefaultHandleMissingInstance(L); }
}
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
