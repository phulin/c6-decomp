#pragma once

#include "Reconstruction/inc/Libraries.hpp"

namespace GameCore::Cache::AI { class Diplomatic; }
struct lua_State;

#include "Civ6/Src/GameCore/Shared/Lua_ScopedVirtualInstance.h"
#include "CivTech/Libs/Platform/Windows/Platform_BaseTypes.parts/int32.hpp"

namespace GameCore::Cache::Lua {

class IAiDiplomacy : public GameCore::Lua::ScopedVirtualInstance<GameCore::Cache::Lua::IAiDiplomacy, GameCore::Cache::AI::Diplomatic> {
public:
    // XP2 declaration 0x276dfd0
    static void Register(lua_State * L);
    // XP2 declaration 0x276e050
    virtual void PushMethods(lua_State * L, int t);
    // XP2 declaration 0x276e040
    static void HandleMissingInstance(lua_State * L);
    // XP2 declaration 0x276e7d0
    static const char * GetTypeName();
protected:
    // XP2 declaration 0x276e370
    static int32 lGetDiplomaticScore(lua_State * L);
    // XP2 declaration 0x276e380
    static int32 lGetDiplomaticStateIndex(lua_State * L);
    // XP2 declaration 0x276e390
    static int32 lGetThreatFrom(lua_State * L);
    // XP2 declaration 0x276e3a0
    static int32 lGetTrustFrom(lua_State * L);
    // XP2 declaration 0x276e3b0
    static int32 lGetThreatString(lua_State * L);
    // XP2 declaration 0x276e3c0
    static int32 lGetTrustString(lua_State * L);
    // XP2 declaration 0x276e1f0
    static int32 lGetDiplomaticModifiers(lua_State * L);
    // XP2 declaration 0x276e330
    static int32 lGetDealItemDesirability(lua_State * L);
    // XP2 declaration 0x276e340
    static int32 lGetDealItemDesirabilityString(lua_State * L);
};

} // namespace GameCore::Cache::Lua

#include "CivTech/SDKSources/HavokScript/source/virtualMachine/State.h"
#include "Civ6/Src/GameCore/XP2/Cache/Cache_Ai_Diplomatic.h"

namespace GameCore::Cache::Lua {
inline const char * IAiDiplomacy::GetTypeName() { return "CacheAiDiplomacy"; }
}
namespace GameCore::Cache::Lua {
inline int32 IAiDiplomacy::lGetDiplomaticScore(lua_State * L) {
    return BasicLuaMethod(L, &GameCore::Cache::AI::Diplomatic::GetDiplomaticScore);
}
}
namespace GameCore::Cache::Lua {
inline int32 IAiDiplomacy::lGetDiplomaticStateIndex(lua_State * L) {
    return BasicLuaMethod(L, &GameCore::Cache::AI::Diplomatic::GetDiplomaticStateIndex);
}
}
namespace GameCore::Cache::Lua {
inline int32 IAiDiplomacy::lGetThreatFrom(lua_State * L) {
    return BasicLuaMethod(L, &GameCore::Cache::AI::Diplomatic::GetThreatFrom);
}
}
namespace GameCore::Cache::Lua {
inline int32 IAiDiplomacy::lGetThreatString(lua_State * L) {
    return BasicLuaMethod(L, &GameCore::Cache::AI::Diplomatic::GetThreatString);
}
}
namespace GameCore::Cache::Lua {
inline int32 IAiDiplomacy::lGetTrustFrom(lua_State * L) {
    return BasicLuaMethod(L, &GameCore::Cache::AI::Diplomatic::GetTrustFrom);
}
}
namespace GameCore::Cache::Lua {
inline int32 IAiDiplomacy::lGetTrustString(lua_State * L) {
    return BasicLuaMethod(L, &GameCore::Cache::AI::Diplomatic::GetTrustString);
}
}
