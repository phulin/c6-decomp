#include "GameCore/Cache/Lua/XP1/ICityGrowth.hpp"

namespace GameCore::Cache::Lua::XP1 {

// Linux XP2 RVA 0x280ddd0
void ICityGrowth::Register(lua_State* L) {
    if (!ms_pkInitializer) ms_pkInitializer = std::make_shared<ICityGrowth>();
}

// Linux XP2 RVA 0x280de40
void ICityGrowth::PushMethods(lua_State* L, int t) {
    GameCore::Cache::Lua::ICityGrowth::PushMethods(L, t);
    GameCore::Lua::detail::setMethod(L, t, "GetLoyaltyGrowthModifier", lGetLoyaltyGrowthModifier);
    GameCore::Lua::detail::setMethod(L, t, "GetAmenitiesFromGovernors", lGetAmenitiesFromGovernors);
}

// Linux XP2 RVA 0x280deb0
ICityGrowth::ICityGrowth() = default;

// XP2 pending 0x280ded0
int32_t ICityGrowth::lGetLoyaltyGrowthModifier(lua_State * L) {
    /* XP2 assembly
    0x280ded0: mov    rsi,QWORD PTR [rip+0x1305151]        # 3b13028 <GameCore::Cache::City::Growth::GetLoyaltyGrowthModifier() const+0x13f9068>
    0x280ded7: xor    edx,edx
    0x280ded9: jmp    1e0b020 <int GameCore::Lua::MethodWrapper<GameCore::Cache::Lua::ICityGrowth, GameCore::Cache::City::Growth>::BasicLuaMethod<FixedPointT<8u> >(lua_State*, FixedPointT<8u> (GameCore::Cache::City::Growth::*)() const)@plt>
    */
    xp2::unimplemented(0x280ded0);
}

// XP2 pending 0x280dee0
int32_t ICityGrowth::lGetAmenitiesFromGovernors(lua_State * L) {
    /* XP2 assembly
    0x280dee0: mov    rsi,QWORD PTR [rip+0x1300e61]        # 3b0ed48 <GameCore::Cache::City::Growth::GetAmenitiesFromGovernors() const+0x13f4be8>
    0x280dee7: xor    edx,edx
    0x280dee9: jmp    1e09f00 <int GameCore::Lua::MethodWrapper<GameCore::Cache::Lua::ICityGrowth, GameCore::Cache::City::Growth>::BasicLuaMethod<int>(lua_State*, int (GameCore::Cache::City::Growth::*)() const)@plt>
    */
    xp2::unimplemented(0x280dee0);
}

} // namespace GameCore::Cache::Lua::XP1
