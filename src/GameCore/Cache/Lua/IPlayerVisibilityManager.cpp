#include "GameCore/Cache/Lua/IPlayerVisibilityManager.hpp"

namespace GameCore::Cache::Lua {

// Linux XP2 RVA 0x27aa920
void IPlayerVisibilityManager::Register(lua_State* L) {
    if (!ms_pkInitializer) ms_pkInitializer = std::make_shared<IPlayerVisibilityManager>();
    RegisterMethods(L);
}

// XP2 pending 0x27aa990
GameCore::Cache::Map::Player::Visibility::Manager * IPlayerVisibilityManager::GetInstance(lua_State *, int) {
    /* XP2 assembly
    0x27aa990: push   rax
    0x27aa991: call   1eaab40 <GameCore::Cache::Map::Player::Visibility::Manager::GetInstance()@plt>
    0x27aa996: pop    rcx
    0x27aa997: ret
    */
    xp2::unimplemented(0x27aa990);
}

// Linux XP2 RVA 0x27aa9a0
void IPlayerVisibilityManager::RegisterMembers(lua_State* L) {
    RegisterMethod(L, lGetPlayerVisibility, "GetPlayerVisibility");
    RegisterMethod(L, lIsVisibleToNonOwner, "IsVisibleToNonOwner");
}

// XP2 pending 0x27aa9e0
int32_t IPlayerVisibilityManager::lGetPlayerVisibility(lua_State * L) {
    /* XP2 assembly
    0x27aa9e0: push   rbx
    0x27aa9e1: mov    rbx,rdi
    0x27aa9e4: mov    esi,0x1
    0x27aa9e9: call   1f9a860 <GameCore::Cache::Lua::IPlayer::GetPlayerID(lua_State*, int)@plt>
    0x27aa9ee: mov    edi,eax
    0x27aa9f0: call   1e88fc0 <GameCore::Cache::Lua::IPlayer::GetPlayerReference(GameCore::PlayerTypes)@plt>
    0x27aa9f5: mov    rdi,rbx
    0x27aa9f8: mov    rsi,rax
    0x27aa9fb: call   1ec8c60 <GameCore::Lua::ScopedVirtualInstance<GameCore::Cache::Lua::IPlayerVisibility, GameCore::Lua::PlayerReference>::Push(lua_State*, GameCore::Lua::PlayerReference*)@plt>
    0x27aaa00: mov    eax,0x1
    0x27aaa05: pop    rbx
    0x27aaa06: ret
    */
    xp2::unimplemented(0x27aa9e0);
}

// XP2 pending 0x27aaa10
int32_t IPlayerVisibilityManager::lIsVisibleToNonOwner(lua_State * L) {
    /* XP2 assembly
    0x27aaa10: push   rbp
    0x27aaa11: push   r14
    0x27aaa13: push   rbx
    0x27aaa14: mov    r14,rdi
    0x27aaa17: mov    ebp,0x1
    0x27aaa1c: mov    esi,0x2
    0x27aaa21: mov    edx,0x1
    0x27aaa26: call   1ec8610 <GameCore::Lua::ScopedVirtualInstance<GameCore::Cache::Lua::IUnit, GameCore::Cache::Unit::Instance>::GetInstance(lua_State*, int, bool)@plt>
    0x27aaa2b: mov    rbx,rax
    0x27aaa2e: test   rbx,rbx
    0x27aaa31: je     27aaa46
    0x27aaa33: call   1e3e700 <GameCore::Cache::Lua::IPlayerVisibilityManager::GetInstance(lua_State*, int)@plt>
    0x27aaa38: mov    rdi,rax
    0x27aaa3b: mov    rsi,rbx
    0x27aaa3e: call   1efc5c0 <GameCore::Cache::Map::Player::Visibility::Manager::IsVisibleToNonOwner(GameCore::Cache::Unit::Instance const*) const@plt>
    0x27aaa43: movzx  ebp,al
    0x27aaa46: mov    rdi,r14
    0x27aaa49: mov    esi,ebp
    0x27aaa4b: call   1f79bd0 <lua_pushboolean(lua_State*, int)@plt>
    0x27aaa50: mov    eax,0x1
    0x27aaa55: pop    rbx
    0x27aaa56: pop    r14
    0x27aaa58: pop    rbp
    0x27aaa59: ret
    */
    xp2::unimplemented(0x27aaa10);
}

// Linux XP2 RVA 0x27aaa60
IPlayerVisibilityManager::IPlayerVisibilityManager() = default;

// Linux XP2 RVA 0x27aab70
const char* IPlayerVisibilityManager::GetInstanceName() { return "PlayerVisibilityManager"; }

} // namespace GameCore::Cache::Lua
