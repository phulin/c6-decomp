#include "GameCore/Lua/ICityReligion.hpp"
#include "GameCore/Lua/ScriptMap.hpp"

namespace GameCore::Lua {

// Linux XP2 RVA 0x2ca5f60
void ICityReligion::PushMethods(lua_State* L, int t) {
    GameCore::Lua::detail::setMethod(L, t, "GetMajorityReligion", lGetMajorityReligion);
    GameCore::Lua::detail::setMethod(L, t, "GetActivePantheon", lGetActivePantheon);
    GameCore::Lua::detail::setMethod(L, t, "GetNumFollowers", lGetNumFollowers);
    GameCore::Lua::detail::setMethod(L, t, "AddOneFollower", lAddOneFollower);
    GameCore::Lua::detail::setMethod(L, t, "SetAllCityToReligion", lSetAllCityToReligion);
    GameCore::Lua::detail::setMethod(L, t, "AddReligiousPressure", lAddReligiousPressure);
    GameCore::Lua::detail::setMethod(L, t, "RemoveOtherReligions", lRemoveOtherReligions);
    GameCore::Lua::detail::setMethod(L, t, "RemovePressureOneReligion", lRemovePressureOneReligion);
}

// Linux XP2 RVA 0x2ca60d0
int32_t ICityReligion::lGetNumFollowers(lua_State* L) {
    auto* religion = GetInstance(L, 1);
    lua_pushinteger(L, religion->GetNumFollowers(int(lua_tointeger(L, 2))));
    return 1;
}

// Linux XP2 RVA 0x2ca6120
int32_t ICityReligion::lAddOneFollower(lua_State* L) {
    auto* religion = GetInstance(L, 1);
    const int type = int(lua_tointeger(L, 2));
    const auto& game = ScriptMapBindings::Get(L).map.world.build.game.religions;
    religion->AddOneFollower(type, game);
    return 0;
}

// Linux XP2 RVA 0x2ca6160
int32_t ICityReligion::lSetAllCityToReligion(lua_State* L) {
    auto* religion = GetInstance(L, 1);
    const int type = int(lua_tointeger(L, 2));
    const auto& game = ScriptMapBindings::Get(L).map.world.build.game.religions;
    religion->SetAllCityToReligion(type, game);
    return 0;
}

// Linux XP2 RVA 0x2ca61a0
int32_t ICityReligion::lAddReligiousPressure(lua_State* L) {
    auto* religion = GetInstance(L, 1);
    (void)lua_tointeger(L, 2); // reason is unused by the simulation callee.
    const int type = int(lua_tointeger(L, 3));
    const int amount = int(lua_tointeger(L, 4));
    const int responsible = int(lua_tointeger(L, 5));
    const auto& game = ScriptMapBindings::Get(L).map.world.build.game.religions;
    religion->AddReligiousPressure(type, int(unsigned(amount) << 8), responsible, game);
    return 0;
}

// Linux XP2 RVA 0x2ca6230
int32_t ICityReligion::lRemoveOtherReligions(lua_State* L) {
    auto* religion = GetInstance(L, 1);
    const int type = int(lua_tointeger(L, 2));
    const int percent = int(lua_tointeger(L, 3));
    (void)lua_tointeger(L, 4); // responsible is unused by the simulation callee.
    religion->RemoveOtherReligions(type, percent);
    return 0;
}

// Linux XP2 RVA 0x2ca62a0
int32_t ICityReligion::lRemovePressureOneReligion(lua_State* L) {
    auto* religion = GetInstance(L, 1);
    const int type = int(lua_tointeger(L, 2));
    const int amount = int(lua_tointeger(L, 3));
    const int responsible = int(lua_tointeger(L, 4));
    const auto& game = ScriptMapBindings::Get(L).map.world.build.game.religions;
    religion->RemovePressureOneReligion(type, int(unsigned(amount) << 8), responsible, game);
    return 0;
}

// Linux XP2 RVA 0x2ca6340
int32_t ICityReligion::lGetMajorityReligion(lua_State* L) {
    return BasicLuaMethod(L, &GameCore::City::Religion::GetMajorityReligion);
}

// XP2 pending 0x2ca6350
int32_t ICityReligion::lGetActivePantheon(lua_State * L) {
    /* XP2 assembly
    0x2ca6350: mov    rsi,QWORD PTR [rip+0xe66599]        # 3b0c8f0 <GameCore::City::Religion::GetActivePantheon() const+0x12494d0>
    0x2ca6357: xor    edx,edx
    0x2ca6359: jmp    1e63b80 <int GameCore::Lua::MethodWrapper<GameCore::Lua::ICityReligion, GameCore::City::Religion>::BasicLuaMethod<GameCore::BeliefTypes>(lua_State*, GameCore::BeliefTypes (GameCore::City::Religion::*)() const)@plt>
    */
    xp2::unimplemented(0x2ca6350);
}

// Linux XP2 RVA 0x2ca6320
void ICityReligion::HandleMissingInstance(lua_State* L) { DefaultHandleMissingInstance(L); }

// Linux XP2 RVA 0x2ca6330
const char* ICityReligion::GetTypeName() { return "CityReligion"; }

} // namespace GameCore::Lua
