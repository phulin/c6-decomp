#include "GameCore/Game/HeroesManager.hpp"
#include "GameCore/Player/Diplomacy/Contact.hpp"
#include "Simulation/Diplomacy/DiplomacyState.hpp"
#include "GameCore/Player/Trade.hpp"
#include "GameCore/Quests/Manager.hpp"
#include "GameCore/Lua/IBarbarianTribes.hpp"
#include "GameCore/Game/Initialization.hpp"
#include "GameCore/Lua/IGameHeroesManager.hpp"
#include "GameCore/Lua/IQuestsManager.hpp"
#include "GameCore/Lua/ITradeManager.hpp"
#include "GameCore/Game/Instance.hpp"
#include "GameCore/Game/Religion.hpp"
#include "GameCore/Barbarian/Manager.hpp"
#include "GameCore/Game/VictoryManager.hpp"
#include "GameCore/Lua/IGameDiplomacy.hpp"
#include "GameCore/Player/Diplomacy.hpp"
#include "GameCore/Reporting/Event/Functions.hpp"
#include "GameCore/Lua/IGameGreatPeople.hpp"
#include "GameCore/Lua/IGameFalloutManager.hpp"
#include "GameCore/Lua/IGameReligion.hpp"
#include "GameCore/Game/GreatPeople.hpp"
#include "GameCore/Game/Fallout/Manager.hpp"
#include "GameCore/Lua/Utility/Functions.hpp"
#include "GameCore/Lua/ScriptMap.hpp"
#include "GameCore/Lua/IGame.hpp"

namespace GameCore::Lua {
namespace {
// The live bindings resolve the initializer that owns the turn and RNG references.
struct LiveGameMethods : MethodWrapper<IGame, Simulation::Initialization::Initializer> {
    using MethodWrapper::BasicLuaMethod;
};

GameCore::Game::VictoryManager& liveVictory(lua_State* L) {
    auto* manager = IGame::GetInstance(L, 1)->GetVictoryManager();
    if (!manager) luaL_error(L, "Victory manager is not bound.");
    return *manager;
}

int gameRuleType(lua_State* L, int index = 1) {
    switch (lua_type(L, index)) {
    case 3: return static_cast<int>(lua_tointeger(L, index));
    case 4: return static_cast<int>(GameCore::Utilities::MakeHash(lua_tolstring(L, index, nullptr)));
    default: return luaL_error(L, "Invalid argument type.  Expected number or string.");
    }
}
} // namespace

// Linux XP2 RVA 0x2cb2720
void IGame::Register(lua_State* L) {
    if (!ms_pkInitializer) ms_pkInitializer = std::make_shared<IGame>();
    RegisterMethods(L);
}

// Linux XP2 RVA 0x2cb2790
Simulation::Initialization::Initializer* IGame::GetInstance(lua_State* L, int) {
    return &ScriptMapBindings::Get(L).map.world.game;
}

// Linux XP2 RVA 0x2cb27a0
void IGame::RegisterMembers(lua_State* L) {
    RegisterMethod(L, lGetComponentID, "GetComponentID");
    RegisterMethod(L, lGetCurrentGameTurn, "GetCurrentGameTurn");
    RegisterMethod(L, lSetCurrentGameTurn, "SetCurrentGameTurn");
    RegisterMethod(L, lGetLocalPlayer, "GetLocalPlayer");
    RegisterMethod(L, lGetLocalObserver, "GetLocalObserver");
    RegisterMethod(L, lObserverCanSeePlayer, "ObserverCanSeePlayer");
    RegisterMethod(L, lGetTradeManager, "GetTradeManager");
    RegisterMethod(L, lGetGreatPeople, "GetGreatPeople");
    RegisterMethod(L, lGetQuestsManager, "GetQuestsManager");
    RegisterMethod(L, lGetBarbarianManager, "GetBarbarianManager");
    RegisterMethod(L, lGetFalloutManager, "GetFalloutManager");
    RegisterMethod(L, lGetHeroesManager, "GetHeroesManager");
    RegisterMethod(L, lGetRandomSeed, "GetRandomSeed");
    RegisterMethod(L, lSetRandomSeed, "SetRandomSeed");
    RegisterMethod(L, lGetRandNum, "GetRandNum");
    RegisterMethod(L, lIsAllowStrategicCommands, "IsAllowStrategicCommands");
    RegisterMethod(L, lIsAllowTacticalCommands, "IsAllowTacticalCommands");
    RegisterMethod(L, lGetPhaseName, "GetPhaseName");
    RegisterMethod(L, lGetCurrentTurnPhase, "GetCurrentTurnPhase");
    RegisterMethod(L, lGetCurrentTurnPhaseName, "GetCurrentTurnPhaseName");
    RegisterMethod(L, lGetCurrentTurnSegment, "GetCurrentTurnSegment");
    RegisterMethod(L, lGetCurrentTurnSegmentName, "GetCurrentTurnSegmentName");
    RegisterMethod(L, lGetReligion, "GetReligion");
    RegisterMethod(L, lGetGameDiplomacy, "GetGameDiplomacy");
    RegisterMethod(L, lRetirePlayer, "RetirePlayer");
    RegisterMethod(L, lIsVictoryEnabled, "IsVictoryEnabled");
    RegisterMethod(L, lIsDefeatEnabled, "IsDefeatEnabled");
    RegisterMethod(L, lGetDefeatRequirements, "GetDefeatRequirements");
    RegisterMethod(L, lGetVictoryRequirements, "GetVictoryRequirements");
    RegisterMethod(L, lGetWinningTeam, "GetWinningTeam");
    RegisterMethod(L, lGetVictoryProgressForTeam, "GetVictoryProgressForTeam");
    RegisterMethod(L, lSetWinningTeam, "SetWinningTeam");
    RegisterMethod(L, lGetPlayers, "GetPlayers");
    RegisterMethod(L, lWriteHistoryLog, "WriteHistoryLog");
    RegisterMethod(L, lAddWorldViewText, "AddWorldViewText");
    RegisterMethod(L, lGetProperty, "GetProperty");
    RegisterMethod(L, lSetProperty, "SetProperty");
    RegisterMethod(L, lGetProperties, "GetProperties");
    RegisterMethod(L, lGetObjectFromComponentID, "GetObjectFromComponentID");
    RegisterMethod(L, lUnlockAchievement, "UnlockAchievement");
}

// Linux XP2 RVA 0x2cb2b20
int32_t IGame::lGetComponentID(lua_State* L) {
    GetInstance(L, 1);
    ::Lua::Details::Push(L, GameCore::Game::Instance::GetComponentID());
    return 1;
}

// Linux XP2 RVA 0x2cb2b60
int32_t IGame::lGetTradeManager(lua_State* L) {
    auto* game = GetInstance(L, 1);
    if (!game) return 0;
    ITradeManager::Push(L, game->components ? GameCore::Trade::Manager::Edit(*game->components) : nullptr);
    return 1;
}

// Linux XP2 RVA 0x2cb2b90
int32_t IGame::lGetGreatPeople(lua_State* L) {
    auto* game = GetInstance(L, 1);
    if (!game) return 0;
    auto* component = game->components ? GameCore::Game::GreatPeople::Edit(*game->components) : nullptr;
    IGameGreatPeople::Push(L, component);
    return 1;
}

// Linux XP2 RVA 0x2cb2bc0
int32_t IGame::lGetQuestsManager(lua_State* L) {
    auto* game = GetInstance(L, 1);
    if (!game) return 0;
    IQuestsManager::Push(L, game->components ? GameCore::Quests::Manager::Edit(*game->components) : nullptr);
    return 1;
}

// Linux XP2 RVA 0x2cb2bf0
int32_t IGame::lGetBarbarianManager(lua_State* L) {
    auto* game = GetInstance(L, 1);
    if (!game) return 0;
    IBarbarianTribes::Push(L, game->components ? GameCore::Barbarian::Manager::Edit(*game->components) : nullptr);
    return 1;
}

// Linux XP2 RVA 0x2cb2c20
int32_t IGame::lGetFalloutManager(lua_State* L) {
    auto* game = GetInstance(L, 1);
    if (!game) return 0;
    auto* component = game->components ? GameCore::Game::Fallout::Manager::Edit(*game->components) : nullptr;
    IGameFalloutManager::Push(L, component);
    return 1;
}

// Linux XP2 RVA 0x2cb2c50
int32_t IGame::lGetHeroesManager(lua_State* L) {
    auto* game = GetInstance(L, 1);
    if (!game) return 0;
    IGameHeroesManager::Push(L, game->components ? GameCore::Game::HeroesManager::Edit(*game->components) : nullptr);
    return 1;
}

// Linux XP2 RVA 0x2cb2c80
int32_t IGame::lGetRandNum(lua_State* L) {
    auto* game = GetInstance(L, 1);
    const auto bound = static_cast<std::uint16_t>(lua_tointeger(L, 1));
    // XP2 also converts the optional draw label. The simulator has no RNG log.
    lua_tolstring(L, 2, nullptr);
    lua_pushinteger(L, game && bound ? game->GetRandNum(bound) : 0);
    return 1;
}

// Linux XP2 RVA 0x2cb2ce0
int32_t IGame::lGetPhaseName(lua_State* L) {
    const auto* name = GameCore::Game::Instance::GetCurrentTurnPhaseName(GetInstance(L, 1)->processor);
    if (!name) return 0;
    lua_pushstring(L, name);
    return 1;
}

// Linux XP2 RVA 0x2cb2d10
int32_t IGame::lGetReligion(lua_State* L) {
    auto* game = GetInstance(L, 1);
    if (!game) return 0;
    auto* component = game->components ? GameCore::Game::Religion::Edit(*game->components) : nullptr;
    IGameReligion::Push(L, component);
    return 1;
}

// Linux XP2 RVA 0x2cb2d40
int32_t IGame::lGetGameDiplomacy(lua_State* L) {
    auto* game = GetInstance(L, 1);
    if (!game) return 0;
    auto* state = game->player_lifecycle.diplomacy;
    IGameDiplomacy::Push(L, state ? &state->contacts.relations : nullptr);
    return 1;
}

// Linux XP2 RVA 0x2cb2d70
int32_t IGame::lRetirePlayer(lua_State* L) {
    if (GetInstance(L, 1)) {
        const int player = static_cast<int>(lua_tointeger(L, 1));
        if (player != -1) liveVictory(L).RetirePlayer(player);
    }
    return 0;
}

// Linux XP2 RVA 0x2cb2dc0
int32_t IGame::lIsVictoryEnabled(lua_State* L) {
    const int type = gameRuleType(L);
    lua_pushboolean(L, liveVictory(L).IsVictoryEnabled(type));
    return 1;
}

// Linux XP2 RVA 0x2cb2e50
int32_t IGame::lIsDefeatEnabled(lua_State* L) {
    const int type = gameRuleType(L);
    lua_pushboolean(L, liveVictory(L).IsDefeatEnabled(type));
    return 1;
}

// Linux XP2 RVA 0x2cb2ee0
int32_t IGame::lGetDefeatRequirements(lua_State* L) {
    const int owner = static_cast<int>(luaL_checkinteger(L, 1));
    const int type = gameRuleType(L, 2);
    const auto set = liveVictory(L).GetDefeatRequirements(type, owner);
    const auto* instance = dynamic_cast<const GameEffects::RequirementSets::SimpleRequirementSet*>(set.get());
    lua_pushinteger(L, instance ? instance->GetInstanceId() : -1);
    return 1;
}

// Linux XP2 RVA 0x2cb2fc0
int32_t IGame::lGetVictoryRequirements(lua_State* L) {
    const int owner = static_cast<int>(luaL_checkinteger(L, 1));
    const int type = gameRuleType(L, 2);
    const auto set = liveVictory(L).GetVictoryRequirements(type, owner);
    const auto* instance = dynamic_cast<const GameEffects::RequirementSets::SimpleRequirementSet*>(set.get());
    lua_pushinteger(L, instance ? instance->GetInstanceId() : -1);
    return 1;
}

// Linux XP2 RVA 0x2cb30a0
int32_t IGame::lGetWinningTeam(lua_State* L) {
    const int team = liveVictory(L).GetWinningTeam();
    const int type = liveVictory(L).GetWinningVictoryType();
    if (team == -1) return 0;
    lua_pushinteger(L, team);
    lua_pushinteger(L, type);
    return 2;
}

// Linux XP2 RVA 0x2cb3120
int32_t IGame::lGetVictoryProgressForTeam(lua_State* L) {
    const int type = lua_isnumber(L, 1) ? static_cast<int>(lua_tointeger(L, 1)) : gameRuleType(L);
    const int team = static_cast<int>(luaL_checkinteger(L, 2));
    int current = 0, total = 0;
    if (!liveVictory(L).GetVictoryProgress(team, type, current, total)) return 0;
    lua_pushnumber(L, total ? static_cast<float>(current) / static_cast<float>(total) : 0.0f);
    return 1;
}

// Linux XP2 RVA 0x2cb3210
int32_t IGame::lSetWinningTeam(lua_State* L) {
    if (GetInstance(L, 1)) {
        const int team = static_cast<int>(lua_tointeger(L, 1));
        const int type = static_cast<int>(lua_tointeger(L, 2));
        if (team != -1) liveVictory(L).SetWinningTeam(team, type);
    }
    return 0;
}

// Linux XP2 RVA 0x2cb3270
int32_t IGame::lGetPlayers(lua_State* L) {
    struct Filter {
        bool yes, no;
        bool accepts(bool value) const { return value ? yes : no; }
    };
    const bool options = lua_type(L, 1) == detail::table;
    auto flag = [&](const char* field) {
        lua_getfield(L, 1, field);
        return lua_type(L, -1) == 1 ? lua_toboolean(L, -1) : -1;
    };
    auto pair = [&](const char* yes, const char* no) {
        if (!options) return Filter{true, true};
        const int a = flag(yes);
        const int b = flag(no);
        // A single explicit false also excludes its unspecified partner.
        const bool both = a == -1 && b == -1;
        return Filter{both || a == 1, both || b == 1};
    };
    const auto major = pair("Major", "Minor");
    const auto human = pair("Human", "Nonhuman");
    const auto alive = pair("Alive", "Dead");
    const auto& manager = GetInstance(L, 1)->GetPlayerManager();
    lua_getfield(L, detail::globals, "Players");
    const int players = lua_gettop(L);
    lua_createtable(L, 0, 0);
    int index = 1;
    for (auto id : manager.GetWasEverAlive()) {
        if (!major.accepts(manager.IsMajor(id)) || !human.accepts(manager.IsHuman(id)) ||
            !alive.accepts(manager.turn_state(id).IsAlive())) continue;
        lua_rawgeti(L, players, manager.GetPlayer(id)->GetID());
        lua_rawseti(L, -2, index++);
    }
    return 1;
}

// XP2 pending 0x2cb35c0
int32_t IGame::lWriteHistoryLog(lua_State * L) {
    /* XP2 assembly
    0x2cb35c0: xor    eax,eax
    0x2cb35c2: ret
    */
    xp2::unimplemented(0x2cb35c0);
}

// XP2 pending 0x2cb35d0
int32_t IGame::lAddWorldViewText(lua_State * L) {
    /* XP2 assembly
    0x2cb35d0: push   rbp
    0x2cb35d1: push   r15
    0x2cb35d3: push   r14
    0x2cb35d5: push   rbx
    0x2cb35d6: sub    rsp,0x188
    0x2cb35dd: mov    rbx,rdi
    0x2cb35e0: mov    esi,0x1
    0x2cb35e5: call   1f84f20 <lua_istable(lua_State*, int)@plt>
    0x2cb35ea: test   eax,eax
    0x2cb35ec: je     2cb386d
    0x2cb35f2: lea    rbp,[rsp+0x40]
    0x2cb35f7: mov    rdi,rbp
    0x2cb35fa: call   1f600a0 <Data::TypedVariantVectorMap::TypedVariantVectorMap()@plt>
    0x2cb35ff: mov    esi,0x1
    0x2cb3604: mov    rdi,rbx
    0x2cb3607: mov    rdx,rbp
    0x2cb360a: call   1f40030 <Lua::Details::TableToTypedVariantMap(lua_State*, int, Data::TypedVariantVectorMap*)@plt>
    0x2cb360f: lea    rdi,[rsp+0x40]
    0x2cb3614: mov    esi,0x31d11b29
    0x2cb3619: call   1f69040 <Data::TypedVariantVectorMap::GetVariant(unsigned int) const@plt>
    0x2cb361e: mov    rdi,rax
    0x2cb3621: call   1ed79b0 <Data::TypedVariant::operator unsigned int() const@plt>
    0x2cb3626: mov    r14d,eax
    0x2cb3629: lea    rdi,[rsp+0x40]
    0x2cb362e: mov    esi,0x8684ebc7
    0x2cb3633: call   1f69040 <Data::TypedVariantVectorMap::GetVariant(unsigned int) const@plt>
    0x2cb3638: mov    rdi,rax
    0x2cb363b: call   1f73750 <Data::TypedVariant::operator char const*() const@plt>
    0x2cb3640: mov    r15,rax
    0x2cb3643: lea    rdi,[rsp+0x8]
    0x2cb3648: call   1f09a00 <GameCore::PlotCoord::PlotCoord()@plt>
    0x2cb364d: lea    rdi,[rsp+0x40]
    0x2cb3652: mov    esi,0x1d5666bb
    0x2cb3657: call   1f69040 <Data::TypedVariantVectorMap::GetVariant(unsigned int) const@plt>
    0x2cb365c: mov    rdi,rax
    0x2cb365f: call   1f8f990 <Data::TypedVariant::operator int() const@plt>
    0x2cb3664: mov    DWORD PTR [rsp+0x8],eax
    0x2cb3668: lea    rdi,[rsp+0x40]
    0x2cb366d: mov    esi,0x6a51562d
    0x2cb3672: call   1f69040 <Data::TypedVariantVectorMap::GetVariant(unsigned int) const@plt>
    0x2cb3677: mov    rdi,rax
    0x2cb367a: call   1f8f990 <Data::TypedVariant::operator int() const@plt>
    0x2cb367f: mov    DWORD PTR [rsp+0xc],eax
    0x2cb3683: lea    rdi,[rsp+0x40]
    0x2cb3688: mov    esi,0xe12cbf2f
    0x2cb368d: call   1f69040 <Data::TypedVariantVectorMap::GetVariant(unsigned int) const@plt>
    0x2cb3692: mov    rdi,rax
    0x2cb3695: call   1ed79b0 <Data::TypedVariant::operator unsigned int() const@plt>
    0x2cb369a: lea    rdi,[rsp+0x40]
    0x2cb369f: mov    esi,0xe12cbf2f
    0x2cb36a4: call   1f69040 <Data::TypedVariantVectorMap::GetVariant(unsigned int) const@plt>
    0x2cb36a9: mov    rdi,rax
    0x2cb36ac: call   1ed79b0 <Data::TypedVariant::operator unsigned int() const@plt>
    0x2cb36b1: xor    ebp,ebp
    0x2cb36b3: cmp    eax,0x2
    0x2cb36b6: ja     2cb36d1
    0x2cb36b8: lea    rdi,[rsp+0x40]
    0x2cb36bd: mov    esi,0xe12cbf2f
    0x2cb36c2: call   1f69040 <Data::TypedVariantVectorMap::GetVariant(unsigned int) const@plt>
    0x2cb36c7: mov    rdi,rax
    0x2cb36ca: call   1ed79b0 <Data::TypedVariant::operator unsigned int() const@plt>
    0x2cb36cf: mov    ebp,eax
    0x2cb36d1: lea    rdi,[rsp+0x40]
    0x2cb36d6: mov    esi,0x4822b14
    0x2cb36db: call   1f69040 <Data::TypedVariantVectorMap::GetVariant(unsigned int) const@plt>
    0x2cb36e0: mov    rdi,rax
    0x2cb36e3: call   1f8f990 <Data::TypedVariant::operator int() const@plt>
    0x2cb36e8: mov    ebx,0xffffffff
    0x2cb36ed: cmp    eax,0xffffffff
    0x2cb36f0: jl     2cb370b
    0x2cb36f2: lea    rdi,[rsp+0x40]
    0x2cb36f7: mov    esi,0x4822b14
    0x2cb36fc: call   1f69040 <Data::TypedVariantVectorMap::GetVariant(unsigned int) const@plt>
    0x2cb3701: mov    rdi,rax
    0x2cb3704: call   1f8f990 <Data::TypedVariant::operator int() const@plt>
    0x2cb3709: mov    ebx,eax
    0x2cb370b: lea    rdi,[rsp+0x40]
    0x2cb3710: mov    esi,0x8ca45060
    0x2cb3715: call   1f69040 <Data::TypedVariantVectorMap::GetVariant(unsigned int) const@plt>
    0x2cb371a: mov    rdi,rax
    0x2cb371d: call   1e66160 <Data::TypedVariant::operator float() const@plt>
    0x2cb3722: xorps  xmm1,xmm1
    0x2cb3725: ucomiss xmm0,xmm1
    0x2cb3728: jne    2cb372c
    0x2cb372a: jnp    2cb3746
    0x2cb372c: lea    rdi,[rsp+0x40]
    0x2cb3731: mov    esi,0x8ca45060
    0x2cb3736: call   1f69040 <Data::TypedVariantVectorMap::GetVariant(unsigned int) const@plt>
    0x2cb373b: mov    rdi,rax
    0x2cb373e: call   1e66160 <Data::TypedVariant::operator float() const@plt>
    0x2cb3743: movaps xmm1,xmm0
    0x2cb3746: movss  DWORD PTR [rsp+0x4],xmm1
    0x2cb374c: lea    rdi,[rsp+0x108]
    0x2cb3754: mov    rsi,r15
    0x2cb3757: call   1f58800 <Localization::String::String(char const*)@plt>
    0x2cb375c: lea    rdi,[rsp+0x38]
    0x2cb3761: mov    esi,0x45b517d6
    0x2cb3766: mov    edx,r14d
    0x2cb3769: call   1ee2720 <GameCore::Reporting::Event::Type::Type(unsigned int, unsigned int)@plt>
    0x2cb376e: lea    rdi,[rsp+0x10]
    0x2cb3773: lea    rdx,[rsp+0x8]
    0x2cb3778: mov    esi,0x8c468e3c
    0x2cb377d: call   1f4c9a0 <GameCore::Reporting::Value::Value(unsigned int, GameCore::PlotCoord const&)@plt>
    0x2cb3782: lea    rdi,[rsp+0x108]
    0x2cb378a: call   1e68110 <Localization::String::toUTF8()@plt>
    0x2cb378f: lea    rdi,[rsp+0xe8]
    0x2cb3797: mov    esi,0xc4d568d1
    0x2cb379c: mov    rdx,rax
    0x2cb379f: call   1f1dd50 <GameCore::Reporting::Value::Value(unsigned int, char const*)@plt>
    0x2cb37a4: lea    rdi,[rsp+0xc8]
    0x2cb37ac: mov    esi,0xd6fcf3e4
    0x2cb37b1: movss  xmm0,DWORD PTR [rsp+0x4]
    0x2cb37b7: call   1f457f0 <GameCore::Reporting::Value::Value(unsigned int, float)@plt>
    0x2cb37bc: lea    rdi,[rsp+0xa8]
    0x2cb37c4: mov    esi,0x26e75d17
    0x2cb37c9: mov    edx,ebx
    0x2cb37cb: call   1fa60b0 <GameCore::Reporting::Value::Value(unsigned int, int)@plt>
    0x2cb37d0: lea    rdi,[rsp+0x88]
    0x2cb37d8: mov    esi,0xf36f4928
    0x2cb37dd: mov    edx,ebp
    0x2cb37df: call   1f0fc70 <GameCore::Reporting::Value::Value(unsigned int, unsigned int)@plt>
    0x2cb37e4: mov    rdi,QWORD PTR [rsp+0x38]
    0x2cb37e9: lea    rsi,[rsp+0x10]
    0x2cb37ee: lea    rdx,[rsp+0xe8]
    0x2cb37f6: lea    rcx,[rsp+0xc8]
    0x2cb37fe: lea    r8,[rsp+0xa8]
    0x2cb3806: lea    r9,[rsp+0x88]
    0x2cb380e: call   1ebc930 <GameCore::Reporting::Event::Send(GameCore::Reporting::Event::Type, GameCore::Reporting::Value const&, GameCore::Reporting::Value const&, GameCore::Reporting::Value const&, GameCore::Reporting::Value const&, GameCore::Reporting::Value const&)@plt>
    0x2cb3813: lea    rdi,[rsp+0x88]
    0x2cb381b: call   1f3b8d0 <GameCore::Reporting::Value::~Value()@plt>
    0x2cb3820: lea    rdi,[rsp+0xa8]
    0x2cb3828: call   1f3b8d0 <GameCore::Reporting::Value::~Value()@plt>
    0x2cb382d: lea    rdi,[rsp+0xc8]
    0x2cb3835: call   1f3b8d0 <GameCore::Reporting::Value::~Value()@plt>
    0x2cb383a: lea    rdi,[rsp+0xe8]
    0x2cb3842: call   1f3b8d0 <GameCore::Reporting::Value::~Value()@plt>
    0x2cb3847: lea    rdi,[rsp+0x10]
    0x2cb384c: call   1f3b8d0 <GameCore::Reporting::Value::~Value()@plt>
    0x2cb3851: lea    rdi,[rsp+0x108]
    0x2cb3859: call   1e2f960 <Localization::String::~String()@plt>
    0x2cb385e: lea    rdi,[rsp+0x40]
    0x2cb3863: call   1fb89a0 <Data::TypedVariantVectorMap::~TypedVariantVectorMap()@plt>
    0x2cb3868: jmp    2cb39d8
    0x2cb386d: mov    esi,0x1
    0x2cb3872: mov    rdi,rbx
    0x2cb3875: call   1edda40 <lua_tointeger(lua_State*, int)@plt>
    0x2cb387a: mov    r14d,eax
    0x2cb387d: mov    esi,0x2
    0x2cb3882: mov    rdi,rbx
    0x2cb3885: call   1ebce50 <lua_tostring(lua_State*, int)@plt>
    0x2cb388a: mov    rbp,rax
    0x2cb388d: test   rbp,rbp
    0x2cb3890: je     2cb39d8
    0x2cb3896: lea    rdi,[rsp+0x40]
    0x2cb389b: call   1f09a00 <GameCore::PlotCoord::PlotCoord()@plt>
    0x2cb38a0: mov    esi,0x3
    0x2cb38a5: mov    rdi,rbx
    0x2cb38a8: call   1edda40 <lua_tointeger(lua_State*, int)@plt>
    0x2cb38ad: mov    DWORD PTR [rsp+0x40],eax
    0x2cb38b1: mov    esi,0x4
    0x2cb38b6: mov    rdi,rbx
    0x2cb38b9: call   1edda40 <lua_tointeger(lua_State*, int)@plt>
    0x2cb38be: mov    DWORD PTR [rsp+0x44],eax
    0x2cb38c2: mov    esi,0x5
    0x2cb38c7: xorps  xmm0,xmm0
    0x2cb38ca: mov    rdi,rbx
    0x2cb38cd: call   1e15890 <luaL_optnumber(lua_State*, int, double)@plt>
    0x2cb38d2: cvtsd2ss xmm0,xmm0
    0x2cb38d6: movss  DWORD PTR [rsp+0x4],xmm0
    0x2cb38dc: lea    rdi,[rsp+0x10]
    0x2cb38e1: call   1ec5980 <GameCore::Player::ComponentID::ComponentID()@plt>
    0x2cb38e6: mov    rdi,rbx
    0x2cb38e9: call   1f12de0 <lua_gettop(lua_State*)@plt>
    0x2cb38ee: cmp    eax,0x6
    0x2cb38f1: jl     2cb3986
    0x2cb38f7: mov    esi,0x6
    0x2cb38fc: mov    edx,0x1
    0x2cb3901: mov    rdi,rbx
    0x2cb3904: call   1f981b0 <GameCore::Lua::ScopedInstance<GameCore::Lua::IUnit, GameCore::Unit::Instance>::GetInstance(lua_State*, int, bool)@plt>
    0x2cb3909: test   rax,rax
    0x2cb390c: je     2cb3923
    0x2cb390e: lea    rbx,[rsp+0x108]
    0x2cb3916: mov    rdi,rbx
    0x2cb3919: mov    rsi,rax
    0x2cb391c: call   1f16bf0 <GameCore::Unit::IInstance::GetComponentID() const@plt>
    0x2cb3921: jmp    2cb3979
    0x2cb3923: mov    esi,0x6
    0x2cb3928: mov    edx,0x1
    0x2cb392d: mov    rdi,rbx
    0x2cb3930: call   1fb5130 <GameCore::Lua::ScopedVirtualInstance<GameCore::Lua::ICity, GameCore::City::Instance>::GetInstance(lua_State*, int, bool)@plt>
    0x2cb3935: test   rax,rax
    0x2cb3938: je     2cb394f
    0x2cb393a: lea    rbx,[rsp+0x108]
    0x2cb3942: mov    rdi,rbx
    0x2cb3945: mov    rsi,rax
    0x2cb3948: call   1fb23b0 <GameCore::City::IInstance::GetComponentID() const@plt>
    0x2cb394d: jmp    2cb3979
    0x2cb394f: mov    esi,0x6
    0x2cb3954: mov    edx,0x1
    0x2cb3959: mov    rdi,rbx
    0x2cb395c: call   1e71be0 <GameCore::Lua::ScopedInstance<GameCore::Lua::IDistrict, GameCore::District::Instance>::GetInstance(lua_State*, int, bool)@plt>
    0x2cb3961: test   rax,rax
    0x2cb3964: je     2cb3986
    0x2cb3966: lea    rbx,[rsp+0x108]
    0x2cb396e: mov    rdi,rbx
    0x2cb3971: mov    rsi,rax
    0x2cb3974: call   1eb1070 <GameCore::District::Instance::GetComponentID() const@plt>
    0x2cb3979: lea    rdi,[rsp+0x10]
    0x2cb397e: mov    rsi,rbx
    0x2cb3981: call   1faf400 <GameCore::Player::ComponentID::operator=(GameCore::Player::ComponentID const&)@plt>
    0x2cb3986: lea    rbx,[rsp+0x108]
    0x2cb398e: mov    rdi,rbx
    0x2cb3991: mov    rsi,rbp
    0x2cb3994: call   1f58800 <Localization::String::String(char const*)@plt>
    0x2cb3999: lea    rdi,[rsp+0x30]
    0x2cb399e: mov    esi,0x45b517d6
    0x2cb39a3: mov    edx,r14d
    0x2cb39a6: call   1ee2720 <GameCore::Reporting::Event::Type::Type(unsigned int, unsigned int)@plt>
    0x2cb39ab: mov    rdi,QWORD PTR [rsp+0x30]
    0x2cb39b0: lea    rsi,[rsp+0x10]
    0x2cb39b5: lea    rdx,[rsp+0x40]
    0x2cb39ba: xorps  xmm1,xmm1
    0x2cb39bd: mov    rcx,rbx
    0x2cb39c0: movss  xmm0,DWORD PTR [rsp+0x4]
    0x2cb39c6: call   1e2a920 <GameCore::Reporting::Event::Send(GameCore::Reporting::Event::Type, GameCore::Player::ComponentID const&, GameCore::PlotCoord const&, Localization::String&, float, float)@plt>
    0x2cb39cb: lea    rdi,[rsp+0x108]
    0x2cb39d3: call   1e2f960 <Localization::String::~String()@plt>
    0x2cb39d8: xor    eax,eax
    0x2cb39da: add    rsp,0x188
    0x2cb39e1: pop    rbx
    0x2cb39e2: pop    r14
    0x2cb39e4: pop    r15
    0x2cb39e6: pop    rbp
    0x2cb39e7: ret
    0x2cb39e8: mov    rbx,rax
    0x2cb39eb: lea    rdi,[rsp+0x108]
    0x2cb39f3: call   1e2f960 <Localization::String::~String()@plt>
    0x2cb39f8: mov    rdi,rbx
    0x2cb39fb: call   1f76d40 <_Unwind_Resume@plt>
    0x2cb3a00: mov    rbx,rax
    0x2cb3a03: lea    rdi,[rsp+0x88]
    0x2cb3a0b: call   1f3b8d0 <GameCore::Reporting::Value::~Value()@plt>
    0x2cb3a10: jmp    2cb3a15
    0x2cb3a12: mov    rbx,rax
    0x2cb3a15: lea    rdi,[rsp+0xa8]
    0x2cb3a1d: call   1f3b8d0 <GameCore::Reporting::Value::~Value()@plt>
    0x2cb3a22: jmp    2cb3a27
    0x2cb3a24: mov    rbx,rax
    0x2cb3a27: lea    rdi,[rsp+0xc8]
    0x2cb3a2f: call   1f3b8d0 <GameCore::Reporting::Value::~Value()@plt>
    0x2cb3a34: jmp    2cb3a39
    0x2cb3a36: mov    rbx,rax
    0x2cb3a39: lea    rdi,[rsp+0xe8]
    0x2cb3a41: call   1f3b8d0 <GameCore::Reporting::Value::~Value()@plt>
    0x2cb3a46: jmp    2cb3a54
    0x2cb3a48: mov    rbx,rax
    0x2cb3a4b: jmp    2cb3a5e
    0x2cb3a4d: jmp    2cb3a77
    0x2cb3a4f: jmp    2cb3a77
    0x2cb3a51: mov    rbx,rax
    0x2cb3a54: lea    rdi,[rsp+0x10]
    0x2cb3a59: call   1f3b8d0 <GameCore::Reporting::Value::~Value()@plt>
    0x2cb3a5e: lea    rdi,[rsp+0x108]
    0x2cb3a66: call   1e2f960 <Localization::String::~String()@plt>
    0x2cb3a6b: jmp    2cb3a7a
    0x2cb3a6d: jmp    2cb3a77
    0x2cb3a6f: jmp    2cb3a77
    0x2cb3a71: jmp    2cb3a77
    0x2cb3a73: jmp    2cb3a77
    0x2cb3a75: jmp    2cb3a77
    0x2cb3a77: mov    rbx,rax
    0x2cb3a7a: lea    rdi,[rsp+0x40]
    0x2cb3a7f: call   1fb89a0 <Data::TypedVariantVectorMap::~TypedVariantVectorMap()@plt>
    0x2cb3a84: mov    rdi,rbx
    0x2cb3a87: call   1f76d40 <_Unwind_Resume@plt>
    */
    xp2::unimplemented(0x2cb35d0);
}

// Linux XP2 RVA 0x2cb3a90
int32_t IGame::lGetProperty(lua_State* L) {
    const auto& properties = GetInstance(L, 1)->GetDynamicProperties();
    const int n = lua_gettop(L);
    if (!n) return 0;
    return Utility::GetProperty(L, n == 1 ? 1 : 2, properties);
}

// Linux XP2 RVA 0x2cb3ae0
int32_t IGame::lSetProperty(lua_State* L) {
    auto& properties = GetInstance(L, 1)->EditDynamicProperties();
    const int n = lua_gettop(L);
    if (n < 2) return 0;
    unsigned key;
    const auto result = Utility::SetProperty(L, n == 2 ? 1 : 2, properties, &key);
    if (result == Utility::PropertyResult::Updated || result == Utility::PropertyResult::Removed) {
        Reporting::Event::Send(Reporting::Event::Type(0x4082a91e), int(key));
    }
    return 0;
}

// Linux XP2 RVA 0x2cb3b60
int32_t IGame::lGetProperties(lua_State* L) {
    Utility::PushProperties(L, GetInstance(L, 1)->EditDynamicProperties());
    return 1;
}

// Linux XP2 RVA 0x2cb3ba0
int32_t IGame::lGetObjectFromComponentID(lua_State* L) {
    Player::ComponentID key;
    return ::Lua::Details::Get(L, &key, 1) && Utility::PushObject(L, key) ? 1 : 0;
}

// XP2 pending 0x2cb3bf0
int32_t IGame::lUnlockAchievement(lua_State * L) {
    /* XP2 assembly
    0x2cb3bf0: push   rbp
    0x2cb3bf1: push   rbx
    0x2cb3bf2: push   rax
    0x2cb3bf3: mov    rbx,rdi
    0x2cb3bf6: mov    esi,0x1
    0x2cb3bfb: call   1ef7830 <luaL_checkinteger(lua_State*, int)@plt>
    0x2cb3c00: mov    ebp,eax
    0x2cb3c02: mov    esi,0x2
    0x2cb3c07: xor    edx,edx
    0x2cb3c09: mov    rdi,rbx
    0x2cb3c0c: call   1f9f3f0 <luaL_checklstring(lua_State*, int, unsigned long*)@plt>
    0x2cb3c11: mov    rbx,rax
    0x2cb3c14: lea    rsi,[rip+0x2cb316]        # 2f7ef31 <typeinfo name for GameCore::Lua::MethodWrapper<GameCore::Lua::IGameFalloutManager, GameCore::Game::Fallout::Manager>+0x211>
    0x2cb3c1b: mov    rdi,rbx
    0x2cb3c1e: call   1e838c0 <Platform::strcmp(char const*, char const*)@plt>
    0x2cb3c23: test   eax,eax
    0x2cb3c25: jne    2cb3c4b
    0x2cb3c27: call   1dfedc0 <GameCore::Context::Globals::EditContext()@plt>
    0x2cb3c2c: test   rax,rax
    0x2cb3c2f: je     2cb3c4b
    0x2cb3c31: mov    rdi,rax
    0x2cb3c34: call   1e16710 <GameCore::Context::Instance::EditAchievements()@plt>
    0x2cb3c39: test   rax,rax
    0x2cb3c3c: je     2cb3c4b
    0x2cb3c3e: mov    rdi,rax
    0x2cb3c41: mov    esi,ebp
    0x2cb3c43: mov    rdx,rbx
    0x2cb3c46: call   1ec7030 <GameCore::Context::Achievements::UnlockAchievement(GameCore::PlayerTypes, char const*)@plt>
    0x2cb3c4b: xor    eax,eax
    0x2cb3c4d: add    rsp,0x8
    0x2cb3c51: pop    rbx
    0x2cb3c52: pop    rbp
    0x2cb3c53: ret
    */
    xp2::unimplemented(0x2cb3bf0);
}

// Linux XP2 RVA 0x2cb3c60
IGame::IGame() = default;

// Linux XP2 RVA 0x2cb3cc0
int32_t IGame::lGetCurrentGameTurn(lua_State* L) {
    return LiveGameMethods::BasicLuaMethod(L, &Simulation::Initialization::Initializer::GetCurrentGameTurn);
}

// Linux XP2 RVA 0x2cb3cd0
int32_t IGame::lSetCurrentGameTurn(lua_State* L) {
    return LiveGameMethods::BasicLuaMethod(L, &Simulation::Initialization::Initializer::SetCurrentGameTurn);
}

// Linux XP2 RVA 0x2cb3ce0
int32_t IGame::lGetLocalPlayer(lua_State* L) {
    return LiveGameMethods::BasicLuaMethod(L, &Simulation::Initialization::Initializer::GetLocalPlayer);
}

// Linux XP2 RVA 0x2cb3cf0
int32_t IGame::lGetLocalObserver(lua_State* L) {
    return LiveGameMethods::BasicLuaMethod(L, &Simulation::Initialization::Initializer::GetLocalObserver);
}

// Linux XP2 RVA 0x2cb3d00
int32_t IGame::lObserverCanSeePlayer(lua_State* L) {
    return LiveGameMethods::BasicLuaMethod(L, &Simulation::Initialization::Initializer::ObserverCanSeePlayer);
}

// Linux XP2 RVA 0x2cb3d10
int32_t IGame::lGetRandomSeed(lua_State* L) {
    return LiveGameMethods::BasicLuaMethod(L, &Simulation::Initialization::Initializer::GetRandomSeed);
}

// Linux XP2 RVA 0x2cb3d20
int32_t IGame::lSetRandomSeed(lua_State* L) {
    return LiveGameMethods::BasicLuaMethod(L, &Simulation::Initialization::Initializer::SetRandomSeed);
}

// Linux XP2 RVA 0x2cb3d30
int32_t IGame::lIsAllowStrategicCommands(lua_State* L) {
    const auto& processor = GetInstance(L, 1)->processor;
    Args::pushValue(L, GameCore::Game::Instance::IsAllowStrategicCommands(processor, Args::toValue<int>(L, GetStartingArgIndex())));
    return 1;
}

// Linux XP2 RVA 0x2cb3d40
int32_t IGame::lIsAllowTacticalCommands(lua_State* L) {
    const auto& processor = GetInstance(L, 1)->processor;
    Args::pushValue(L, GameCore::Game::Instance::IsAllowTacticalCommands(processor, Args::toValue<int>(L, GetStartingArgIndex())));
    return 1;
}

// Linux XP2 RVA 0x2cb3d50
int32_t IGame::lGetCurrentTurnPhase(lua_State* L) {
    const auto& processor = GetInstance(L, 1)->processor;
    Args::pushValue(L, GameCore::Game::Instance::GetCurrentTurnPhase(processor));
    return 1;
}

// Linux XP2 RVA 0x2cb3d60
int32_t IGame::lGetCurrentTurnPhaseName(lua_State* L) {
    const auto& processor = GetInstance(L, 1)->processor;
    Args::pushValue(L, GameCore::Game::Instance::GetCurrentTurnPhaseName(processor));
    return 1;
}

// Linux XP2 RVA 0x2cb3d70
int32_t IGame::lGetCurrentTurnSegment(lua_State* L) {
    const auto& processor = GetInstance(L, 1)->processor;
    Args::pushValue(L, GameCore::Game::Instance::GetCurrentTurnSegment(processor));
    return 1;
}

// Linux XP2 RVA 0x2cb3d80
int32_t IGame::lGetCurrentTurnSegmentName(lua_State* L) {
    const auto& processor = GetInstance(L, 1)->processor;
    Args::pushValue(L, GameCore::Game::Instance::GetCurrentTurnSegmentName(processor));
    return 1;
}

// Linux XP2 RVA 0x2cb5590
const char* IGame::GetInstanceName() { return "Game"; }

} // namespace GameCore::Lua
