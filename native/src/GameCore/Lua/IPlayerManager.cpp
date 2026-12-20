#include "GameCore/Lua/IPlayerManager.hpp"
#include "GameCore/Lua/IPlayer.hpp"
#include "GameCore/Player/Manager.hpp"
#include "lua_State.hpp"
#include "GameCore/Lua/API.hpp"
#include "GameCore/Lua/StaticVirtualInstance.inl"

namespace GameCore::Lua {

// Linux XP2 RVA 0x2cdab70
void IPlayerManager::RegisterMembers(lua_State * L) {
    RegisterMethod(L, lGetWasEverAliveCount, "GetWasEverAliveCount");
    RegisterMethod(L, lGetAliveMajorsCount, "GetAliveMajorsCount");
    RegisterMethod(L, lGetWasEverAliveMajorsCount, "GetWasEverAliveMajorsCount");
    RegisterMethod(L, lGetAliveMinorsCount, "GetAliveMinorsCount");
    RegisterMethod(L, lGetAliveBarbariansCount, "GetAliveBarbariansCount");
    RegisterMethod(L, lIsValid, "IsValid");
    RegisterMethod(L, lIsValidID, "IsValidID");
    RegisterMethod(L, lIsAlive, "IsAlive");
    RegisterMethod(L, lWasEverAlive, "WasEverAlive");
    RegisterMethod(L, lGetPlayer, "GetPlayer");
    RegisterMethod(L, lGetAlive, "GetAlive");
    RegisterMethod(L, lGetAliveIDs, "GetAliveIDs");
    RegisterMethod(L, lGetWasEverAlive, "GetWasEverAlive");
    RegisterMethod(L, lGetWasEverAliveIDs, "GetWasEverAliveIDs");
    RegisterMethod(L, lGetAliveMajors, "GetAliveMajors");
    RegisterMethod(L, lGetAliveMajorIDs, "GetAliveMajorIDs");
    RegisterMethod(L, lGetWasEverAliveMajors, "GetWasEverAliveMajors");
    RegisterMethod(L, lGetWasEverAliveMajorIDs, "GetWasEverAliveMajorIDs");
    RegisterMethod(L, lGetAliveMinors, "GetAliveMinors");
    RegisterMethod(L, lGetAliveMinorIDs, "GetAliveMinorIDs");
    RegisterMethod(L, lGetAliveBarbarians, "GetAliveBarbarians");
    RegisterMethod(L, lGetAliveBarbarianIDs, "GetAliveBarbarianIDs");
    RegisterMethod(L, lSetLocalObserverTo, "SetLocalObserverTo");
    RegisterMethod(L, lSetLocalPlayerAndObserver, "SetLocalPlayerAndObserver");
    RegisterMethod(L, lGetProperty, "GetProperty");
    RegisterMethod(L, lGetDefaultProperty, "GetDefaultProperty");
    RegisterMethod(L, lSetProperty, "SetProperty");
    RegisterMethod(L, lSetDefaultProperty, "SetDefaultProperty");
}

// Linux XP2 RVA 0x2cdbc90
const char * IPlayerManager::GetInstanceName() { return "PlayerManager"; }

// Linux XP2 RVA 0x2cdaaf0
void IPlayerManager::Register(lua_State* L) {
    if (!ms_pkInitializer) ms_pkInitializer = std::make_unique<IPlayerManager>();
    RegisterMethods(L);
}

} // namespace GameCore::Lua
