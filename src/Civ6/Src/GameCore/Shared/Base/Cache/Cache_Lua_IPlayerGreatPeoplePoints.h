#pragma once

#include "Reconstruction/inc/Libraries.hpp"

namespace GameCore::Cache::Player { class GreatPeoplePoints; }
struct lua_State;

#include "Civ6/Src/GameCore/Shared/Lua_ScopedVirtualInstance.h"
#include "CivTech/Libs/Platform/Windows/Platform_BaseTypes.parts/int32.hpp"

namespace GameCore::Cache::Lua {

class IPlayerGreatPeoplePoints : public GameCore::Lua::ScopedVirtualInstance<GameCore::Cache::Lua::IPlayerGreatPeoplePoints, GameCore::Cache::Player::GreatPeoplePoints> {
public:
    // XP2 declaration 0x27a4bc0
    static void Register(lua_State * L);
    // XP2 declaration 0x27a4c40
    virtual void PushMethods(lua_State * L, int t);
    // XP2 declaration 0x27a4c30
    static void HandleMissingInstance(lua_State * L);
    // XP2 declaration 0x279e9a0
    static const char * GetTypeName();
protected:
    // XP2 declaration 0x27a4cd0
    static int32 lGetPointsTotal(lua_State * L);
    // XP2 declaration 0x27a4ce0
    static int32 lGetPointsPerTurn(lua_State * L);
};

} // namespace GameCore::Cache::Lua

#include "CivTech/SDKSources/HavokScript/source/virtualMachine/State.h"
#include "Civ6/Src/GameCore/XP2/Cache/Cache_Player_GreatPeoplePoints.h"
namespace GameCore::Cache::Lua {
inline const char * IPlayerGreatPeoplePoints::GetTypeName() { return "CachePlayerGreatPeoplePoints"; }
}

namespace GameCore::Cache::Lua {
inline int32 IPlayerGreatPeoplePoints::lGetPointsPerTurn(lua_State * L) {
    return BasicLuaMethod(L, &GameCore::Cache::Player::GreatPeoplePoints::GetPointsPerTurn);
}
}
namespace GameCore::Cache::Lua {
inline int32 IPlayerGreatPeoplePoints::lGetPointsTotal(lua_State * L) {
    return BasicLuaMethod(L, &GameCore::Cache::Player::GreatPeoplePoints::GetPointsTotal);
}
}
