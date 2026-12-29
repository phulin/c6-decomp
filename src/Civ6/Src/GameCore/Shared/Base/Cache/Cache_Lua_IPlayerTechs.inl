#pragma once

#include "Civ6/Src/GameCore/Shared/Base/Cache/Cache_Lua_IPlayerTechs.h"
#include "CivTech/SDKSources/HavokScript/source/virtualMachine/State.h"
#include "Civ6/Src/GameCore/XP2/Cache/Cache_Player_Techs.h"
namespace GameCore::Cache::Lua {
inline const char * IPlayerTechs::GetTypeName() { return "CachePlayerTechs"; }
}
namespace GameCore::Cache::Lua {
inline void IPlayerTechs::HandleMissingInstance(lua_State * L) { DefaultHandleMissingInstance(L); }
}
namespace GameCore::Cache::Lua {
inline int32 IPlayerTechs::lCanResearch(lua_State * L) {
    return BasicLuaMethod(L, &GameCore::Cache::Player::Techs::CanResearch);
}
}
namespace GameCore::Cache::Lua {
inline int32 IPlayerTechs::lCanTriggerBoost(lua_State * L) {
    return BasicLuaMethod(L, &GameCore::Cache::Player::Techs::CanTriggerBoost);
}
}
namespace GameCore::Cache::Lua {
inline int32 IPlayerTechs::lGetResearchCost(lua_State * L) {
    return BasicLuaMethod(L, &GameCore::Cache::Player::Techs::GetResearchCost);
}
}
namespace GameCore::Cache::Lua {
inline int32 IPlayerTechs::lGetResearchProgress(lua_State * L) {
    return BasicLuaMethod(L, &GameCore::Cache::Player::Techs::GetResearchProgress);
}
}
namespace GameCore::Cache::Lua {
inline int32 IPlayerTechs::lGetResearchingTech(lua_State * L) {
    return BasicLuaMethod(L, &GameCore::Cache::Player::Techs::GetResearchingTech);
}
}
namespace GameCore::Cache::Lua {
inline int32 IPlayerTechs::lGetScienceYield(lua_State * L) {
    return BasicLuaMethod(L, &GameCore::Cache::Player::Techs::GetScienceYield);
}
}
namespace GameCore::Cache::Lua {
inline int32 IPlayerTechs::lGetScienceYieldToolTip(lua_State * L) {
    return BasicLuaMethod(L, &GameCore::Cache::Player::Techs::GetScienceYieldToolTip);
}
}
namespace GameCore::Cache::Lua {
inline int32 IPlayerTechs::lHasBoostBeenTriggered(lua_State * L) {
    return BasicLuaMethod(L, &GameCore::Cache::Player::Techs::HasBoostBeenTriggered);
}
}
namespace GameCore::Cache::Lua {
inline int32 IPlayerTechs::lHasTech(lua_State * L) {
    return BasicLuaMethod(L, &GameCore::Cache::Player::Techs::HasTech);
}
}
namespace GameCore::Cache::Lua {
inline int32 IPlayerTechs::lIsResearchingTech(lua_State * L) {
    return BasicLuaMethod(L, &GameCore::Cache::Player::Techs::IsResearchingTech);
}
}
