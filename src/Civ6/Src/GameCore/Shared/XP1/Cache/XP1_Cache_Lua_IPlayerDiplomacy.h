#pragma once

#include "Reconstruction/inc/Libraries.hpp"

struct lua_State;

#include "Civ6/Src/GameCore/Shared/Base/Cache/Cache_Lua_IPlayerDiplomacy.h"
#include "CivTech/Libs/Platform/Windows/Platform_BaseTypes.parts/int32.hpp"

namespace GameCore::Cache::Lua::XP1 {

class IPlayerDiplomacy : public GameCore::Cache::Lua::IPlayerDiplomacy {
public:
    // XP2 declaration 0x280f2c0
    static void Register(lua_State * L);
    // XP2 declaration 0x280f330
    virtual void PushMethods(lua_State * L, int t);
protected:
    // XP2 declaration 0x280f520
    static int32 lGetAllianceLevel(lua_State * L);
    // XP2 declaration 0x280f530
    static int32 lGetAllianceType(lua_State * L);
    // XP2 declaration 0x280f550
    static int32 lGetAllianceTurnsToNextLevel(lua_State * L);
    // XP2 declaration 0x280f540
    static int32 lGetAllianceTurnsThisLevel(lua_State * L);
    // XP2 declaration 0x280f560
    static int32 lGetAllianceTurnsUntilExpiration(lua_State * L);
    // XP2 declaration 0x280f570
    static int32 lGetAlliancePointsPerTurn(lua_State * L);
    // XP2 declaration 0x280f480
    static int32 lGetAlliancePointsTooltip(lua_State * L);
};

} // namespace GameCore::Cache::Lua::XP1

#include "Civ6/Src/GameCore/XP2/Cache/Cache_Player_Diplomacy.h"
#include "Reconstruction/src/Platform/Memory.hpp"
#include "Reconstruction/src/GameCore/Lua/API.hpp"
#include "Civ6/Src/GameCore/Shared/Lua_ScopedVirtualInstance.h"
namespace GameCore::Cache::Lua::XP1 {
inline void IPlayerDiplomacy::Register(lua_State* L) {
    if (!ms_pkInitializer) {
        ms_pkInitializer.reset(new (Platform::GetMemBlockType(),
            "../../Public/Mac/../../../Civ6/Src/GameCore/Shared/XP1/Cache/XP1_Cache_Lua_IPlayerDiplomacy.cpp",
            30, 51, 0) IPlayerDiplomacy());
    }
}
}
namespace GameCore::Cache::Lua::XP1 {
inline int32 IPlayerDiplomacy::lGetAllianceLevel(lua_State * L) {
    return BasicLuaMethod(L, &GameCore::Cache::Player::Diplomacy::GetAllianceLevel);
}
}
namespace GameCore::Cache::Lua::XP1 {
inline int32 IPlayerDiplomacy::lGetAlliancePointsPerTurn(lua_State * L) {
    return BasicLuaMethod(L, &GameCore::Cache::Player::Diplomacy::GetAlliancePointsPerTurn);
}
}
namespace GameCore::Cache::Lua::XP1 {
inline int32 IPlayerDiplomacy::lGetAllianceTurnsThisLevel(lua_State * L) {
    return BasicLuaMethod(L, &GameCore::Cache::Player::Diplomacy::GetAllianceTurnsThisLevel);
}
}
namespace GameCore::Cache::Lua::XP1 {
inline int32 IPlayerDiplomacy::lGetAllianceTurnsToNextLevel(lua_State * L) {
    return BasicLuaMethod(L, &GameCore::Cache::Player::Diplomacy::GetAllianceTurnsToNextLevel);
}
}
namespace GameCore::Cache::Lua::XP1 {
inline int32 IPlayerDiplomacy::lGetAllianceTurnsUntilExpiration(lua_State * L) {
    return BasicLuaMethod(L, &GameCore::Cache::Player::Diplomacy::GetAllianceTurnsUntilExpiration);
}
}
namespace GameCore::Cache::Lua::XP1 {
inline int32 IPlayerDiplomacy::lGetAllianceType(lua_State * L) {
    return BasicLuaMethod(L, &GameCore::Cache::Player::Diplomacy::GetAllianceType);
}
}
