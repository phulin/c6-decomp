#pragma once

#include "Reconstruction/inc/Libraries.hpp"

namespace GameCore::Player { class Techs; }
struct lua_State;

#include "Civ6/Src/GameCore/Shared/Lua_ScopedInstance.h"
#include "CivTech/Libs/Platform/Windows/Platform_BaseTypes.parts/int32.hpp"

namespace GameCore::Lua {

class IPlayerTechs : public GameCore::Lua::ScopedInstance<GameCore::Lua::IPlayerTechs, GameCore::Player::Techs> {
public:
    // XP2 declaration 0x2cdcc30
    static void PushMethods(lua_State * L, int t);
    // XP2 declaration 0x2cdd240
    static void HandleMissingInstance(lua_State * L);
    // XP2 declaration 0x2cd6220
    static const char * GetTypeName();
protected:
    // XP2 declaration 0x2cdcf60
    static int32 lResearchQueue(lua_State * L);
    // XP2 declaration 0x2cdcfb0
    static int32 lResearchQueueAux(lua_State * L);
    // XP2 declaration 0x2cdd250
    static int32 lGetScienceYield(lua_State * L);
    // XP2 declaration 0x2cdd260
    static int32 lIsResearchingTech(lua_State * L);
    // XP2 declaration 0x2cdd270
    static int32 lGetResearchingTech(lua_State * L);
    // XP2 declaration 0x2cdd280
    static int32 lGetResearchCost(lua_State * L);
    // XP2 declaration 0x2cdd290
    static int32 lGetResearchProgress(lua_State * L);
    // XP2 declaration 0x2cdd080
    static int32 lGetTurnsLeft(lua_State * L);
    // XP2 declaration 0x2cdd0b0
    static int32 lGetTurnsToResearch(lua_State * L);
    // XP2 declaration 0x2cdd2a0
    static int32 lCanResearch(lua_State * L);
    // XP2 declaration 0x2cdd2b0
    static int32 lHasTech(lua_State * L);
    // XP2 declaration 0x2cdd2c0
    static int32 lSetTech(lua_State * L);
    // XP2 declaration 0x2cdd2d0
    static int32 lHasBoostBeenTriggered(lua_State * L);
    // XP2 declaration 0x2cdd2e0
    static int32 lTriggerBoost(lua_State * L);
    // XP2 declaration 0x2cdd2f0
    static int32 lReverseBoost(lua_State * L);
    // XP2 declaration 0x2cdd300
    static int32 lSetResearchProgress(lua_State * L);
    // XP2 declaration 0x2cdd100
    static int32 lSetResearchingTech(lua_State * L);
    // XP2 declaration 0x2cdd310
    static int32 lChangeCurrentResearchProgress(lua_State * L);
};

} // namespace GameCore::Lua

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
