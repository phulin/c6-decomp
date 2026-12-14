#include "GameCore/Reporting/Event/functions.hpp"
#include "GameCore/Lua/IPlayerTechs.hpp"
#include "GameCore/Lua/IPlayerTreasury.hpp"
#include "GameCore/Lua/IPlayerCulture.hpp"
#include "GameCore/Lua/IPlayerReligion.hpp"
#include "c6/builder/builder_operations.hpp"
#include "GameCore/Lua/Utility/functions.hpp"
#include "GameCore/Lua/ScriptMap.hpp"
#include "GameCore/Lua/IPlayer.hpp"
#include "GameCore/Lua/IPlayerUnits.hpp"
#include "GameCore/Lua/IPlayerCities.hpp"
#include "GameCore/Lua/IPlayerStats.hpp"
#include "c6/modifiers/events/effect_owners.hpp"
#include "c6/stats/stats.hpp"
#include "c6/score/score.hpp"

namespace GameCore::Lua {

namespace {
Player::Stats* playerStats(lua_State* L, Player::Instance& player) {
    if (auto* stats = player.EditStats()) return stats;
    auto& players = ScriptMapBindings::Get(L).map.world.build.game.grants.players;
    const auto it = players.find(player.GetID());
    return it == players.end() ? nullptr : it->second.statistics;
}

c6::score::Player* scenarioScore(lua_State* L, Player::Instance* player) {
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

// XP2 pending 0x2cd2560
int32_t IPlayer::lGetComponentID(lua_State * L) {
    /* XP2 assembly
    0x2cd2560: push   r14
    0x2cd2562: push   rbx
    0x2cd2563: push   rax
    0x2cd2564: mov    rbx,rdi
    0x2cd2567: call   1ea63c0 <GameCore::Lua::IPlayer::GetPlayerInstance(lua_State*)@plt>
    0x2cd256c: mov    r14,rsp
    0x2cd256f: mov    rdi,r14
    0x2cd2572: mov    rsi,rax
    0x2cd2575: call   1fb77f0 <GameCore::Player::Instance::GetComponentID() const@plt>
    0x2cd257a: mov    rdi,rbx
    0x2cd257d: mov    rsi,r14
    0x2cd2580: call   1e220b0 <Lua::Details::Push(lua_State*, GameCore::Player::ComponentID const&)@plt>
    0x2cd2585: mov    eax,0x1
    0x2cd258a: add    rsp,0x8
    0x2cd258e: pop    rbx
    0x2cd258f: pop    r14
    0x2cd2591: ret
    */
    xp2::unimplemented(0x2cd2560);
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

// XP2 pending 0x2cd2600
int32_t IPlayer::lGetDistricts(lua_State * L) {
    /* XP2 assembly
    0x2cd2600: push   rbx
    0x2cd2601: mov    rbx,rdi
    0x2cd2604: call   1ea63c0 <GameCore::Lua::IPlayer::GetPlayerInstance(lua_State*)@plt>
    0x2cd2609: test   rax,rax
    0x2cd260c: je     2cd2628
    0x2cd260e: mov    rdi,rax
    0x2cd2611: call   1f4cde0 <GameCore::Player::Instance::EditDistricts()@plt>
    0x2cd2616: mov    rdi,rbx
    0x2cd2619: mov    rsi,rax
    0x2cd261c: call   1f13560 <GameCore::Lua::ScopedVirtualInstance<GameCore::Lua::IPlayerDistricts, GameCore::Player::Districts>::Push(lua_State*, GameCore::Player::Districts*)@plt>
    0x2cd2621: mov    eax,0x1
    0x2cd2626: pop    rbx
    0x2cd2627: ret
    0x2cd2628: xor    eax,eax
    0x2cd262a: pop    rbx
    0x2cd262b: ret
    */
    xp2::unimplemented(0x2cd2600);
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

// XP2 pending 0x2cd2690
int32_t IPlayer::lGetTrade(lua_State * L) {
    /* XP2 assembly
    0x2cd2690: push   rbx
    0x2cd2691: mov    rbx,rdi
    0x2cd2694: call   1ea63c0 <GameCore::Lua::IPlayer::GetPlayerInstance(lua_State*)@plt>
    0x2cd2699: test   rax,rax
    0x2cd269c: je     2cd26b8
    0x2cd269e: mov    rdi,rax
    0x2cd26a1: call   1e6dc60 <GameCore::Player::Instance::EditTrade()@plt>
    0x2cd26a6: mov    rdi,rbx
    0x2cd26a9: mov    rsi,rax
    0x2cd26ac: call   1ef7400 <GameCore::Lua::ScopedVirtualInstance<GameCore::Lua::IPlayerTrade, GameCore::Player::Trade>::Push(lua_State*, GameCore::Player::Trade*)@plt>
    0x2cd26b1: mov    eax,0x1
    0x2cd26b6: pop    rbx
    0x2cd26b7: ret
    0x2cd26b8: xor    eax,eax
    0x2cd26ba: pop    rbx
    0x2cd26bb: ret
    */
    xp2::unimplemented(0x2cd2690);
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

// XP2 pending 0x2cd2750
int32_t IPlayer::lGetDiplomacy(lua_State * L) {
    /* XP2 assembly
    0x2cd2750: push   rbx
    0x2cd2751: mov    rbx,rdi
    0x2cd2754: call   1ea63c0 <GameCore::Lua::IPlayer::GetPlayerInstance(lua_State*)@plt>
    0x2cd2759: test   rax,rax
    0x2cd275c: je     2cd2778
    0x2cd275e: mov    rdi,rax
    0x2cd2761: call   1e9d610 <GameCore::Player::Instance::EditDiplomacy()@plt>
    0x2cd2766: mov    rdi,rbx
    0x2cd2769: mov    rsi,rax
    0x2cd276c: call   1e49350 <GameCore::Lua::ScopedVirtualInstance<GameCore::Lua::IPlayerDiplomacy, GameCore::Player::Diplomacy>::Push(lua_State*, GameCore::Player::Diplomacy*)@plt>
    0x2cd2771: mov    eax,0x1
    0x2cd2776: pop    rbx
    0x2cd2777: ret
    0x2cd2778: xor    eax,eax
    0x2cd277a: pop    rbx
    0x2cd277b: ret
    */
    xp2::unimplemented(0x2cd2750);
}

// Linux XP2 RVA 0x2cd2780
int32_t IPlayer::lGetReligion(lua_State* L) {
    auto* player = GetPlayerInstance(L);
    if (!player) return 0;
    IPlayerReligion::Push(L, player->EditReligion());
    return 1;
}

// XP2 pending 0x2cd27b0
int32_t IPlayer::lGetResources(lua_State * L) {
    /* XP2 assembly
    0x2cd27b0: push   rbx
    0x2cd27b1: mov    rbx,rdi
    0x2cd27b4: call   1ea63c0 <GameCore::Lua::IPlayer::GetPlayerInstance(lua_State*)@plt>
    0x2cd27b9: test   rax,rax
    0x2cd27bc: je     2cd27d8
    0x2cd27be: mov    rdi,rax
    0x2cd27c1: call   1ea0340 <GameCore::Player::Instance::EditResources()@plt>
    0x2cd27c6: mov    rdi,rbx
    0x2cd27c9: mov    rsi,rax
    0x2cd27cc: call   1ecd460 <GameCore::Lua::ScopedVirtualInstance<GameCore::Lua::IPlayerResources, GameCore::Player::Resources>::Push(lua_State*, GameCore::Player::Resources*)@plt>
    0x2cd27d1: mov    eax,0x1
    0x2cd27d6: pop    rbx
    0x2cd27d7: ret
    0x2cd27d8: xor    eax,eax
    0x2cd27da: pop    rbx
    0x2cd27db: ret
    */
    xp2::unimplemented(0x2cd27b0);
}

// XP2 pending 0x2cd27e0
int32_t IPlayer::lGetGreatPeoplePoints(lua_State * L) {
    /* XP2 assembly
    0x2cd27e0: push   rbx
    0x2cd27e1: mov    rbx,rdi
    0x2cd27e4: call   1ea63c0 <GameCore::Lua::IPlayer::GetPlayerInstance(lua_State*)@plt>
    0x2cd27e9: test   rax,rax
    0x2cd27ec: je     2cd2808
    0x2cd27ee: mov    rdi,rax
    0x2cd27f1: call   1fb7c30 <GameCore::Player::Instance::EditGreatPeoplePoints()@plt>
    0x2cd27f6: mov    rdi,rbx
    0x2cd27f9: mov    rsi,rax
    0x2cd27fc: call   1fa9080 <GameCore::Lua::ScopedInstance<GameCore::Lua::IPlayerGreatPeoplePoints, GameCore::Player::GreatPeoplePoints>::Push(lua_State*, GameCore::Player::GreatPeoplePoints*)@plt>
    0x2cd2801: mov    eax,0x1
    0x2cd2806: pop    rbx
    0x2cd2807: ret
    0x2cd2808: xor    eax,eax
    0x2cd280a: pop    rbx
    0x2cd280b: ret
    */
    xp2::unimplemented(0x2cd27e0);
}

// XP2 pending 0x2cd2810
int32_t IPlayer::lGetInfluence(lua_State * L) {
    /* XP2 assembly
    0x2cd2810: push   rbx
    0x2cd2811: mov    rbx,rdi
    0x2cd2814: call   1ea63c0 <GameCore::Lua::IPlayer::GetPlayerInstance(lua_State*)@plt>
    0x2cd2819: test   rax,rax
    0x2cd281c: je     2cd2838
    0x2cd281e: mov    rdi,rax
    0x2cd2821: call   1fb6a90 <GameCore::Player::Instance::EditInfluence()@plt>
    0x2cd2826: mov    rdi,rbx
    0x2cd2829: mov    rsi,rax
    0x2cd282c: call   1efc2a0 <GameCore::Lua::ScopedInstance<GameCore::Lua::IPlayerInfluence, GameCore::Player::Influence>::Push(lua_State*, GameCore::Player::Influence*)@plt>
    0x2cd2831: mov    eax,0x1
    0x2cd2836: pop    rbx
    0x2cd2837: ret
    0x2cd2838: xor    eax,eax
    0x2cd283a: pop    rbx
    0x2cd283b: ret
    */
    xp2::unimplemented(0x2cd2810);
}

// XP2 pending 0x2cd2840
int32_t IPlayer::lGetEras(lua_State * L) {
    /* XP2 assembly
    0x2cd2840: push   rbx
    0x2cd2841: mov    rbx,rdi
    0x2cd2844: call   1ea63c0 <GameCore::Lua::IPlayer::GetPlayerInstance(lua_State*)@plt>
    0x2cd2849: test   rax,rax
    0x2cd284c: je     2cd2868
    0x2cd284e: mov    rdi,rax
    0x2cd2851: call   1f2e470 <GameCore::Player::Instance::EditEras()@plt>
    0x2cd2856: mov    rdi,rbx
    0x2cd2859: mov    rsi,rax
    0x2cd285c: call   1f84520 <GameCore::Lua::ScopedInstance<GameCore::Lua::IPlayerEras, GameCore::Player::Eras>::Push(lua_State*, GameCore::Player::Eras*)@plt>
    0x2cd2861: mov    eax,0x1
    0x2cd2866: pop    rbx
    0x2cd2867: ret
    0x2cd2868: xor    eax,eax
    0x2cd286a: pop    rbx
    0x2cd286b: ret
    */
    xp2::unimplemented(0x2cd2840);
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

// XP2 pending 0x2cd29d0
int32_t IPlayer::lIsInitialized(lua_State * L) {
    /* XP2 assembly
    0x2cd29d0: push   rbx
    0x2cd29d1: mov    rbx,rdi
    0x2cd29d4: call   1ea63c0 <GameCore::Lua::IPlayer::GetPlayerInstance(lua_State*)@plt>
    0x2cd29d9: test   rax,rax
    0x2cd29dc: je     2cd29eb
    0x2cd29de: mov    rdi,rax
    0x2cd29e1: call   1e220a0 <GameCore::Player::Instance::IsInitialized() const@plt>
    0x2cd29e6: movzx  esi,al
    0x2cd29e9: jmp    2cd29ed
    0x2cd29eb: xor    esi,esi
    0x2cd29ed: mov    rdi,rbx
    0x2cd29f0: call   1f79bd0 <lua_pushboolean(lua_State*, int)@plt>
    0x2cd29f5: mov    eax,0x1
    0x2cd29fa: pop    rbx
    0x2cd29fb: ret
    */
    xp2::unimplemented(0x2cd29d0);
}

// XP2 pending 0x2cd2a00
int32_t IPlayer::lIsHuman(lua_State * L) {
    /* XP2 assembly
    0x2cd2a00: push   rbx
    0x2cd2a01: mov    rbx,rdi
    0x2cd2a04: call   1ea63c0 <GameCore::Lua::IPlayer::GetPlayerInstance(lua_State*)@plt>
    0x2cd2a09: test   rax,rax
    0x2cd2a0c: je     2cd2a1b
    0x2cd2a0e: mov    rdi,rax
    0x2cd2a11: call   1e87800 <GameCore::Player::Instance::IsHuman() const@plt>
    0x2cd2a16: movzx  esi,al
    0x2cd2a19: jmp    2cd2a1d
    0x2cd2a1b: xor    esi,esi
    0x2cd2a1d: mov    rdi,rbx
    0x2cd2a20: call   1f79bd0 <lua_pushboolean(lua_State*, int)@plt>
    0x2cd2a25: mov    eax,0x1
    0x2cd2a2a: pop    rbx
    0x2cd2a2b: ret
    */
    xp2::unimplemented(0x2cd2a00);
}

// XP2 pending 0x2cd2a30
int32_t IPlayer::lIsBarbarian(lua_State * L) {
    /* XP2 assembly
    0x2cd2a30: push   rbx
    0x2cd2a31: mov    rbx,rdi
    0x2cd2a34: call   1ea63c0 <GameCore::Lua::IPlayer::GetPlayerInstance(lua_State*)@plt>
    0x2cd2a39: test   rax,rax
    0x2cd2a3c: je     2cd2a4b
    0x2cd2a3e: mov    rdi,rax
    0x2cd2a41: call   1f6ea20 <GameCore::Player::Instance::IsBarbarian() const@plt>
    0x2cd2a46: movzx  esi,al
    0x2cd2a49: jmp    2cd2a4d
    0x2cd2a4b: xor    esi,esi
    0x2cd2a4d: mov    rdi,rbx
    0x2cd2a50: call   1f79bd0 <lua_pushboolean(lua_State*, int)@plt>
    0x2cd2a55: mov    eax,0x1
    0x2cd2a5a: pop    rbx
    0x2cd2a5b: ret
    */
    xp2::unimplemented(0x2cd2a30);
}

// XP2 pending 0x2cd2a60
int32_t IPlayer::lIsTurnActive(lua_State * L) {
    /* XP2 assembly
    0x2cd2a60: push   rbx
    0x2cd2a61: mov    rbx,rdi
    0x2cd2a64: call   1ea63c0 <GameCore::Lua::IPlayer::GetPlayerInstance(lua_State*)@plt>
    0x2cd2a69: test   rax,rax
    0x2cd2a6c: je     2cd2a7b
    0x2cd2a6e: mov    rdi,rax
    0x2cd2a71: call   1e317a0 <GameCore::Player::Instance::IsTurnActive() const@plt>
    0x2cd2a76: movzx  esi,al
    0x2cd2a79: jmp    2cd2a7d
    0x2cd2a7b: xor    esi,esi
    0x2cd2a7d: mov    rdi,rbx
    0x2cd2a80: call   1f79bd0 <lua_pushboolean(lua_State*, int)@plt>
    0x2cd2a85: mov    eax,0x1
    0x2cd2a8a: pop    rbx
    0x2cd2a8b: ret
    */
    xp2::unimplemented(0x2cd2a60);
}

// XP2 pending 0x2cd2a90
int32_t IPlayer::lIsTurnActiveComplete(lua_State * L) {
    /* XP2 assembly
    0x2cd2a90: push   rbx
    0x2cd2a91: mov    rbx,rdi
    0x2cd2a94: call   1ea63c0 <GameCore::Lua::IPlayer::GetPlayerInstance(lua_State*)@plt>
    0x2cd2a99: test   rax,rax
    0x2cd2a9c: je     2cd2aab
    0x2cd2a9e: mov    rdi,rax
    0x2cd2aa1: call   1e8b030 <GameCore::Player::Instance::IsTurnActiveComplete() const@plt>
    0x2cd2aa6: movzx  esi,al
    0x2cd2aa9: jmp    2cd2aad
    0x2cd2aab: xor    esi,esi
    0x2cd2aad: mov    rdi,rbx
    0x2cd2ab0: call   1f79bd0 <lua_pushboolean(lua_State*, int)@plt>
    0x2cd2ab5: mov    eax,0x1
    0x2cd2aba: pop    rbx
    0x2cd2abb: ret
    */
    xp2::unimplemented(0x2cd2a90);
}

// XP2 pending 0x2cd2ac0
int32_t IPlayer::lIsAlive(lua_State * L) {
    /* XP2 assembly
    0x2cd2ac0: push   rbx
    0x2cd2ac1: mov    rbx,rdi
    0x2cd2ac4: call   1ea63c0 <GameCore::Lua::IPlayer::GetPlayerInstance(lua_State*)@plt>
    0x2cd2ac9: test   rax,rax
    0x2cd2acc: je     2cd2adb
    0x2cd2ace: mov    rdi,rax
    0x2cd2ad1: call   1fb6350 <GameCore::Player::Instance::IsAlive() const@plt>
    0x2cd2ad6: movzx  esi,al
    0x2cd2ad9: jmp    2cd2add
    0x2cd2adb: xor    esi,esi
    0x2cd2add: mov    rdi,rbx
    0x2cd2ae0: call   1f79bd0 <lua_pushboolean(lua_State*, int)@plt>
    0x2cd2ae5: mov    eax,0x1
    0x2cd2aea: pop    rbx
    0x2cd2aeb: ret
    */
    xp2::unimplemented(0x2cd2ac0);
}

// XP2 pending 0x2cd2af0
int32_t IPlayer::lWasEverAlive(lua_State * L) {
    /* XP2 assembly
    0x2cd2af0: push   rbx
    0x2cd2af1: mov    rbx,rdi
    0x2cd2af4: call   1ea63c0 <GameCore::Lua::IPlayer::GetPlayerInstance(lua_State*)@plt>
    0x2cd2af9: test   rax,rax
    0x2cd2afc: je     2cd2b0b
    0x2cd2afe: mov    rdi,rax
    0x2cd2b01: call   1e29dc0 <GameCore::Player::Instance::WasEverAlive() const@plt>
    0x2cd2b06: movzx  esi,al
    0x2cd2b09: jmp    2cd2b0d
    0x2cd2b0b: xor    esi,esi
    0x2cd2b0d: mov    rdi,rbx
    0x2cd2b10: call   1f79bd0 <lua_pushboolean(lua_State*, int)@plt>
    0x2cd2b15: mov    eax,0x1
    0x2cd2b1a: pop    rbx
    0x2cd2b1b: ret
    */
    xp2::unimplemented(0x2cd2af0);
}

// XP2 pending 0x2cd2b20
int32_t IPlayer::lIsMajor(lua_State * L) {
    /* XP2 assembly
    0x2cd2b20: push   rbx
    0x2cd2b21: mov    rbx,rdi
    0x2cd2b24: call   1ea63c0 <GameCore::Lua::IPlayer::GetPlayerInstance(lua_State*)@plt>
    0x2cd2b29: test   rax,rax
    0x2cd2b2c: je     2cd2b3b
    0x2cd2b2e: mov    rdi,rax
    0x2cd2b31: call   1e9f910 <GameCore::Player::Instance::IsMajor() const@plt>
    0x2cd2b36: movzx  esi,al
    0x2cd2b39: jmp    2cd2b3d
    0x2cd2b3b: xor    esi,esi
    0x2cd2b3d: mov    rdi,rbx
    0x2cd2b40: call   1f79bd0 <lua_pushboolean(lua_State*, int)@plt>
    0x2cd2b45: mov    eax,0x1
    0x2cd2b4a: pop    rbx
    0x2cd2b4b: ret
    */
    xp2::unimplemented(0x2cd2b20);
}

// XP2 pending 0x2cd2b50
int32_t IPlayer::lGetScore(lua_State * L) {
    /* XP2 assembly
    0x2cd2b50: push   rbx
    0x2cd2b51: mov    rbx,rdi
    0x2cd2b54: call   1ea63c0 <GameCore::Lua::IPlayer::GetPlayerInstance(lua_State*)@plt>
    0x2cd2b59: test   rax,rax
    0x2cd2b5c: je     2cd2b6a
    0x2cd2b5e: mov    rdi,rax
    0x2cd2b61: call   1e3d8c0 <GameCore::Player::Instance::GetScore() const@plt>
    0x2cd2b66: mov    esi,eax
    0x2cd2b68: jmp    2cd2b6c
    0x2cd2b6a: xor    esi,esi
    0x2cd2b6c: mov    rdi,rbx
    0x2cd2b6f: call   1f7e260 <lua_pushinteger(lua_State*, int)@plt>
    0x2cd2b74: mov    eax,0x1
    0x2cd2b79: pop    rbx
    0x2cd2b7a: ret
    */
    xp2::unimplemented(0x2cd2b50);
}

// XP2 pending 0x2cd2b80
int32_t IPlayer::lGetEra(lua_State * L) {
    /* XP2 assembly
    0x2cd2b80: push   rbx
    0x2cd2b81: mov    rbx,rdi
    0x2cd2b84: call   1ea63c0 <GameCore::Lua::IPlayer::GetPlayerInstance(lua_State*)@plt>
    0x2cd2b89: test   rax,rax
    0x2cd2b8c: je     2cd2b9a
    0x2cd2b8e: mov    rdi,rax
    0x2cd2b91: call   1e09b80 <GameCore::Player::Instance::GetEra() const@plt>
    0x2cd2b96: mov    esi,eax
    0x2cd2b98: jmp    2cd2b9f
    0x2cd2b9a: mov    esi,0xffffffff
    0x2cd2b9f: mov    rdi,rbx
    0x2cd2ba2: call   1f7e260 <lua_pushinteger(lua_State*, int)@plt>
    0x2cd2ba7: mov    eax,0x1
    0x2cd2bac: pop    rbx
    0x2cd2bad: ret
    */
    xp2::unimplemented(0x2cd2b80);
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

} // namespace GameCore::Lua
