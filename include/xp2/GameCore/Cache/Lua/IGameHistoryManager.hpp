#pragma once

#include "xp2/types.hpp"
#include "xp2/GameCore/Lua/ScopedVirtualInstance.hpp"

namespace xp2::GameCore::Cache::Lua {

class IGameHistoryManager : public GameCore::Lua::ScopedVirtualInstance<xp2::Type<"GameCore::Cache::Lua::IGameHistoryManager, GameCore::Cache::Game::History::Manager">> {
public:
    // XP2 declaration 0x2790050
    // DWARF: static void Register(lua_State * L);
    static void Register(xp2::Type<"lua_State"> * L);
    // XP2 declaration 0x27900c0
    // DWARF: static void HandleMissingInstance(lua_State * L);
    static void HandleMissingInstance(xp2::Type<"lua_State"> * L);
    // XP2 declaration 0x27900d0
    // DWARF: virtual void PushMethods(lua_State * L, int t);
    virtual void PushMethods(xp2::Type<"lua_State"> * L, int t);
protected:
    // XP2 declaration 0x27901f0
    // DWARF: static int32 lGetMomentData(lua_State * L);
    static int32_t lGetMomentData(xp2::Type<"lua_State"> * L);
    // XP2 declaration 0x2790270
    // DWARF: static int32 lGetAllMomentsData(lua_State * L);
    static int32_t lGetAllMomentsData(xp2::Type<"lua_State"> * L);
    // XP2 declaration 0x2790450
    // DWARF: static int32 lHasPrideMoments(lua_State * L);
    static int32_t lHasPrideMoments(xp2::Type<"lua_State"> * L);
    // XP2 declaration 0x2790530
    // DWARF: static int32 lWritePrideMomentInfo(lua_State * L);
    static int32_t lWritePrideMomentInfo(xp2::Type<"lua_State"> * L);
private:
    // XP2 declaration 0x27919e0
    // DWARF: static Lua::Table ExposeMomentData(lua_State * L, const GameCore::Cache::Game::History::Manager::Moment * pkMoment);
    static xp2::Type<"Lua::Table"> ExposeMomentData(xp2::Type<"lua_State"> * L, const xp2::Type<"GameCore::Cache::Game::History::Manager::Moment"> * pkMoment);
public:
    // XP2 declaration 0x2791fe0
    IGameHistoryManager();
protected:
    // XP2 declaration 0x2792000
    // DWARF: static int32 lGetMomentType(lua_State * L);
    static int32_t lGetMomentType(xp2::Type<"lua_State"> * L);
    // XP2 declaration 0x2792010
    // DWARF: static int32 lGetMomentCount(lua_State * L);
    static int32_t lGetMomentCount(xp2::Type<"lua_State"> * L);
public:
    // XP2 declaration 0x2792c60
    static const char * GetTypeName();
};

} // namespace xp2::GameCore::Cache::Lua
