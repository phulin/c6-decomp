#include "GameCore/Cache/Lua/IGameGossipManager.hpp"

namespace GameCore::Cache::Lua {

// Linux XP2 RVA 0x278eb90
void IGameGossipManager::Register(lua_State* L) {
    if (!ms_pkInitializer) ms_pkInitializer = std::make_shared<IGameGossipManager>();
}

// Linux XP2 RVA 0x278ec10
void IGameGossipManager::PushMethods(lua_State* L, int t) {
    GameCore::Lua::detail::setMethod(L, t, "GetRecentVisibleGossipStrings", lGetRecentVisibleGossipStrings);
}

// XP2 pending 0x278ec50
int32_t IGameGossipManager::lGetRecentVisibleGossipStrings(lua_State * L) {
    /* XP2 assembly
    0x278ec50: push   rbp
    0x278ec51: push   r15
    0x278ec53: push   r14
    0x278ec55: push   r13
    0x278ec57: push   r12
    0x278ec59: push   rbx
    0x278ec5a: sub    rsp,0x28
    0x278ec5e: mov    rbx,rdi
    0x278ec61: mov    esi,0x1
    0x278ec66: mov    edx,0x1
    0x278ec6b: call   1e4e390 <GameCore::Lua::ScopedVirtualInstance<GameCore::Cache::Lua::IGameGossipManager, GameCore::Cache::Game::Gossip::Manager>::GetInstance(lua_State*, int, bool)@plt>
    0x278ec70: mov    r14,rax
    0x278ec73: mov    esi,0x2
    0x278ec78: mov    rdi,rbx
    0x278ec7b: call   1edda40 <lua_tointeger(lua_State*, int)@plt>
    0x278ec80: mov    DWORD PTR [rsp+0x14],eax
    0x278ec84: mov    esi,0x3
    0x278ec89: mov    rdi,rbx
    0x278ec8c: call   1f8d6c0 <GameCore::Cache::Lua::IPlayer::GetPlayerInstance(lua_State*, int)@plt>
    0x278ec91: mov    r15,rax
    0x278ec94: test   r15,r15
    0x278ec97: je     278ee50
    0x278ec9d: mov    rdi,rbx
    0x278eca0: call   1f12de0 <lua_gettop(lua_State*)@plt>
    0x278eca5: mov    DWORD PTR [rsp+0xc],0xffffffff
    0x278ecad: cmp    eax,0x4
    0x278ecb0: jl     278ecd0
    0x278ecb2: mov    esi,0x4
    0x278ecb7: mov    rdi,rbx
    0x278ecba: call   1f8d6c0 <GameCore::Cache::Lua::IPlayer::GetPlayerInstance(lua_State*, int)@plt>
    0x278ecbf: test   rax,rax
    0x278ecc2: je     278ecd0
    0x278ecc4: mov    rdi,rax
    0x278ecc7: call   1e4f0b0 <GameCore::Cache::Player::Instance::GetID() const@plt>
    0x278eccc: mov    DWORD PTR [rsp+0xc],eax
    0x278ecd0: xor    ebp,ebp
    0x278ecd2: xor    esi,esi
    0x278ecd4: xor    edx,edx
    0x278ecd6: mov    rdi,rbx
    0x278ecd9: call   1e658d0 <lua_createtable(lua_State*, int, int)@plt>
    0x278ecde: mov    rdi,rbx
    0x278ece1: call   1f12de0 <lua_gettop(lua_State*)@plt>
    0x278ece6: mov    DWORD PTR [rsp+0x10],eax
    0x278ecea: mov    rdi,r15
    0x278eced: call   1e4f0b0 <GameCore::Cache::Player::Instance::GetID() const@plt>
    0x278ecf2: mov    rdi,r14
    0x278ecf5: mov    esi,eax
    0x278ecf7: mov    edx,DWORD PTR [rsp+0xc]
    0x278ecfb: call   1eea740 <GameCore::Cache::Game::Gossip::Manager::GetVisibleGossipStrings(GameCore::PlayerTypes, GameCore::PlayerTypes)@plt>
    0x278ed00: mov    r13,rax
    0x278ed03: lea    r14,[rsp+0x20]
    0x278ed08: mov    rdi,r14
    0x278ed0b: mov    rsi,r13
    0x278ed0e: call   1eede80 <eastl::list<GameCore::Cache::Game::Gossip::OccurenceString, eastl::allocator>::begin()@plt>
    0x278ed13: lea    r15,[rsp+0x18]
    0x278ed18: mov    rdi,r15
    0x278ed1b: mov    rsi,r13
    0x278ed1e: call   1f13140 <eastl::list<GameCore::Cache::Game::Gossip::OccurenceString, eastl::allocator>::end()@plt>
    0x278ed23: mov    rdi,r14
    0x278ed26: mov    rsi,r15
    0x278ed29: call   1f604f0 <bool eastl::operator!=<GameCore::Cache::Game::Gossip::OccurenceString, GameCore::Cache::Game::Gossip::OccurenceString*, GameCore::Cache::Game::Gossip::OccurenceString&>(eastl::ListIterator<GameCore::Cache::Game::Gossip::OccurenceString, GameCore::Cache::Game::Gossip::OccurenceString*, GameCore::Cache::Game::Gossip::OccurenceString&> const&, eastl::ListIterator<GameCore::Cache::Game::Gossip::OccurenceString, GameCore::Cache::Game::Gossip::OccurenceString*, GameCore::Cache::Game::Gossip::OccurenceString&> const&)@plt>
    0x278ed2e: test   al,al
    0x278ed30: je     278ee5c
    0x278ed36: lea    r14,[rsp+0x20]
    0x278ed3b: lea    r12,[rsp+0x18]
    0x278ed40: mov    rdi,r14
    0x278ed43: call   1ec7ec0 <eastl::ListIterator<GameCore::Cache::Game::Gossip::OccurenceString, GameCore::Cache::Game::Gossip::OccurenceString*, GameCore::Cache::Game::Gossip::OccurenceString&>::operator->() const@plt>
    0x278ed48: mov    rdi,rax
    0x278ed4b: call   1e05ca0 <GameCore::Cache::Game::Gossip::OccurenceString::GetTurn() const@plt>
    0x278ed50: cmp    eax,DWORD PTR [rsp+0x14]
    0x278ed54: jl     278ee28
    0x278ed5a: mov    esi,0x2
    0x278ed5f: xor    edx,edx
    0x278ed61: mov    rdi,rbx
    0x278ed64: call   1e658d0 <lua_createtable(lua_State*, int, int)@plt>
    0x278ed69: mov    rdi,rbx
    0x278ed6c: call   1f12de0 <lua_gettop(lua_State*)@plt>
    0x278ed71: mov    r15d,eax
    0x278ed74: mov    rdi,r14
    0x278ed77: call   1ec7ec0 <eastl::ListIterator<GameCore::Cache::Game::Gossip::OccurenceString, GameCore::Cache::Game::Gossip::OccurenceString*, GameCore::Cache::Game::Gossip::OccurenceString&>::operator->() const@plt>
    0x278ed7c: mov    rdi,rax
    0x278ed7f: call   1ed36a0 <GameCore::Cache::Game::Gossip::OccurenceString::GetShort()@plt>
    0x278ed84: mov    rdi,rax
    0x278ed87: call   1e68110 <Localization::String::toUTF8()@plt>
    0x278ed8c: mov    rdi,rbx
    0x278ed8f: mov    rsi,rax
    0x278ed92: call   1f91d40 <lua_pushstring(lua_State*, char const*)@plt>
    0x278ed97: mov    edx,0x1
    0x278ed9c: mov    rdi,rbx
    0x278ed9f: mov    esi,r15d
    0x278eda2: call   1e68e70 <lua_rawseti(lua_State*, int, int)@plt>
    0x278eda7: mov    rdi,r14
    0x278edaa: call   1ec7ec0 <eastl::ListIterator<GameCore::Cache::Game::Gossip::OccurenceString, GameCore::Cache::Game::Gossip::OccurenceString*, GameCore::Cache::Game::Gossip::OccurenceString&>::operator->() const@plt>
    0x278edaf: mov    rdi,rax
    0x278edb2: call   1e05ca0 <GameCore::Cache::Game::Gossip::OccurenceString::GetTurn() const@plt>
    0x278edb7: mov    rdi,rbx
    0x278edba: mov    esi,eax
    0x278edbc: call   1f7e260 <lua_pushinteger(lua_State*, int)@plt>
    0x278edc1: mov    edx,0x2
    0x278edc6: mov    rdi,rbx
    0x278edc9: mov    esi,r15d
    0x278edcc: call   1e68e70 <lua_rawseti(lua_State*, int, int)@plt>
    0x278edd1: mov    rdi,r14
    0x278edd4: call   1ec7ec0 <eastl::ListIterator<GameCore::Cache::Game::Gossip::OccurenceString, GameCore::Cache::Game::Gossip::OccurenceString*, GameCore::Cache::Game::Gossip::OccurenceString&>::operator->() const@plt>
    0x278edd9: mov    rdi,rax
    0x278eddc: call   1fb20d0 <GameCore::Cache::Game::Gossip::OccurenceString::GetType()@plt>
    0x278ede1: mov    rdi,rbx
    0x278ede4: mov    esi,eax
    0x278ede6: call   1f7e260 <lua_pushinteger(lua_State*, int)@plt>
    0x278edeb: mov    edx,0x3
    0x278edf0: mov    rdi,rbx
    0x278edf3: mov    esi,r15d
    0x278edf6: call   1e68e70 <lua_rawseti(lua_State*, int, int)@plt>
    0x278edfb: mov    rdi,rbx
    0x278edfe: mov    esi,DWORD PTR [rsp+0xc]
    0x278ee02: call   1f7e260 <lua_pushinteger(lua_State*, int)@plt>
    0x278ee07: mov    edx,0x4
    0x278ee0c: mov    rdi,rbx
    0x278ee0f: mov    esi,r15d
    0x278ee12: call   1e68e70 <lua_rawseti(lua_State*, int, int)@plt>
    0x278ee17: mov    rdi,rbx
    0x278ee1a: mov    esi,DWORD PTR [rsp+0x10]
    0x278ee1e: mov    edx,ebp
    0x278ee20: call   1e68e70 <lua_rawseti(lua_State*, int, int)@plt>
    0x278ee25: add    ebp,0x1
    0x278ee28: mov    rdi,r14
    0x278ee2b: call   1eaec30 <eastl::ListIterator<GameCore::Cache::Game::Gossip::OccurenceString, GameCore::Cache::Game::Gossip::OccurenceString*, GameCore::Cache::Game::Gossip::OccurenceString&>::operator++()@plt>
    0x278ee30: mov    rdi,r12
    0x278ee33: mov    rsi,r13
    0x278ee36: call   1f13140 <eastl::list<GameCore::Cache::Game::Gossip::OccurenceString, eastl::allocator>::end()@plt>
    0x278ee3b: mov    rdi,r14
    0x278ee3e: mov    rsi,r12
    0x278ee41: call   1f604f0 <bool eastl::operator!=<GameCore::Cache::Game::Gossip::OccurenceString, GameCore::Cache::Game::Gossip::OccurenceString*, GameCore::Cache::Game::Gossip::OccurenceString&>(eastl::ListIterator<GameCore::Cache::Game::Gossip::OccurenceString, GameCore::Cache::Game::Gossip::OccurenceString*, GameCore::Cache::Game::Gossip::OccurenceString&> const&, eastl::ListIterator<GameCore::Cache::Game::Gossip::OccurenceString, GameCore::Cache::Game::Gossip::OccurenceString*, GameCore::Cache::Game::Gossip::OccurenceString&> const&)@plt>
    0x278ee46: test   al,al
    0x278ee48: jne    278ed40
    0x278ee4e: jmp    278ee5c
    0x278ee50: xor    esi,esi
    0x278ee52: xor    edx,edx
    0x278ee54: mov    rdi,rbx
    0x278ee57: call   1e658d0 <lua_createtable(lua_State*, int, int)@plt>
    0x278ee5c: mov    eax,0x1
    0x278ee61: add    rsp,0x28
    0x278ee65: pop    rbx
    0x278ee66: pop    r12
    0x278ee68: pop    r13
    0x278ee6a: pop    r14
    0x278ee6c: pop    r15
    0x278ee6e: pop    rbp
    0x278ee6f: ret
    */
    xp2::unimplemented(0x278ec50);
}

// Linux XP2 RVA 0x278ee70
IGameGossipManager::IGameGossipManager() = default;

// Linux XP2 RVA 0x278b210
const char* IGameGossipManager::GetTypeName() { return "CacheGameGossipManager"; }

// Linux XP2 RVA 0x278ec00
void IGameGossipManager::HandleMissingInstance(lua_State* L) { DefaultHandleMissingInstance(L); }

} // namespace GameCore::Cache::Lua
