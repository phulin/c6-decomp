#pragma once
#include "Civ6/Src/GameCore/Shared/XP1/Cache/XP1_Cache_Lua_IPlayerDiplomacy.h"
#include "Civ6/Src/GameCore/XP2/Cache/Cache_Player_Diplomacy.h"
#include "Reconstruction/src/Platform/Memory.hpp"
#include "Reconstruction/src/GameCore/Lua/API.hpp"
#include "Civ6/Src/GameCore/Shared/Lua_ScopedVirtualInstance.parts/ScopedVirtualInstance.inl"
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
