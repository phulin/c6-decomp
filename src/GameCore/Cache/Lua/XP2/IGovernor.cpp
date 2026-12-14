#include "GameCore/Cache/Lua/XP2/IGovernor.hpp"

namespace GameCore::Cache::Lua::XP2 {

// Linux XP2 RVA 0x2812f70
void IGovernor::Register(lua_State* L) {
    if (!ms_pkInitializer) ms_pkInitializer = std::make_shared<IGovernor>();
}

// Linux XP2 RVA 0x2812fe0
void IGovernor::PushMethods(lua_State* L, int t) {
    GameCore::Cache::Lua::IGovernor::PushMethods(L, t);
    GameCore::Lua::detail::setMethod(L, t, "CanAssignToMajorCiv", lCanAssignToMajorCiv);
}

// Linux XP2 RVA 0x2813020
IGovernor::IGovernor() = default;

// XP2 pending 0x2813040
int32_t IGovernor::lCanAssignToMajorCiv(lua_State * L) {
    /* XP2 assembly
    0x2813040: mov    rsi,QWORD PTR [rip+0x12f2cc1]        # 3b05d08 <GameCore::Cache::Governor::Instance::CanAssignToMajorCiv() const+0x12f2cb8>
    0x2813047: xor    edx,edx
    0x2813049: jmp    1e662b0 <int GameCore::Lua::MethodWrapper<GameCore::Cache::Lua::IGovernor, GameCore::Cache::Governor::Instance>::BasicLuaMethod<bool>(lua_State*, bool (GameCore::Cache::Governor::Instance::*)() const)@plt>
    */
    xp2::unimplemented(0x2813040);
}

} // namespace GameCore::Cache::Lua::XP2
