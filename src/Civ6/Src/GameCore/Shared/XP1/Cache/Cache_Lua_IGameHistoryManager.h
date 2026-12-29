#pragma once

#include "Reconstruction/inc/Libraries.hpp"

namespace Lua { class Table; }
struct lua_State;

#include "Civ6/Src/GameCore/XP2/Cache/Cache_Game_History_Manager.h"
#include "Civ6/Src/GameCore/Shared/Lua_ScopedVirtualInstance.h"
#include "CivTech/Libs/Platform/Windows/Platform_BaseTypes.parts/int32.hpp"

namespace GameCore::Cache::Lua {

class IGameHistoryManager : public GameCore::Lua::ScopedVirtualInstance<GameCore::Cache::Lua::IGameHistoryManager, GameCore::Cache::Game::History::Manager> {
public:
    // XP2 declaration 0x2790050
    static void Register(lua_State * L);
    // XP2 declaration 0x27900d0
    virtual void PushMethods(lua_State * L, int t);
    // XP2 declaration 0x27900c0
    static void HandleMissingInstance(lua_State * L);
    // XP2 declaration 0x2792c60
    static const char * GetTypeName();
protected:
    // XP2 declaration 0x2792000
    static int32 lGetMomentType(lua_State * L);
    // XP2 declaration 0x27901f0
    static int32 lGetMomentData(lua_State * L);
    // XP2 declaration 0x2790270
    static int32 lGetAllMomentsData(lua_State * L);
    // XP2 declaration 0x2790450
    static int32 lHasPrideMoments(lua_State * L);
    // XP2 declaration 0x2792010
    static int32 lGetMomentCount(lua_State * L);
    // XP2 declaration 0x2790530
    static int32 lWritePrideMomentInfo(lua_State * L);
private:
    // XP2 declaration 0x27919e0
    static ::Lua::Table ExposeMomentData(lua_State * L, const GameCore::Cache::Game::History::Manager::Moment * pkMoment);
};

} // namespace GameCore::Cache::Lua

#include "CivTech/SDKSources/HavokScript/source/virtualMachine/State.h"

namespace GameCore::Cache::Lua {
inline const char * IGameHistoryManager::GetTypeName() { return "CacheGameHistoryManager"; }
}
namespace GameCore::Cache::Lua {
inline int32 IGameHistoryManager::lGetMomentCount(lua_State * L) {
    return BasicLuaMethod(L, &GameCore::Cache::Game::History::Manager::GetMomentCount);
}
}
namespace GameCore::Cache::Lua {
inline int32 IGameHistoryManager::lGetMomentType(lua_State * L) {
    return BasicLuaMethod(L, &GameCore::Cache::Game::History::Manager::GetMomentType);
}
}
