#pragma once

#include "XP2/Types.hpp"
#include "GameCore/Cache/Game/History/Manager.hpp"
#include "GameCore/Lua/ScopedVirtualInstance.hpp"
#include "Lua/Table.hpp"

namespace GameCore::Cache::Lua {

class IGameHistoryManager : public GameCore::Lua::ScopedVirtualInstance<GameCore::Cache::Lua::IGameHistoryManager, GameCore::Cache::Game::History::Manager> {
public:
    static void Register(lua_State * L);
    // Linux XP2 RVA 0x27900c0
    static void HandleMissingInstance(lua_State* L) { DefaultHandleMissingInstance(L); }
    virtual void PushMethods(lua_State * L, int t);
protected:
    // XP2 declaration 0x27901f0
    static int32_t lGetMomentData(lua_State * L);
    // XP2 declaration 0x2790270
    static int32_t lGetAllMomentsData(lua_State * L);
    // XP2 declaration 0x2790450
    static int32_t lHasPrideMoments(lua_State * L);
    // XP2 declaration 0x2790530
    static int32_t lWritePrideMomentInfo(lua_State * L);
private:
    // XP2 declaration 0x27919e0
    // DWARF: static Lua::Table ExposeMomentData(lua_State * L, const GameCore::Cache::Game::History::Manager::Moment * pkMoment);
    static ::Lua::Table ExposeMomentData(lua_State * L, const GameCore::Cache::Game::History::Manager::Moment * pkMoment);
public:
    IGameHistoryManager();
protected:
    // XP2 declaration 0x2792000
    static int32_t lGetMomentType(lua_State * L);
    // XP2 declaration 0x2792010
    static int32_t lGetMomentCount(lua_State * L);
public:
    // Linux XP2 RVA 0x2792c60
    static const char* GetTypeName() { return "CacheGameHistoryManager"; }
};

} // namespace GameCore::Cache::Lua
