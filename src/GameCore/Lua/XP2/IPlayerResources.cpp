#include "GameCore/Lua/XP2/IPlayerResources.hpp"

namespace GameCore::Lua::XP2 {

// Linux XP2 RVA 0x2ceb9f0
void IPlayerResources::Register(lua_State* L) {
    if (!ms_pkInitializer) ms_pkInitializer = std::make_shared<IPlayerResources>();
}

// Linux XP2 RVA 0x2ceba60
void IPlayerResources::PushMethods(lua_State* L, int t) {
    GameCore::Lua::IPlayerResources::PushMethods(L, t);
    GameCore::Lua::detail::setMethod(L, t, "ChangeResourceAmount", lChangeResourceAmount);
}

// XP2 pending 0x2cebaa0
int32_t IPlayerResources::lChangeResourceAmount(lua_State * L) {
    /* XP2 assembly
    0x2cebaa0: push   rbp
    0x2cebaa1: push   r14
    0x2cebaa3: push   rbx
    0x2cebaa4: mov    rbx,rdi
    0x2cebaa7: mov    esi,0x1
    0x2cebaac: mov    edx,0x1
    0x2cebab1: call   1ec49a0 <GameCore::Lua::ScopedVirtualInstance<GameCore::Lua::IPlayerResources, GameCore::Player::Resources>::GetInstance(lua_State*, int, bool)@plt>
    0x2cebab6: mov    r14,rax
    0x2cebab9: mov    esi,0x2
    0x2cebabe: mov    rdi,rbx
    0x2cebac1: call   1edda40 <lua_tointeger(lua_State*, int)@plt>
    0x2cebac6: mov    ebp,eax
    0x2cebac8: mov    esi,0x3
    0x2cebacd: mov    rdi,rbx
    0x2cebad0: call   1edda40 <lua_tointeger(lua_State*, int)@plt>
    0x2cebad5: xor    edx,edx
    0x2cebad7: mov    rdi,r14
    0x2cebada: mov    esi,ebp
    0x2cebadc: mov    ecx,eax
    0x2cebade: call   1fad2b0 <GameCore::Player::Resources::ChangeResourceAmount(GameCore::ResourceTypes, GameCore::ResourceOwnershipTypes, int)@plt>
    0x2cebae3: xor    eax,eax
    0x2cebae5: pop    rbx
    0x2cebae6: pop    r14
    0x2cebae8: pop    rbp
    0x2cebae9: ret
    */
    xp2::unimplemented(0x2cebaa0);
}

// Linux XP2 RVA 0x2cebaf0
IPlayerResources::IPlayerResources() = default;

} // namespace GameCore::Lua::XP2
