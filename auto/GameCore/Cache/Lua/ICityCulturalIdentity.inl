#pragma once
#include "GameCore/Cache/Lua/ICityCulturalIdentity.hpp"
#include "lua_State.hpp"
#include "GameCore/Cache/City/CulturalIdentity.hpp"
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
