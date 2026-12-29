#include "Civ6/Src/GameCore/XP2/Cache/Cache_Game_Instance.h"
#include "Civ6/Src/GameCore/XP2/Cache/Cache_Lua_IEmergencyManager.h"
#include "Civ6/Src/GameCore/Shared/Base/Cache/Cache_Lua_IDefinitions.h"
#include "Civ6/Src/GameCore/XP2/Cache/Cache_Lua_IGameEras.h"
#include "Civ6/Src/GameCore/Shared/XP1/Cache/Cache_Lua_IGameHistoryManager.h"
#include "Civ6/Src/GameCore/Shared/XP1/Cache/XP1_Cache_Lua_IGame.h"
#include "CivTech/Libs/Platform/Common/Platform_Memory.h"
#include "CivTech/SDKSources/HavokScript/source/virtualMachine/State.h"
#include "CivTech/SDKSources/HavokScript/source/lua.h"
#include "Civ6/Src/GameCore/Shared/Lua_StaticVirtualInstance.h"
#include "Civ6/Src/GameCore/Shared/Base/Cache/Cache_Lua_IGame.h"

namespace GameCore::Cache::Lua::XP1 {

// Linux XP2 RVA 0x280df60
void IGame::RegisterMembers(lua_State * L) {
    GameCore::Cache::Lua::IGame::RegisterMembers(L);
    RegisterMethod(L, lGetHistoryManager, "GetHistoryManager");
    RegisterMethod(L, lGetEras, "GetEras");
    RegisterMethod(L, lGetEmergencyManager, "GetEmergencyManager");
}

// Linux XP2 RVA 0x280e030
int32 IGame::lGetEmergencyManager(lua_State * L) {
    auto* instance = GetInstance(L, 0);
    if (instance) {
        GameCore::Cache::Lua::IEmergencyManager::Push(L, const_cast<GameCore::Cache::Emergency::Manager *>(&instance->GetEmergencyManager()));
        return 1;
    }
    return 0;
}

// Linux XP2 RVA 0x280dff0
int32 IGame::lGetEras(lua_State * L) {
    auto* instance = GetInstance(L, 0);
    if (instance) {
        GameCore::Cache::Lua::IGameEras::Push(L, const_cast<GameCore::Cache::Game::Eras *>(&instance->GetEras()));
        return 1;
    }
    return 0;
}

// Linux XP2 RVA 0x280dfb0
int32 IGame::lGetHistoryManager(lua_State * L) {
    auto* instance = GetInstance(L, 0);
    if (instance) {
        GameCore::Cache::Lua::IGameHistoryManager::Push(L, const_cast<GameCore::Cache::Game::History::Manager *>(&instance->GetHistoryManager()));
        return 1;
    }
    return 0;
}

// Linux XP2 RVA 0x280def0
void IGame::Register(lua_State* L) {
    if (!ms_pkInitializer) {
        ms_pkInitializer.reset(new (Platform::GetMemBlockType(),
            "../../Public/Mac/../../../Civ6/Src/GameCore/Shared/XP1/Cache/XP1_Cache_Lua_IGame.cpp",
            22, 51, 0) IGame());
    }
    RegisterMethods(L);
}

} // namespace GameCore::Cache::Lua::XP1
