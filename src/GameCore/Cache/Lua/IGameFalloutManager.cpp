#include "GameCore/Cache/Lua/IGameFalloutManager.hpp"

namespace GameCore::Cache::Lua {

// Linux XP2 RVA 0x27866c0
void IGameFalloutManager::Register(lua_State* L) {
    if (!ms_pkInitializer) ms_pkInitializer = std::make_shared<IGameFalloutManager>();
}

// Linux XP2 RVA 0x2786740
void IGameFalloutManager::PushMethods(lua_State* L, int t) {
    GameCore::Lua::detail::setMethod(L, t, "GetFalloutTurnsRemaining", lGetFalloutTurnsRemaining);
    GameCore::Lua::detail::setMethod(L, t, "HasFallout", lHasFallout);
    GameCore::Lua::detail::setMethod(L, t, "GetFalloutPreventsWork", lGetFalloutPreventsWork);
    GameCore::Lua::detail::setMethod(L, t, "GetFalloutDamageOverride", lGetFalloutDamageOverride);
}

// XP2 pending 0x2786800
int32_t IGameFalloutManager::lGetFalloutTurnsRemaining(lua_State * L) {
    /* XP2 assembly
    0x2786800: push   r14
    0x2786802: push   rbx
    0x2786803: push   rax
    0x2786804: mov    rbx,rdi
    0x2786807: mov    esi,0x1
    0x278680c: mov    edx,0x1
    0x2786811: call   1e32910 <GameCore::Lua::ScopedVirtualInstance<GameCore::Cache::Lua::IGameFalloutManager, GameCore::Cache::Game::Fallout::Manager>::GetInstance(lua_State*, int, bool)@plt>
    0x2786816: mov    r14,rax
    0x2786819: lea    rsi,[rsp+0x4]
    0x278681e: mov    edx,0x2
    0x2786823: xor    ecx,ecx
    0x2786825: xor    r8d,r8d
    0x2786828: mov    rdi,rbx
    0x278682b: call   1e10730 <GameCore::Cache::Lua::Utility::GetPlotIndex(lua_State*, int*, int, int, int*)@plt>
    0x2786830: test   al,al
    0x2786832: je     278684b
    0x2786834: mov    esi,DWORD PTR [rsp+0x4]
    0x2786838: test   esi,esi
    0x278683a: js     278684b
    0x278683c: mov    rdi,r14
    0x278683f: call   1e63940 <GameCore::Cache::Game::Fallout::Manager::GetFalloutTurnsRemaining(int)@plt>
    0x2786844: mov    rdi,rbx
    0x2786847: mov    esi,eax
    0x2786849: jmp    2786853
    0x278684b: mov    esi,0xffffffff
    0x2786850: mov    rdi,rbx
    0x2786853: call   1f7e260 <lua_pushinteger(lua_State*, int)@plt>
    0x2786858: mov    eax,0x1
    0x278685d: add    rsp,0x8
    0x2786861: pop    rbx
    0x2786862: pop    r14
    0x2786864: ret
    */
    xp2::unimplemented(0x2786800);
}

// XP2 pending 0x2786870
int32_t IGameFalloutManager::lHasFallout(lua_State * L) {
    /* XP2 assembly
    0x2786870: push   r14
    0x2786872: push   rbx
    0x2786873: push   rax
    0x2786874: mov    rbx,rdi
    0x2786877: mov    esi,0x1
    0x278687c: mov    edx,0x1
    0x2786881: call   1e32910 <GameCore::Lua::ScopedVirtualInstance<GameCore::Cache::Lua::IGameFalloutManager, GameCore::Cache::Game::Fallout::Manager>::GetInstance(lua_State*, int, bool)@plt>
    0x2786886: mov    r14,rax
    0x2786889: lea    rsi,[rsp+0x4]
    0x278688e: mov    edx,0x2
    0x2786893: xor    ecx,ecx
    0x2786895: xor    r8d,r8d
    0x2786898: mov    rdi,rbx
    0x278689b: call   1e10730 <GameCore::Cache::Lua::Utility::GetPlotIndex(lua_State*, int*, int, int, int*)@plt>
    0x27868a0: test   al,al
    0x27868a2: je     27868b9
    0x27868a4: mov    esi,DWORD PTR [rsp+0x4]
    0x27868a8: test   esi,esi
    0x27868aa: js     27868b9
    0x27868ac: mov    rdi,r14
    0x27868af: call   1f81b60 <GameCore::Cache::Game::Fallout::Manager::HasFallout(int)@plt>
    0x27868b4: movzx  esi,al
    0x27868b7: jmp    27868bb
    0x27868b9: xor    esi,esi
    0x27868bb: mov    rdi,rbx
    0x27868be: call   1f79bd0 <lua_pushboolean(lua_State*, int)@plt>
    0x27868c3: mov    eax,0x1
    0x27868c8: add    rsp,0x8
    0x27868cc: pop    rbx
    0x27868cd: pop    r14
    0x27868cf: ret
    */
    xp2::unimplemented(0x2786870);
}

// XP2 pending 0x27868d0
int32_t IGameFalloutManager::lGetFalloutPreventsWork(lua_State * L) {
    /* XP2 assembly
    0x27868d0: push   r14
    0x27868d2: push   rbx
    0x27868d3: push   rax
    0x27868d4: mov    rbx,rdi
    0x27868d7: mov    esi,0x1
    0x27868dc: mov    edx,0x1
    0x27868e1: call   1e32910 <GameCore::Lua::ScopedVirtualInstance<GameCore::Cache::Lua::IGameFalloutManager, GameCore::Cache::Game::Fallout::Manager>::GetInstance(lua_State*, int, bool)@plt>
    0x27868e6: mov    r14,rax
    0x27868e9: lea    rsi,[rsp+0x4]
    0x27868ee: mov    edx,0x2
    0x27868f3: xor    ecx,ecx
    0x27868f5: xor    r8d,r8d
    0x27868f8: mov    rdi,rbx
    0x27868fb: call   1e10730 <GameCore::Cache::Lua::Utility::GetPlotIndex(lua_State*, int*, int, int, int*)@plt>
    0x2786900: test   al,al
    0x2786902: je     2786919
    0x2786904: mov    esi,DWORD PTR [rsp+0x4]
    0x2786908: test   esi,esi
    0x278690a: js     2786919
    0x278690c: mov    rdi,r14
    0x278690f: call   1ec0f20 <GameCore::Cache::Game::Fallout::Manager::GetFalloutPreventsWork(int)@plt>
    0x2786914: movzx  esi,al
    0x2786917: jmp    278691b
    0x2786919: xor    esi,esi
    0x278691b: mov    rdi,rbx
    0x278691e: call   1f79bd0 <lua_pushboolean(lua_State*, int)@plt>
    0x2786923: mov    eax,0x1
    0x2786928: add    rsp,0x8
    0x278692c: pop    rbx
    0x278692d: pop    r14
    0x278692f: ret
    */
    xp2::unimplemented(0x27868d0);
}

// Linux XP2 RVA 0x2786930
IGameFalloutManager::IGameFalloutManager() = default;

// XP2 pending 0x2786950
int32_t IGameFalloutManager::lGetFalloutDamageOverride(lua_State * L) {
    /* XP2 assembly
    0x2786950: mov    rsi,QWORD PTR [rip+0x1390e81]        # 3b177d8 <GameCore::Cache::Game::Fallout::Manager::GetFalloutDamageOverride() const+0x1390d28>
    0x2786957: xor    edx,edx
    0x2786959: jmp    1f2e290 <int GameCore::Lua::MethodWrapper<GameCore::Cache::Lua::IGameFalloutManager, GameCore::Cache::Game::Fallout::Manager>::BasicLuaMethod<int>(lua_State*, int (GameCore::Cache::Game::Fallout::Manager::*)() const)@plt>
    */
    xp2::unimplemented(0x2786950);
}

// Linux XP2 RVA 0x2786730
void IGameFalloutManager::HandleMissingInstance(lua_State* L) { DefaultHandleMissingInstance(L); }

// Linux XP2 RVA 0x2786ac0
const char* IGameFalloutManager::GetTypeName() { return "CacheGameFalloutManager"; }

} // namespace GameCore::Cache::Lua
