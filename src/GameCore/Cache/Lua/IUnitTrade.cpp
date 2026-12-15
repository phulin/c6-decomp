#include "GameCore/Cache/Lua/IUnitTrade.hpp"

namespace GameCore::Cache::Lua {

// Linux XP2 RVA 0x27b4900
void IUnitTrade::Register(lua_State* L) {
    if (!ms_pkInitializer) ms_pkInitializer = std::make_shared<IUnitTrade>();
}

// Linux XP2 RVA 0x27b4980
void IUnitTrade::PushMethods(lua_State* L, int t) {
    GameCore::Lua::detail::setMethod(L, t, "GetLastOriginTradeCityComponentID", lGetLastOriginTradeCityComponentID);
    GameCore::Lua::detail::setMethod(L, t, "GetLastDestinationTradeCityComponentID", lGetLastDestinationTradeCityComponentID);
}

// XP2 pending 0x27b49f0
int32_t IUnitTrade::lGetLastOriginTradeCityComponentID(lua_State * L) {
    /* XP2 assembly
    0x27b49f0: push   r14
    0x27b49f2: push   rbx
    0x27b49f3: push   rax
    0x27b49f4: mov    rbx,rdi
    0x27b49f7: mov    esi,0x1
    0x27b49fc: mov    edx,0x1
    0x27b4a01: call   1e8d820 <GameCore::Lua::ScopedVirtualInstance<GameCore::Cache::Lua::IUnitTrade, GameCore::Cache::Unit::Trade>::GetInstance(lua_State*, int, bool)@plt>
    0x27b4a06: mov    r14,rsp
    0x27b4a09: mov    rdi,r14
    0x27b4a0c: mov    rsi,rax
    0x27b4a0f: call   1e768c0 <GameCore::Cache::Unit::Trade::GetLastOriginTradeCityComponentID() const@plt>
    0x27b4a14: mov    rdi,rbx
    0x27b4a17: mov    rsi,r14
    0x27b4a1a: call   1e220b0 <Lua::Details::Push(lua_State*, GameCore::Player::ComponentID const&)@plt>
    0x27b4a1f: mov    eax,0x1
    0x27b4a24: add    rsp,0x8
    0x27b4a28: pop    rbx
    0x27b4a29: pop    r14
    0x27b4a2b: ret
    */
    xp2::unimplemented(0x27b49f0);
}

// XP2 pending 0x27b4a30
int32_t IUnitTrade::lGetLastDestinationTradeCityComponentID(lua_State * L) {
    /* XP2 assembly
    0x27b4a30: push   r14
    0x27b4a32: push   rbx
    0x27b4a33: push   rax
    0x27b4a34: mov    rbx,rdi
    0x27b4a37: mov    esi,0x1
    0x27b4a3c: mov    edx,0x1
    0x27b4a41: call   1e8d820 <GameCore::Lua::ScopedVirtualInstance<GameCore::Cache::Lua::IUnitTrade, GameCore::Cache::Unit::Trade>::GetInstance(lua_State*, int, bool)@plt>
    0x27b4a46: mov    r14,rsp
    0x27b4a49: mov    rdi,r14
    0x27b4a4c: mov    rsi,rax
    0x27b4a4f: call   1ee3730 <GameCore::Cache::Unit::Trade::GetLastDestinationTradeCityComponentID() const@plt>
    0x27b4a54: mov    rdi,rbx
    0x27b4a57: mov    rsi,r14
    0x27b4a5a: call   1e220b0 <Lua::Details::Push(lua_State*, GameCore::Player::ComponentID const&)@plt>
    0x27b4a5f: mov    eax,0x1
    0x27b4a64: add    rsp,0x8
    0x27b4a68: pop    rbx
    0x27b4a69: pop    r14
    0x27b4a6b: ret
    */
    xp2::unimplemented(0x27b4a30);
}

// Linux XP2 RVA 0x27b4a70
IUnitTrade::IUnitTrade() = default;

// Linux XP2 RVA 0x27af6d0
const char* IUnitTrade::GetTypeName() { return "CacheUnitTrade"; }

// Linux XP2 RVA 0x27b4970
void IUnitTrade::HandleMissingInstance(lua_State* L) { DefaultHandleMissingInstance(L); }

} // namespace GameCore::Cache::Lua
