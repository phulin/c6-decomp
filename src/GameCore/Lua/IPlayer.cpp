#include "Simulation/Score/Player.hpp"
#include "GameCore/AI/Religious.hpp"
#include "GameCore/AI/ValueManager.hpp"
#include "GameCore/City/Instance.hpp"
#include "GameCore/City/Founding.hpp"
#include "GameCore/Lua/IPlayerDistricts.hpp"
#include "GameCore/Game/StartingGrants.hpp"
#include "GameCore/Game/Initialization.hpp"
#include "GameCore/Lua/IPlayerTrade.hpp"
#include "GameCore/Lua/IPlayerResources.hpp"
#include "GameCore/Lua/IPlayerGreatPeoplePoints.hpp"
#include "GameCore/Lua/IPlayerInfluence.hpp"
#include "GameCore/Lua/IPlayerEras.hpp"
#include "GameCore/Lua/IPlayerDiplomacy.hpp"
#include "GameCore/Reporting/Event/Functions.hpp"
#include "GameCore/Lua/IPlayerTechs.hpp"
#include "GameCore/Lua/IPlayerTreasury.hpp"
#include "GameCore/Lua/IPlayerCulture.hpp"
#include "GameCore/Lua/IPlayerReligion.hpp"
#include "GameCore/Map/Route/Builder.hpp"
#include "GameCore/Lua/Utility/Functions.hpp"
#include "GameCore/Lua/ScriptMap.hpp"
#include "GameCore/Lua/IPlayer.hpp"
#include "GameCore/Lua/IPlayerUnits.hpp"
#include "GameCore/Lua/IPlayerCities.hpp"
#include "GameCore/Lua/IPlayerStats.hpp"
#include "GameEffects/Objects/EffectOwners.hpp"
#include "GameCore/Player/Stats.hpp"
#include "GameCore/Player/Stats/Score.hpp"

namespace GameCore::Lua {

namespace {
Player::Stats* playerStats(lua_State* L, Player::Instance& player) {
    if (auto* stats = player.EditStats()) return stats;
    auto& players = ScriptMapBindings::Get(L).map.world.build.game.grants.players;
    const auto it = players.find(player.GetID());
    return it == players.end() ? nullptr : it->second.statistics;
}

Simulation::Score::Player* scenarioScore(lua_State* L, Player::Instance* player) {
    if (!player) return nullptr;
    auto* stats = playerStats(L, *player);
    if (!stats || !stats->score) luaL_error(L, "Missing player score.");
    return stats->score;
}
} // namespace

// Linux XP2 RVA 0x2cd1aa0
void IPlayer::Register(lua_State* L) {
    if (!ms_pkInitializer) ms_pkInitializer = std::make_shared<IPlayer>();
    detail::registerProtected(L, pRegister);
}

// Linux XP2 RVA 0x2cd1b20
int IPlayer::pRegister(lua_State* L) {
    detail::pushGlobalTable(L, "Players");
    for (int id = 0; id < 64; ++id) {
        PushPlayer(L, PlayerTypes(id));
        lua_rawseti(L, -2, id);
    }

    lua_getfield(L, detail::globals, "Teams");
    const bool missing = lua_type(L, -1) == detail::nil;
    lua_settop(L, -2);
    if (!missing) return 0;

    lua_createtable(L, 0, 0);
    lua_pushvalue(L, -1);
    lua_setfield(L, detail::globals, "Teams");
    auto& game = ScriptMapBindings::Get(L).map.world.game;
    for (int id : game.GetWasEverAlive()) {
        const int team = game.GetTeam(id);
        lua_rawgeti(L, -1, team);
        if (lua_type(L, -1) == detail::nil) {
            lua_settop(L, -2);
            lua_createtable(L, 0, 0);
            lua_pushvalue(L, -1);
            lua_rawseti(L, -3, team);
        }
        lua_pushinteger(L, game.GetPlayer(id)->GetID());
        lua_rawseti(L, -2, int(lua_objlen(L, -2)) + 1);
        lua_settop(L, -2);
    }
    return 0;
}

// Linux XP2 RVA 0x2cd1d00
void IPlayer::PushMethods(lua_State* L, int t) {
    GameCore::Lua::detail::setMethod(L, t, "GetID", lGetID);
    GameCore::Lua::detail::setMethod(L, t, "GetComponentID", lGetComponentID);
    GameCore::Lua::detail::setMethod(L, t, "GetTeam", lGetTeam);
    GameCore::Lua::detail::setMethod(L, t, "GetCities", lGetCities);
    GameCore::Lua::detail::setMethod(L, t, "GetDistricts", lGetDistricts);
    GameCore::Lua::detail::setMethod(L, t, "GetUnits", lGetUnits);
    GameCore::Lua::detail::setMethod(L, t, "GetTechs", lGetTechs);
    GameCore::Lua::detail::setMethod(L, t, "GetTrade", lGetTrade);
    GameCore::Lua::detail::setMethod(L, t, "GetStats", lGetStats);
    GameCore::Lua::detail::setMethod(L, t, "GetTreasury", lGetTreasury);
    GameCore::Lua::detail::setMethod(L, t, "GetCulture", lGetCulture);
    GameCore::Lua::detail::setMethod(L, t, "GetDiplomacy", lGetDiplomacy);
    GameCore::Lua::detail::setMethod(L, t, "GetReligion", lGetReligion);
    GameCore::Lua::detail::setMethod(L, t, "GetResources", lGetResources);
    GameCore::Lua::detail::setMethod(L, t, "GetGreatPeoplePoints", lGetGreatPeoplePoints);
    GameCore::Lua::detail::setMethod(L, t, "GetInfluence", lGetInfluence);
    GameCore::Lua::detail::setMethod(L, t, "GetEras", lGetEras);
    GameCore::Lua::detail::setMethod(L, t, "GetAi_Diplomacy", lGetAi_Diplomacy);
    GameCore::Lua::detail::setMethod(L, t, "GetAi_Military", lGetAi_Military);
    GameCore::Lua::detail::setMethod(L, t, "GetAi_Religion", lGetAi_Religion);
    GameCore::Lua::detail::setMethod(L, t, "GetStartingPlot", lGetStartingPlot);
    GameCore::Lua::detail::setMethod(L, t, "SetStartingPlot", lSetStartingPlot);
    GameCore::Lua::detail::setMethod(L, t, "IsInitialized", lIsInitialized);
    GameCore::Lua::detail::setMethod(L, t, "IsHuman", lIsHuman);
    GameCore::Lua::detail::setMethod(L, t, "IsBarbarian", lIsBarbarian);
    GameCore::Lua::detail::setMethod(L, t, "IsTurnActive", lIsTurnActive);
    GameCore::Lua::detail::setMethod(L, t, "IsTurnActiveComplete", lIsTurnActiveComplete);
    GameCore::Lua::detail::setMethod(L, t, "IsAlive", lIsAlive);
    GameCore::Lua::detail::setMethod(L, t, "WasEverAlive", lWasEverAlive);
    GameCore::Lua::detail::setMethod(L, t, "IsMajor", lIsMajor);
    GameCore::Lua::detail::setMethod(L, t, "GetScore", lGetScore);
    GameCore::Lua::detail::setMethod(L, t, "GetEra", lGetEra);
    GameCore::Lua::detail::setMethod(L, t, "GrantYield", lGrantYield);
    GameCore::Lua::detail::setMethod(L, t, "GrantWMDs", lGrantWMDs);
    GameCore::Lua::detail::setMethod(L, t, "GetWMDs", lGetWMDs);
    GameCore::Lua::detail::setMethod(L, t, "GetScoringScenario1", lGetScoringScenario1);
    GameCore::Lua::detail::setMethod(L, t, "GetScoringScenario2", lGetScoringScenario2);
    GameCore::Lua::detail::setMethod(L, t, "GetScoringScenario3", lGetScoringScenario3);
    GameCore::Lua::detail::setMethod(L, t, "ChangeScoringScenario1", lChangeScoringScenario1);
    GameCore::Lua::detail::setMethod(L, t, "ChangeScoringScenario2", lChangeScoringScenario2);
    GameCore::Lua::detail::setMethod(L, t, "ChangeScoringScenario3", lChangeScoringScenario3);
    GameCore::Lua::detail::setMethod(L, t, "SetScoringScenario1", lSetScoringScenario1);
    GameCore::Lua::detail::setMethod(L, t, "SetScoringScenario2", lSetScoringScenario2);
    GameCore::Lua::detail::setMethod(L, t, "SetScoringScenario3", lSetScoringScenario3);
    GameCore::Lua::detail::setMethod(L, t, "GetProperty", lGetProperty);
    GameCore::Lua::detail::setMethod(L, t, "SetProperty", lSetProperty);
    GameCore::Lua::detail::setMethod(L, t, "AttachModifierByID", lAttachModifierByID);
}

// Lua entry for 0x2cd3130
GameCore::Player::Instance* IPlayer::GetPlayerInstance(lua_State* L) {
    auto& host = ScriptMapBindings::Get(L);
    if (!host.map.world.game.IsPlayerManagerInitialized()) return nullptr;
    return host.map.GetPlayerInstance(int(host.PlayerID(GetInstance(L, 1))));
}

// Linux XP2 RVA 0x2cd2530
int32_t IPlayer::lGetID(lua_State* L) {
    const auto* player = GetPlayerInstance(L);
    lua_pushinteger(L, player ? player->GetID() : -1);
    return 1;
}

// Linux XP2 RVA 0x2cd2560
int32_t IPlayer::lGetComponentID(lua_State* L) {
    const auto* player = GetPlayerInstance(L);
    if (!player) return luaL_error(L, "Missing player.");
    ::Lua::Details::Push(L, player->GetComponentID());
    return 1;
}

// Linux XP2 RVA 0x2cd25a0
int32_t IPlayer::lGetTeam(lua_State* L) {
    auto& host = ScriptMapBindings::Get(L);
    const auto* player = GetPlayerInstance(L);
    lua_pushinteger(L, player ? host.map.world.game.GetTeam(player->GetID()) : -1);
    return 1;
}

// Linux XP2 RVA 0x2cd25d0
int32_t IPlayer::lGetCities(lua_State* L) {
    auto* player = GetPlayerInstance(L);
    if (!player) return 0;
    auto* cities = player->EditCities();
    if (!cities) {
        auto& owners = ScriptMapBindings::Get(L).map.world.build.game.players;
        cities = &owners.try_emplace(player->GetID(), player).first->second;
        cities->owner = player;
    }
    IPlayerCities::Push(L, cities);
    return 1;
}

// Linux XP2 RVA 0x2cd2600
int32_t IPlayer::lGetDistricts(lua_State* L) {
    auto* player = GetPlayerInstance(L);
    if (!player) return 0;
    IPlayerDistricts::Push(L, player->EditDistricts());
    return 1;
}

// Linux XP2 RVA 0x2cd2630
int32_t IPlayer::lGetUnits(lua_State* L) {
    auto* player = GetPlayerInstance(L);
    if (!player) return 0;
    auto* units = player->EditUnits();
    if (!units) units = &ScriptMapBindings::Get(L).map.world.build.game.grants.State(player->GetID());
    IPlayerUnits::Push(L, units);
    return 1;
}

// Linux XP2 RVA 0x2cd2660
int32_t IPlayer::lGetTechs(lua_State* L) {
    auto* player = GetPlayerInstance(L);
    if (!player) return 0;
    IPlayerTechs::Push(L, player->EditTechs());
    return 1;
}

// Linux XP2 RVA 0x2cd2690
int32_t IPlayer::lGetTrade(lua_State* L) {
    auto* player = GetPlayerInstance(L);
    if (!player) return 0;
    IPlayerTrade::Push(L, player->EditTrade());
    return 1;
}

// Linux XP2 RVA 0x2cd26c0
int32_t IPlayer::lGetStats(lua_State* L) {
    auto* player = GetPlayerInstance(L);
    if (!player) return 0;
    IPlayerStats::Push(L, playerStats(L, *player));
    return 1;
}

// Linux XP2 RVA 0x2cd26f0
int32_t IPlayer::lGetTreasury(lua_State* L) {
    auto* player = GetPlayerInstance(L);
    if (!player) return 0;
    IPlayerTreasury::Push(L, player->EditTreasury());
    return 1;
}

// Linux XP2 RVA 0x2cd2720
int32_t IPlayer::lGetCulture(lua_State* L) {
    auto* player = GetPlayerInstance(L);
    if (!player) return 0;
    IPlayerCulture::Push(L, player->EditCulture());
    return 1;
}

// Linux XP2 RVA 0x2cd2750
int32_t IPlayer::lGetDiplomacy(lua_State* L) {
    auto* player = GetPlayerInstance(L);
    if (!player) return 0;
    IPlayerDiplomacy::Push(L, player->EditDiplomacy());
    return 1;
}

// Linux XP2 RVA 0x2cd2780
int32_t IPlayer::lGetReligion(lua_State* L) {
    auto* player = GetPlayerInstance(L);
    if (!player) return 0;
    IPlayerReligion::Push(L, player->EditReligion());
    return 1;
}

// Linux XP2 RVA 0x2cd27b0
int32_t IPlayer::lGetResources(lua_State* L) {
    auto* player = GetPlayerInstance(L);
    if (!player) return 0;
    IPlayerResources::Push(L, player->EditResources());
    return 1;
}

// Linux XP2 RVA 0x2cd27e0
int32_t IPlayer::lGetGreatPeoplePoints(lua_State* L) {
    auto* player = GetPlayerInstance(L);
    if (!player) return 0;
    IPlayerGreatPeoplePoints::Push(L, player->EditGreatPeoplePoints());
    return 1;
}

// Linux XP2 RVA 0x2cd2810
int32_t IPlayer::lGetInfluence(lua_State* L) {
    auto* player = GetPlayerInstance(L);
    if (!player) return 0;
    IPlayerInfluence::Push(L, player->EditInfluence());
    return 1;
}

// Linux XP2 RVA 0x2cd2840
int32_t IPlayer::lGetEras(lua_State* L) {
    auto* player = GetPlayerInstance(L);
    if (!player) return 0;
    IPlayerEras::Push(L, player->EditEras());
    return 1;
}

// XP2 pending 0x2cd2870
int32_t IPlayer::lGetAi_Diplomacy(lua_State * L) {
    /* XP2 assembly
    0x2cd2870: push   rbx
    0x2cd2871: mov    rbx,rdi
    0x2cd2874: call   1ea63c0 <GameCore::Lua::IPlayer::GetPlayerInstance(lua_State*)@plt>
    0x2cd2879: test   rax,rax
    0x2cd287c: je     2cd2898
    0x2cd287e: mov    rdi,rax
    0x2cd2881: call   1e2c620 <GameCore::Player::Instance::GetDiplomaticAI()@plt>
    0x2cd2886: mov    rdi,rbx
    0x2cd2889: mov    rsi,rax
    0x2cd288c: call   1e75580 <GameCore::Lua::ScopedInstance<GameCore::Lua::IAiDiplomacy, GameCore::AI::Diplomatic>::Push(lua_State*, GameCore::AI::Diplomatic*)@plt>
    0x2cd2891: mov    eax,0x1
    0x2cd2896: pop    rbx
    0x2cd2897: ret
    0x2cd2898: xor    eax,eax
    0x2cd289a: pop    rbx
    0x2cd289b: ret
    */
    xp2::unimplemented(0x2cd2870);
}

// XP2 pending 0x2cd28a0
int32_t IPlayer::lGetAi_Military(lua_State * L) {
    /* XP2 assembly
    0x2cd28a0: push   rbx
    0x2cd28a1: mov    rbx,rdi
    0x2cd28a4: call   1ea63c0 <GameCore::Lua::IPlayer::GetPlayerInstance(lua_State*)@plt>
    0x2cd28a9: test   rax,rax
    0x2cd28ac: je     2cd28c8
    0x2cd28ae: mov    rdi,rax
    0x2cd28b1: call   1e126b0 <GameCore::Player::Instance::GetMilitaryAI()@plt>
    0x2cd28b6: mov    rdi,rbx
    0x2cd28b9: mov    rsi,rax
    0x2cd28bc: call   1ecb8d0 <GameCore::Lua::ScopedInstance<GameCore::Lua::IAiMilitary, GameCore::AI::Military>::Push(lua_State*, GameCore::AI::Military*)@plt>
    0x2cd28c1: mov    eax,0x1
    0x2cd28c6: pop    rbx
    0x2cd28c7: ret
    0x2cd28c8: xor    eax,eax
    0x2cd28ca: pop    rbx
    0x2cd28cb: ret
    */
    xp2::unimplemented(0x2cd28a0);
}

// XP2 pending 0x2cd28d0
int32_t IPlayer::lGetAi_Religion(lua_State * L) {
    /* XP2 assembly
    0x2cd28d0: push   rbx
    0x2cd28d1: mov    rbx,rdi
    0x2cd28d4: call   1ea63c0 <GameCore::Lua::IPlayer::GetPlayerInstance(lua_State*)@plt>
    0x2cd28d9: test   rax,rax
    0x2cd28dc: je     2cd28f8
    0x2cd28de: mov    rdi,rax
    0x2cd28e1: call   1e21140 <GameCore::Player::Instance::GetReligiousAI()@plt>
    0x2cd28e6: mov    rdi,rbx
    0x2cd28e9: mov    rsi,rax
    0x2cd28ec: call   1f32c20 <GameCore::Lua::ScopedInstance<GameCore::Lua::IAiReligious, GameCore::AI::Religious>::Push(lua_State*, GameCore::AI::Religious*)@plt>
    0x2cd28f1: mov    eax,0x1
    0x2cd28f6: pop    rbx
    0x2cd28f7: ret
    0x2cd28f8: xor    eax,eax
    0x2cd28fa: pop    rbx
    0x2cd28fb: ret
    */
    xp2::unimplemented(0x2cd28d0);
}

// Linux XP2 RVA 0x2cd29d0
int32_t IPlayer::lIsInitialized(lua_State* L) {
    const auto* player = GetPlayerInstance(L);
    lua_pushboolean(L, player && player->IsInitialized());
    return 1;
}

// Linux XP2 RVA 0x2cd2a00
int32_t IPlayer::lIsHuman(lua_State* L) {
    const auto* player = GetPlayerInstance(L);
    lua_pushboolean(L, player && ScriptMapBindings::Get(L).map.world.game.IsHuman(player->GetID()));
    return 1;
}

// Linux XP2 RVA 0x2cd2a30
int32_t IPlayer::lIsBarbarian(lua_State* L) {
    const auto* player = GetPlayerInstance(L);
    lua_pushboolean(L, player && ScriptMapBindings::Get(L).map.world.game.IsBarbarian(player->GetID()));
    return 1;
}

// Linux XP2 RVA 0x2cd2a60
int32_t IPlayer::lIsTurnActive(lua_State* L) {
    const auto* player = GetPlayerInstance(L);
    lua_pushboolean(L, player && ScriptMapBindings::Get(L).map.world.game.turn_state(player->GetID()).IsTurnActive());
    return 1;
}

// Linux XP2 RVA 0x2cd2a90
int32_t IPlayer::lIsTurnActiveComplete(lua_State* L) {
    const auto* player = GetPlayerInstance(L);
    lua_pushboolean(L, player && ScriptMapBindings::Get(L).map.world.game.turn_state(player->GetID()).IsTurnActiveComplete());
    return 1;
}

// Linux XP2 RVA 0x2cd2ac0
int32_t IPlayer::lIsAlive(lua_State* L) {
    const auto* player = GetPlayerInstance(L);
    lua_pushboolean(L, player && ScriptMapBindings::Get(L).map.world.game.turn_state(player->GetID()).IsAlive());
    return 1;
}

// Linux XP2 RVA 0x2cd2af0
int32_t IPlayer::lWasEverAlive(lua_State* L) {
    const auto* player = GetPlayerInstance(L);
    lua_pushboolean(L, player && player->WasEverAlive());
    return 1;
}

// Linux XP2 RVA 0x2cd2b20
int32_t IPlayer::lIsMajor(lua_State* L) {
    const auto* player = GetPlayerInstance(L);
    lua_pushboolean(L, player && ScriptMapBindings::Get(L).map.world.game.IsMajor(player->GetID()));
    return 1;
}

// Linux XP2 RVA 0x2cd2b50
int32_t IPlayer::lGetScore(lua_State* L) {
    auto* player = GetPlayerInstance(L);
    int score = 0;
    if (player) {
        const auto* scoring = player->EditScoring();
        if (!scoring) return luaL_error(L, "Missing player scoring component.");
        score = scoring->GetScore(ScriptMapBindings::Get(L).map.world.game.processor.turn);
    }
    lua_pushinteger(L, score);
    return 1;
}

// Linux XP2 RVA 0x2cd2b80
int32_t IPlayer::lGetEra(lua_State* L) {
    const auto* player = GetPlayerInstance(L);
    lua_pushinteger(L, player ? player->GetEra() : -1);
    return 1;
}

// Linux XP2 RVA 0x2cd2bb0
int32_t IPlayer::lGrantYield(lua_State* L) {
    auto* player = GetPlayerInstance(L);
    const int yield = int(lua_tointeger(L, 2));
    const int amount = int(lua_tointeger(L, 3));
    if (yield == -1 || !player) return 0;
    auto& build = ScriptMapBindings::Get(L).map.world.build;
    auto& grants = build.game.grants;
    if (!grants.players.contains(player->GetID()))
        return luaL_error(L, "Player has no grant state.");
    grants.GrantYield(player->GetID(), yield, int(unsigned(amount) << 8), build.yields.defs.types);
    return 0;
}

// XP2 pending 0x2cd2c10
int32_t IPlayer::lGrantWMDs(lua_State * L) {
    /* XP2 assembly
    0x2cd2c10: push   rbp
    0x2cd2c11: push   r14
    0x2cd2c13: push   rbx
    0x2cd2c14: mov    rbx,rdi
    0x2cd2c17: call   1ea63c0 <GameCore::Lua::IPlayer::GetPlayerInstance(lua_State*)@plt>
    0x2cd2c1c: mov    r14,rax
    0x2cd2c1f: mov    esi,0x2
    0x2cd2c24: mov    rdi,rbx
    0x2cd2c27: call   1edda40 <lua_tointeger(lua_State*, int)@plt>
    0x2cd2c2c: mov    ebp,eax
    0x2cd2c2e: mov    esi,0x3
    0x2cd2c33: mov    rdi,rbx
    0x2cd2c36: call   1edda40 <lua_tointeger(lua_State*, int)@plt>
    0x2cd2c3b: mov    ebx,eax
    0x2cd2c3d: cmp    ebp,0xffffffff
    0x2cd2c40: je     2cd2c56
    0x2cd2c42: mov    rdi,r14
    0x2cd2c45: call   1fa30d0 <GameCore::Player::Instance::EditWMDs()@plt>
    0x2cd2c4a: mov    rdi,rax
    0x2cd2c4d: mov    esi,ebp
    0x2cd2c4f: mov    edx,ebx
    0x2cd2c51: call   1ea5300 <GameCore::Player::WMDs::ChangeWeaponCount(GameCore::WMDTypes, int)@plt>
    0x2cd2c56: xor    eax,eax
    0x2cd2c58: pop    rbx
    0x2cd2c59: pop    r14
    0x2cd2c5b: pop    rbp
    0x2cd2c5c: ret
    */
    xp2::unimplemented(0x2cd2c10);
}

// XP2 pending 0x2cd2c60
int32_t IPlayer::lGetWMDs(lua_State * L) {
    /* XP2 assembly
    0x2cd2c60: push   rbx
    0x2cd2c61: mov    rbx,rdi
    0x2cd2c64: call   1ea63c0 <GameCore::Lua::IPlayer::GetPlayerInstance(lua_State*)@plt>
    0x2cd2c69: test   rax,rax
    0x2cd2c6c: je     2cd2c88
    0x2cd2c6e: mov    rdi,rax
    0x2cd2c71: call   1fa30d0 <GameCore::Player::Instance::EditWMDs()@plt>
    0x2cd2c76: mov    rdi,rbx
    0x2cd2c79: mov    rsi,rax
    0x2cd2c7c: call   1e16a10 <GameCore::Lua::ScopedInstance<GameCore::Lua::IPlayerWMDs, GameCore::Player::WMDs>::Push(lua_State*, GameCore::Player::WMDs*)@plt>
    0x2cd2c81: mov    eax,0x1
    0x2cd2c86: pop    rbx
    0x2cd2c87: ret
    0x2cd2c88: xor    eax,eax
    0x2cd2c8a: pop    rbx
    0x2cd2c8b: ret
    */
    xp2::unimplemented(0x2cd2c60);
}

// Linux XP2 RVA 0x2cd2c90
int32_t IPlayer::lGetScoringScenario1(lua_State* L) {
    const auto* score = scenarioScore(L, GetPlayerInstance(L));
    lua_pushinteger(L, score ? score->GetScoringScenario1() : 0);
    return 1;
}

// Linux XP2 RVA 0x2cd2cc0
int32_t IPlayer::lGetScoringScenario2(lua_State* L) {
    const auto* score = scenarioScore(L, GetPlayerInstance(L));
    lua_pushinteger(L, score ? score->GetScoringScenario2() : 0);
    return 1;
}

// Linux XP2 RVA 0x2cd2cf0
int32_t IPlayer::lGetScoringScenario3(lua_State* L) {
    const auto* score = scenarioScore(L, GetPlayerInstance(L));
    lua_pushinteger(L, score ? score->GetScoringScenario3() : 0);
    return 1;
}

// Linux XP2 RVA 0x2cd2d20
int32_t IPlayer::lChangeScoringScenario1(lua_State* L) {
    auto* score = scenarioScore(L, GetPlayerInstance(L));
    const int delta = luaL_optinteger(L, 2, 0);
    if (!score) return luaL_error(L, "Missing player.");
    score->ChangeScoringScenario1(delta);
    return 1;
}

// Linux XP2 RVA 0x2cd2d60
int32_t IPlayer::lChangeScoringScenario2(lua_State* L) {
    auto* score = scenarioScore(L, GetPlayerInstance(L));
    const int delta = luaL_optinteger(L, 2, 0);
    if (!score) return luaL_error(L, "Missing player.");
    score->ChangeScoringScenario2(delta);
    return 1;
}

// Linux XP2 RVA 0x2cd2da0
int32_t IPlayer::lChangeScoringScenario3(lua_State* L) {
    auto* score = scenarioScore(L, GetPlayerInstance(L));
    const int delta = luaL_optinteger(L, 2, 0);
    if (!score) return luaL_error(L, "Missing player.");
    score->ChangeScoringScenario3(delta);
    return 1;
}

// Linux XP2 RVA 0x2cd2de0
int32_t IPlayer::lSetScoringScenario1(lua_State* L) {
    if (auto* score = scenarioScore(L, GetPlayerInstance(L))) {
        const uint32_t value = luaL_optinteger(L, 2, 0);
        score->ChangeScoringScenario1(int32_t(value - score->GetScoringScenario1()));
    }
    return 1;
}

// Linux XP2 RVA 0x2cd2e30
int32_t IPlayer::lSetScoringScenario2(lua_State* L) {
    if (auto* score = scenarioScore(L, GetPlayerInstance(L))) {
        const uint32_t value = luaL_optinteger(L, 2, 0);
        score->ChangeScoringScenario2(int32_t(value - score->GetScoringScenario2()));
    }
    return 1;
}

// Linux XP2 RVA 0x2cd2e80
int32_t IPlayer::lSetScoringScenario3(lua_State* L) {
    if (auto* score = scenarioScore(L, GetPlayerInstance(L))) {
        const uint32_t value = luaL_optinteger(L, 2, 0);
        score->ChangeScoringScenario3(int32_t(value - score->GetScoringScenario3()));
    }
    return 1;
}

// Linux XP2 RVA 0x2cd2ed0
int32_t IPlayer::lGetProperty(lua_State* L) {
    const auto* owner = GetPlayerInstance(L);
    if (!owner) return 0;
    return Utility::GetProperty(L, 2, owner->GetDynamicProperties());
}

// Linux XP2 RVA 0x2cd2f00
int32_t IPlayer::lSetProperty(lua_State* L) {
    auto* owner = GetPlayerInstance(L);
    if (!owner) return 0;
    unsigned key;
    const auto result = Utility::SetProperty(L, 2, owner->EditDynamicProperties(), &key);
    if (result == Utility::PropertyResult::Updated || result == Utility::PropertyResult::Removed) {
        const Reporting::Event::Type event(0x153e72c2);
        const Reporting::Value id(0xf06a2af2, owner->GetID());
        const Reporting::Value property(0xd6fcf3e4, key);
        Reporting::Event::Send(event, id, property);
    }
    return 0;
}

// Linux XP2 RVA 0x2cd2fd0
int32_t IPlayer::lAttachModifierByID(lua_State* L) {
    if (const auto* player = GetPlayerInstance(L)) {
        const auto* name = lua_tolstring(L, 2, nullptr);
        if (!name) return luaL_error(L, "Missing modifier ID.");
        auto& host = ScriptMapBindings::Get(L);
        if (auto* system = host.map.world.game.GetGameEffects()) {
            if (!host.objects) return luaL_error(L, "Missing modifier object cache.");
            auto owner = host.objects->MakeObject(player);
            auto result = system->AttachModifier(owner, name, true);
            if (result.code == 0) {
                lua_pushinteger(L, result.modifier->GetInstanceId());
                return 1;
            }
        }
    }
    lua_pushinteger(L, -1);
    return 1;
}

// Linux XP2 RVA 0x2cd3110
void IPlayer::PushPlayer(lua_State* L, GameCore::PlayerTypes ePlayer) {
    Push(L, &GetPlayerReference(L, ePlayer));
}

// Linux XP2 RVA 0x2cd3190
const GameCore::Player::Instance * IPlayer::GetPlayerInstance(lua_State* L, int iIndex) {
    auto& game = ScriptMapBindings::Get(L).map.world.game;
    if (!game.IsPlayerManagerInitialized()) return nullptr;
    return game.EditValidPlayer(int(GetPlayerID(L, iIndex)));
}

// Linux XP2 RVA 0x2cd3220
GameCore::PlayerTypes IPlayer::GetPlayerID(lua_State* L, int iIndex) {
    if (CheckScopedInstanceType(L, iIndex, GetTypeName()))
        return ScriptMapBindings::Get(L).PlayerID(GetInstance(L, iIndex));
    return PlayerTypes(lua_isnumber(L, iIndex) ? int(lua_tointeger(L, iIndex)) : -1);
}

// Linux XP2 RVA 0x2cd3280
GameCore::Lua::PlayerReference & IPlayer::GetPlayerReference(lua_State* L, GameCore::PlayerTypes ePlayer) {
    static PlayerReference observer{PlayerTypes(1000)};
    if (int(ePlayer) == 1000) return observer;
    auto& host = ScriptMapBindings::Get(L);
    auto& reference = host.players.at(int(ePlayer));
    reference.m_id = PlayerTypes(host.map.world.game.GetPlayerToID()[int(ePlayer)]);
    return reference;
}

// Linux XP2 RVA 0x2cd32b0
IPlayer::IPlayer() = default;

// Linux XP2 RVA 0x2cd1cf0
void IPlayer::HandleMissingInstance(lua_State* L) { DefaultHandleMissingInstance(L); }

// Linux XP2 RVA 0x2cd33b0
const char* IPlayer::GetTypeName() { return "Player"; }

} // namespace GameCore::Lua
