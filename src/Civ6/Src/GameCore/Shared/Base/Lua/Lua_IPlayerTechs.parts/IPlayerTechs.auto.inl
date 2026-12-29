#pragma once
#include "Civ6/Src/GameCore/Shared/Base/Lua/Lua_IPlayerTechs.h"
namespace GameCore::Lua {
inline const char * IPlayerTechs::GetTypeName() { return "PlayerTechs"; }
}
#include "CivTech/SDKSources/HavokScript/source/virtualMachine/State.h"
#include "Civ6/Src/GameCore/XP2/Common/Player_Techs.h"
namespace GameCore::Lua {
inline void IPlayerTechs::HandleMissingInstance(lua_State * L) { DefaultHandleMissingInstance(L); }
}
namespace GameCore::Lua {
inline int32 IPlayerTechs::lGetResearchCost(lua_State* L) {
    return BasicLuaMethod(L, &GameCore::Player::Techs::GetResearchCost);
}
}
namespace GameCore::Lua {
inline int32 IPlayerTechs::lGetResearchProgress(lua_State* L) {
    return BasicLuaMethod(L, &GameCore::Player::Techs::GetResearchProgress);
}
}
namespace GameCore::Lua {
inline int32 IPlayerTechs::lCanResearch(lua_State* L) {
    return BasicLuaMethod(L, &GameCore::Player::Techs::CanResearch);
}
}
namespace GameCore::Lua {
inline int32 IPlayerTechs::lHasTech(lua_State* L) {
    return BasicLuaMethod(L, &GameCore::Player::Techs::HasTech);
}
}
namespace GameCore::Lua {
inline int32 IPlayerTechs::lHasBoostBeenTriggered(lua_State* L) {
    return BasicLuaMethod(L, &GameCore::Player::Techs::HasBoostBeenTriggered);
}
}
namespace GameCore::Lua {
inline int32 IPlayerTechs::lReverseBoost(lua_State* L) {
    return BasicLuaMethod(L, &GameCore::Player::Techs::ReverseBoost);
}
}
namespace GameCore::Lua {
inline int32 IPlayerTechs::lGetScienceYield(lua_State* L) {
    return BasicLuaMethod(L, &Player::Techs::GetScienceYield);
}
}
namespace GameCore::Lua {
inline int32 IPlayerTechs::lIsResearchingTech(lua_State* L) {
    return BasicLuaMethod(L, &Player::Techs::IsResearchingTech);
}
}
namespace GameCore::Lua {
inline int32 IPlayerTechs::lGetResearchingTech(lua_State* L) {
    return BasicLuaMethod(L, &Player::Techs::GetResearchingTech);
}
}
namespace GameCore::Lua {
inline int32 IPlayerTechs::lSetTech(lua_State* L) {
    return BasicLuaMethod(L, &Player::Techs::SetTech);
}
}
namespace GameCore::Lua {
inline int32 IPlayerTechs::lTriggerBoost(lua_State* L) {
    return BasicLuaMethod(L, &Player::Techs::TriggerBoost);
}
}
namespace GameCore::Lua {
inline int32 IPlayerTechs::lSetResearchProgress(lua_State* L) {
    return BasicLuaMethod(L, &Player::Techs::SetResearchProgress);
}
}
namespace GameCore::Lua {
inline int32 IPlayerTechs::lChangeCurrentResearchProgress(lua_State* L) {
    return BasicLuaMethod(L, &Player::Techs::ChangeCurrentResearchProgress);
}
}
