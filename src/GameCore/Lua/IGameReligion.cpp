#include "GameCore/Game/Religion.hpp"
#include "GameCore/City/Founding.hpp"
#include "GameCore/Context/Globals.hpp"
#include "GameCore/Game/StartingGrants.hpp"
#include "GameCore/Game/Initialization.hpp"
#include "GameCore/Definition/Belief.hpp"
#include "GameCore/Definition/Collections.hpp"
#include "GameCore/Definitions/Functions.hpp"
#include "GameCore/Lua/ScriptMap.hpp"
#include "GameCore/Unit/Operations/FoundReligion.hpp"
#include "GameCore/Lua/IGameReligion.hpp"

namespace GameCore::Lua {

// Linux XP2 RVA 0x2cbec80
void IGameReligion::Register(lua_State* L) {
    if (!ms_pkInitializer) ms_pkInitializer = std::make_shared<IGameReligion>();
}

// Linux XP2 RVA 0x2cbed00
void IGameReligion::PushMethods(lua_State* L, int t) {
    GameCore::Lua::detail::setMethod(L, t, "GetReligions", lGetReligions);
    GameCore::Lua::detail::setMethod(L, t, "HasBeenFounded", lHasBeenFounded);
    GameCore::Lua::detail::setMethod(L, t, "HasBeliefEachType", lHasBeliefEachType);
    GameCore::Lua::detail::setMethod(L, t, "IsInSomePantheon", lIsInSomePantheon);
    GameCore::Lua::detail::setMethod(L, t, "IsInSomeReligion", lIsInSomeReligion);
    GameCore::Lua::detail::setMethod(L, t, "IsNewTypeForReligion", lIsNewTypeForReligion);
    GameCore::Lua::detail::setMethod(L, t, "IsTooManyForReligion", lIsTooManyForReligion);
    GameCore::Lua::detail::setMethod(L, t, "FoundPantheon", lFoundPantheon);
    GameCore::Lua::detail::setMethod(L, t, "FoundReligion", lFoundReligion);
    GameCore::Lua::detail::setMethod(L, t, "AddBelief", lAddBelief);
    GameCore::Lua::detail::setMethod(L, t, "AddBuilding", lAddBuilding);
    GameCore::Lua::detail::setMethod(L, t, "FoundPantheonHash", lFoundPantheonHash);
    GameCore::Lua::detail::setMethod(L, t, "AddBeliefHash", lAddBeliefHash);
}

// Linux XP2 RVA 0x2cbef50
int32_t IGameReligion::lGetReligions(lua_State* L) {
    const auto rows = GetInstance(L, 1)->GetReligions();
    lua_createtable(L, int(rows.size()), 0);
    int index = 1;
    for (const auto& row : rows) {
        lua_createtable(L, 0, 4);
        lua_pushinteger(L, row.type);
        lua_setfield(L, -2, "Religion");
        lua_pushinteger(L, row.founder);
        lua_setfield(L, -2, "Founder");
        lua_pushstring(L, row.custom_name.c_str());
        lua_setfield(L, -2, "CustomName");
        lua_createtable(L, int(row.beliefs.size()), 0);
        int slot = 1;
        for (const auto belief : row.beliefs) {
            lua_pushinteger(L, int(belief));
            lua_rawseti(L, -2, slot++);
        }
        lua_setfield(L, -2, "Beliefs");
        lua_rawseti(L, -2, index++);
    }
    return 1;
}

namespace {
Simulation::Religion::FoundingEffects& foundingEffects(lua_State* L) {
    auto& grants = ScriptMapBindings::Get(L).map.world.build.game.grants;
    auto* effects = dynamic_cast<Simulation::Religion::FoundingEffects*>(&grants.faith_effects);
    if (!effects) luaL_error(L, "Religion founding effects are unavailable.");
    return *effects;
}

void foundPantheon(lua_State* L, Game::Religion& game, int player, int belief) {
    auto& grants = ScriptMapBindings::Get(L).map.world.build.game.grants;
    const auto it = grants.players.find(player);
    if (it != grants.players.end())
        game.FoundPantheon(it->second.religion, std::uint32_t(belief), grants.faith, foundingEffects(L));
}
} // namespace

// Linux XP2 RVA 0x2cbf0e0
int32_t IGameReligion::lFoundPantheonHash(lua_State* L) {
    auto* game = GetInstance(L, 1);
    const int player = int(lua_tointeger(L, 2));
    const auto key = std::uint32_t(lua_tointeger(L, 3));
    if (!Context::Globals::GetContext() || !Context::Globals::GetDefinitions())
        return luaL_error(L, "Belief definitions are unavailable.");
    const auto* belief = Definitions::GetBeliefDefinitions().Find(key);
    if (belief && belief->GetCollectionIndex() != UINT32_MAX)
        foundPantheon(L, *game, player, int(belief->GetCollectionIndex()));
    return 0;
}

// Linux XP2 RVA 0x2cbf150
int32_t IGameReligion::lAddBeliefHash(lua_State* L) {
    auto* game = GetInstance(L, 1);
    const int player = int(lua_tointeger(L, 2));
    const auto key = std::uint32_t(lua_tointeger(L, 3));
    if (!Context::Globals::GetContext() || !Context::Globals::GetDefinitions())
        return luaL_error(L, "Belief definitions are unavailable.");
    const int belief = Definitions::GetBeliefDefinitions().FindIndex(key);
    if (belief != -1) game->AddBelief(player, belief, foundingEffects(L));
    return 0;
}

// Linux XP2 RVA 0x2cbf1c0
IGameReligion::IGameReligion() = default;

// Linux XP2 RVA 0x2cbf1e0
int32_t IGameReligion::lHasBeenFounded(lua_State* L) {
    return BasicLuaMethod(L, &Game::Religion::HasBeenFounded);
}

// Linux XP2 RVA 0x2cbf1f0
int32_t IGameReligion::lHasBeliefEachType(lua_State* L) {
    const auto* game = GetInstance(L, 1);
    const auto religion = Args::toValue<ReligionTypes>(L, 2);
    const auto player = Args::toValue<PlayerTypes>(L, 3);
    const auto& players = ScriptMapBindings::Get(L).map.world.build.game.grants.players;
    const auto it = players.find(int(player));
    lua_pushboolean(L, it != players.end() && game->HasBeliefEachType(int(religion), it->second.religion));
    return 1;
}

// Linux XP2 RVA 0x2cbf200
int32_t IGameReligion::lIsInSomePantheon(lua_State* L) {
    auto* game = GetInstance(L, 1);
    const auto belief = Args::toValue<BeliefTypes>(L, 2);
    const auto& grants = ScriptMapBindings::Get(L).map.world.build.game.grants;
    lua_pushboolean(L, game->IsInSomePantheon(int(belief), grants.faith));
    return 1;
}

// Linux XP2 RVA 0x2cbf210
int32_t IGameReligion::lIsInSomeReligion(lua_State* L) {
    return BasicLuaMethod(L, &Game::Religion::IsInSomeReligion);
}

// Linux XP2 RVA 0x2cbf220
int32_t IGameReligion::lIsNewTypeForReligion(lua_State* L) {
    return BasicLuaMethod(L, &Game::Religion::IsNewTypeForReligion);
}

// Linux XP2 RVA 0x2cbf230
int32_t IGameReligion::lIsTooManyForReligion(lua_State* L) {
    return BasicLuaMethod(L, &Game::Religion::IsTooManyForReligion);
}

// Linux XP2 RVA 0x2cbf240
int32_t IGameReligion::lFoundPantheon(lua_State* L) {
    auto* game = GetInstance(L, 1);
    const auto player = Args::toValue<PlayerTypes>(L, 2);
    const auto belief = Args::toValue<BeliefTypes>(L, 3);
    foundPantheon(L, *game, int(player), int(belief));
    return 0;
}

// Linux XP2 RVA 0x2cbf250
int32_t IGameReligion::lFoundReligion(lua_State* L) {
    auto* game = GetInstance(L, 1);
    const auto player = Args::toValue<PlayerTypes>(L, 2);
    const auto religion = Args::toValue<ReligionTypes>(L, 3);
    const auto* name = Args::toValue<const char*>(L, 4);
    const auto& grants = ScriptMapBindings::Get(L).map.world.build.game.grants;
    const auto it = grants.players.find(int(player));
    if (it != grants.players.end())
        game->FoundReligion(it->second.religion, std::uint32_t(religion), name,
                            grants.game.GetCurrentGameTurn(), foundingEffects(L));
    return 0;
}

// Linux XP2 RVA 0x2cbf260
int32_t IGameReligion::lAddBelief(lua_State* L) {
    auto* game = GetInstance(L, 1);
    const auto player = Args::toValue<PlayerTypes>(L, 2);
    const auto belief = Args::toValue<BeliefTypes>(L, 3);
    game->AddBelief(int(player), std::uint32_t(belief), foundingEffects(L));
    return 0;
}

// Linux XP2 RVA 0x2cbf270
int32_t IGameReligion::lAddBuilding(lua_State* L) {
    return BasicLuaMethod(L, &Game::Religion::AddBuilding);
}

// Linux XP2 RVA 0x2cb55f0
const char* IGameReligion::GetTypeName() { return "GameReligion"; }

// Linux XP2 RVA 0x2cbecf0
void IGameReligion::HandleMissingInstance(lua_State* L) { DefaultHandleMissingInstance(L); }

} // namespace GameCore::Lua
