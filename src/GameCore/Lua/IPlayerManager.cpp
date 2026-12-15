#include "GameCore/Reporting/Event/Functions.hpp"
#include "GameCore/Game/Initialization.hpp"
#include "GameCore/Lua/Utility/Functions.hpp"
#include "GameCore/Player/CleanupOrders.hpp"
#include "GameCore/Lua/ScriptMap.hpp"
#include "GameCore/Lua/IPlayer.hpp"
#include "GameCore/Lua/IPlayerManager.hpp"

namespace GameCore::Lua {

// Linux XP2 RVA 0x2cdaaf0
void IPlayerManager::Register(lua_State* L) {
    if (!ms_pkInitializer) ms_pkInitializer = std::make_shared<IPlayerManager>();
    RegisterMethods(L);
}

// Linux XP2 RVA 0x2cdab60
Simulation::Initialization::Initializer* IPlayerManager::GetInstance(lua_State* L, int) {
    return &ScriptMapBindings::Get(L).map.world.game;
}

// Linux XP2 RVA 0x2cdab70
void IPlayerManager::RegisterMembers(lua_State* L) {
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

namespace {
using Simulation::Initialization::Initializer;

const Initializer* playerArgument(lua_State* L, int& id) {
    if (lua_gettop(L) < 1) return nullptr;
    const auto* game = IPlayerManager::GetInstance(L, 1);
    if (!game->IsPlayerManagerInitialized()) return nullptr;
    id = static_cast<int>(lua_tointeger(L, 1));
    return static_cast<unsigned>(id) <= Initializer::scratch_id ? game : nullptr;
}

int pushRoster(lua_State* L, const std::vector<int>& ids, bool references) {
    lua_createtable(L, static_cast<int>(ids.size()), 0);
    int index = 1;
    for (int id : ids) {
        if (references) IPlayer::PushPlayer(L, PlayerTypes(id));
        else lua_pushinteger(L, id);
        lua_rawseti(L, -2, index++);
    }
    return 1;
}
} // namespace

// Linux XP2 RVA 0x2cdade0
int32_t IPlayerManager::lIsValid(lua_State* L) {
    int id;
    const auto* game = playerArgument(L, id);
    lua_pushboolean(L, game && game->GetPlayerToIndex()[id] != -1);
    return 1;
}

// Linux XP2 RVA 0x2cdae40
int32_t IPlayerManager::lIsValidID(lua_State* L) {
    int id;
    const auto* game = playerArgument(L, id);
    lua_pushboolean(L, game != nullptr);
    return 1;
}

// Linux XP2 RVA 0x2cdaea0
int32_t IPlayerManager::lIsAlive(lua_State* L) {
    int id;
    const auto* game = playerArgument(L, id);
    lua_pushboolean(L, game && game->GetPlayer(id) && game->turn_state(id).IsAlive());
    return 1;
}

// Linux XP2 RVA 0x2cdaf00
int32_t IPlayerManager::lWasEverAlive(lua_State* L) {
    int id;
    const auto* game = playerArgument(L, id);
    const auto* player = game ? game->GetPlayer(id) : nullptr;
    lua_pushboolean(L, player && player->WasEverAlive());
    return 1;
}

// Linux XP2 RVA 0x2cdaf60
int32_t IPlayerManager::lGetPlayer(lua_State* L) {
    int id;
    const auto* game = playerArgument(L, id);
    if (!game || game->GetPlayerToIndex()[id] == -1) return 0;
    IPlayer::PushPlayer(L, PlayerTypes(id));
    return 1;
}

// Linux XP2 RVA 0x2cdafd0
int32_t IPlayerManager::lGetAlive(lua_State* L) {
    return pushRoster(L, GetInstance(L, 1)->GetAlive(), true);
}

// Linux XP2 RVA 0x2cdb080
int32_t IPlayerManager::lGetAliveIDs(lua_State* L) {
    return pushRoster(L, GetInstance(L, 1)->GetAliveIDs(), false);
}

// Linux XP2 RVA 0x2cdb120
int32_t IPlayerManager::lGetWasEverAlive(lua_State* L) {
    return pushRoster(L, GetInstance(L, 1)->GetWasEverAlive(), true);
}

// Linux XP2 RVA 0x2cdb1d0
int32_t IPlayerManager::lGetWasEverAliveIDs(lua_State* L) {
    return pushRoster(L, GetInstance(L, 1)->GetWasEverAliveIDs(), false);
}

// Linux XP2 RVA 0x2cdb270
int32_t IPlayerManager::lGetAliveMajors(lua_State* L) {
    return pushRoster(L, GetInstance(L, 1)->GetAliveMajors(), true);
}

// Linux XP2 RVA 0x2cdb320
int32_t IPlayerManager::lGetAliveMajorIDs(lua_State* L) {
    return pushRoster(L, GetInstance(L, 1)->GetAliveMajorIDs(), false);
}

// Linux XP2 RVA 0x2cdb3c0
int32_t IPlayerManager::lGetWasEverAliveMajors(lua_State* L) {
    return pushRoster(L, GetInstance(L, 1)->GetWasEverAliveMajors(), true);
}

// Linux XP2 RVA 0x2cdb470
int32_t IPlayerManager::lGetWasEverAliveMajorIDs(lua_State* L) {
    return pushRoster(L, GetInstance(L, 1)->GetWasEverAliveMajorIDs(), false);
}

// Linux XP2 RVA 0x2cdb510
int32_t IPlayerManager::lGetAliveMinors(lua_State* L) {
    return pushRoster(L, GetInstance(L, 1)->GetAliveMinors(), true);
}

// Linux XP2 RVA 0x2cdb5c0
int32_t IPlayerManager::lGetAliveMinorIDs(lua_State* L) {
    return pushRoster(L, GetInstance(L, 1)->GetAliveMinorIDs(), false);
}

// Linux XP2 RVA 0x2cdb660
int32_t IPlayerManager::lGetAliveBarbarians(lua_State* L) {
    return pushRoster(L, GetInstance(L, 1)->GetAliveBarbarians(), true);
}

// Linux XP2 RVA 0x2cdb710
int32_t IPlayerManager::lGetAliveBarbarianIDs(lua_State* L) {
    return pushRoster(L, GetInstance(L, 1)->GetAliveBarbarianIDs(), false);
}

// XP2 pending 0x2cdb7b0
int32_t IPlayerManager::lSetLocalObserverTo(lua_State * L) {
    /* XP2 assembly
    0x2cdb7b0: push   r14
    0x2cdb7b2: push   rbx
    0x2cdb7b3: push   rax
    0x2cdb7b4: mov    rbx,rdi
    0x2cdb7b7: call   1e81590 <GameCore::Player::Manager::GetInstance()@plt>
    0x2cdb7bc: mov    r14,rax
    0x2cdb7bf: mov    esi,0x1
    0x2cdb7c4: mov    rdi,rbx
    0x2cdb7c7: call   1f91d30 <GameCore::Lua::IPlayer::GetPlayerID(lua_State*, int)@plt>
    0x2cdb7cc: mov    rdi,r14
    0x2cdb7cf: mov    esi,eax
    0x2cdb7d1: call   1e93490 <GameCore::Player::Manager::SetLocalObserverTo(GameCore::PlayerTypes)@plt>
    0x2cdb7d6: xor    eax,eax
    0x2cdb7d8: add    rsp,0x8
    0x2cdb7dc: pop    rbx
    0x2cdb7dd: pop    r14
    0x2cdb7df: ret
    */
    xp2::unimplemented(0x2cdb7b0);
}

// XP2 pending 0x2cdb7e0
int32_t IPlayerManager::lSetLocalPlayerAndObserver(lua_State * L) {
    /* XP2 assembly
    0x2cdb7e0: push   rbp
    0x2cdb7e1: push   r14
    0x2cdb7e3: push   rbx
    0x2cdb7e4: mov    rbx,rdi
    0x2cdb7e7: call   1e81590 <GameCore::Player::Manager::GetInstance()@plt>
    0x2cdb7ec: mov    r14,rax
    0x2cdb7ef: mov    esi,0x1
    0x2cdb7f4: mov    rdi,rbx
    0x2cdb7f7: call   1f91d30 <GameCore::Lua::IPlayer::GetPlayerID(lua_State*, int)@plt>
    0x2cdb7fc: mov    ebp,eax
    0x2cdb7fe: mov    esi,0x2
    0x2cdb803: mov    rdi,rbx
    0x2cdb806: call   1f91d30 <GameCore::Lua::IPlayer::GetPlayerID(lua_State*, int)@plt>
    0x2cdb80b: mov    ecx,0x1
    0x2cdb810: mov    rdi,r14
    0x2cdb813: mov    esi,ebp
    0x2cdb815: mov    edx,eax
    0x2cdb817: call   1e55c60 <GameCore::Player::Manager::SetLocalPlayerAndObserver(GameCore::PlayerTypes, GameCore::PlayerTypes, bool)@plt>
    0x2cdb81c: xor    eax,eax
    0x2cdb81e: pop    rbx
    0x2cdb81f: pop    r14
    0x2cdb821: pop    rbp
    0x2cdb822: ret
    */
    xp2::unimplemented(0x2cdb7e0);
}

// Linux XP2 RVA 0x2cdb830
int32_t IPlayerManager::lGetProperty(lua_State* L) {
    auto* manager = ScriptMapBindings::Get(L).playerProperties;
    if (!manager) return luaL_error(L, "No player property manager bound.");
    const int n = lua_gettop(L);
    if (n < 2) return 0;
    const auto player = int(IPlayer::GetPlayerID(L, 1));
    const auto key = Utility::GetNumberOrHash(L, 2);
    return Utility::PushProperty(L, n == 2 ? manager->FindProperty(player, key)
        : manager->FindProperty(player, key, Utility::GetNumberOrHash(L, 3)));
}

// Linux XP2 RVA 0x2cdb8f0
int32_t IPlayerManager::lGetDefaultProperty(lua_State* L) {
    auto* manager = ScriptMapBindings::Get(L).playerProperties;
    if (!manager) return luaL_error(L, "No player property manager bound.");
    const int n = lua_gettop(L);
    if (!n) return 0;
    const auto key = Utility::GetNumberOrHash(L, 1);
    return Utility::PushProperty(L, n < 3 ? manager->FindDefaultProperty(key)
        : manager->FindDefaultProperty(key, Utility::GetNumberOrHash(L, 2)));
}

// Linux XP2 RVA 0x2cdb990
int32_t IPlayerManager::lSetProperty(lua_State* L) {
    auto& game = ScriptMapBindings::Get(L).map.world.game;
    const int n = lua_gettop(L);
    if (n < 2) return 0;
    auto* player = game.EditValidPlayer(int(IPlayer::GetPlayerID(L, 1)));
    if (n > 3 || !player) return 0;
    unsigned key;
    const auto result = Utility::SetProperty(L, 2, player->EditDynamicProperties(), &key);
    if (result == Utility::PropertyResult::Updated || result == Utility::PropertyResult::Removed) {
        const Reporting::Event::Type event(0x153e72c2);
        const Reporting::Value id(0xf06a2af2, player->GetID());
        const Reporting::Value property(0xd6fcf3e4, key);
        Reporting::Event::Send(event, id, property);
    }
    return 0;
}

// Linux XP2 RVA 0x2cdba90
int32_t IPlayerManager::lSetDefaultProperty(lua_State* L) {
    auto* manager = ScriptMapBindings::Get(L).playerProperties;
    if (!manager) return luaL_error(L, "No player property manager bound.");
    const int n = lua_gettop(L);
    if (n == 2 || n == 3) {
        unsigned key;
        Utility::SetProperty(L, 2, manager->EditDefaultProperties(), &key);
    }
    return 0;
}

// Linux XP2 RVA 0x2cdbae0
IPlayerManager::IPlayerManager() = default;

// Linux XP2 RVA 0x2cdbb40
int32_t IPlayerManager::lGetWasEverAliveCount(lua_State* L) {
    lua_pushinteger(L, static_cast<int>(GetInstance(L, 1)->GetWasEverAliveCount()));
    return 1;
}

// Linux XP2 RVA 0x2cdbb50
int32_t IPlayerManager::lGetAliveMajorsCount(lua_State* L) {
    lua_pushinteger(L, static_cast<int>(GetInstance(L, 1)->GetAliveMajorsCount()));
    return 1;
}

// Linux XP2 RVA 0x2cdbb60
int32_t IPlayerManager::lGetWasEverAliveMajorsCount(lua_State* L) {
    lua_pushinteger(L, static_cast<int>(GetInstance(L, 1)->GetWasEverAliveMajorsCount()));
    return 1;
}

// Linux XP2 RVA 0x2cdbb70
int32_t IPlayerManager::lGetAliveMinorsCount(lua_State* L) {
    lua_pushinteger(L, static_cast<int>(GetInstance(L, 1)->GetAliveMinorsCount()));
    return 1;
}

// Linux XP2 RVA 0x2cdbb80
int32_t IPlayerManager::lGetAliveBarbariansCount(lua_State* L) {
    lua_pushinteger(L, static_cast<int>(GetInstance(L, 1)->GetAliveBarbariansCount()));
    return 1;
}

// Linux XP2 RVA 0x2cdbc90
const char* IPlayerManager::GetInstanceName() { return "PlayerManager"; }

} // namespace GameCore::Lua
