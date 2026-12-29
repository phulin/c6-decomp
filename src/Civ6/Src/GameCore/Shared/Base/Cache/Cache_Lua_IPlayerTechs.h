#pragma once

#include "Reconstruction/inc/Libraries.hpp"

namespace GameCore::Cache::Player { class Techs; }
struct lua_State;

#include "Civ6/Src/GameCore/Shared/Lua_ScopedVirtualInstance.h"
#include "CivTech/Libs/Platform/Windows/Platform_BaseTypes.parts/int32.hpp"

namespace GameCore::Cache::Lua {

class IPlayerTechs : public GameCore::Lua::ScopedVirtualInstance<GameCore::Cache::Lua::IPlayerTechs, GameCore::Cache::Player::Techs> {
public:
    // XP2 declaration 0x27a81e0
    static void Register(lua_State * L);
    // XP2 declaration 0x27a8260
    virtual void PushMethods(lua_State * L, int t);
    // XP2 declaration 0x27a8250
    static void HandleMissingInstance(lua_State * L);
    // XP2 declaration 0x279e910
    static const char * GetTypeName();
protected:
    // XP2 declaration 0x27a8560
    static int32 lResearchQueue(lua_State * L);
    // XP2 declaration 0x27a85b0
    static int32 lResearchQueueAux(lua_State * L);
    // XP2 declaration 0x27a8970
    static int32 lGetScienceYield(lua_State * L);
    // XP2 declaration 0x27a8980
    static int32 lGetScienceYieldToolTip(lua_State * L);
    // XP2 declaration 0x27a8990
    static int32 lIsResearchingTech(lua_State * L);
    // XP2 declaration 0x27a89a0
    static int32 lGetResearchingTech(lua_State * L);
    // XP2 declaration 0x27a89b0
    static int32 lGetResearchCost(lua_State * L);
    // XP2 declaration 0x27a89c0
    static int32 lGetResearchProgress(lua_State * L);
    // XP2 declaration 0x27a86b0
    static int32 lGetTurnsLeft(lua_State * L);
    // XP2 declaration 0x27a86e0
    static int32 lGetTurnsToResearch(lua_State * L);
    // XP2 declaration 0x27a89d0
    static int32 lCanResearch(lua_State * L);
    // XP2 declaration 0x27a89e0
    static int32 lHasTech(lua_State * L);
    // XP2 declaration 0x27a89f0
    static int32 lHasBoostBeenTriggered(lua_State * L);
    // XP2 declaration 0x27a8a00
    static int32 lCanTriggerBoost(lua_State * L);
    // XP2 declaration 0x27a8730
    static int32 lGetResearchPath(lua_State * L);
    // XP2 declaration 0x27a88b0
    static int32 lGetResearchQueue(lua_State * L);
    // XP2 declaration 0x27a8a10
    static int32 lIsTechRevealed(lua_State * L);
};

} // namespace GameCore::Cache::Lua

#include "CivTech/SDKSources/HavokScript/source/virtualMachine/State.h"
#include "Civ6/Src/GameCore/XP2/Cache/Cache_Player_Techs.h"
namespace GameCore::Cache::Lua {
inline const char * IPlayerTechs::GetTypeName() { return "CachePlayerTechs"; }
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

namespace GameCore::Cache::Lua {

// Linux XP2 RVA 0x27a8a10
inline int32 IPlayerTechs::lIsTechRevealed(lua_State * L) {
    return BasicLuaMethod<bool, GameCore::TechTypes>(L, &GameCore::Cache::Player::Techs::IsTechRevealed);
}

} // namespace GameCore::Cache::Lua
