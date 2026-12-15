#include "GameCore/Cache/Lua/IQuestsManager.hpp"

namespace GameCore::Cache::Lua {

// Linux XP2 RVA 0x27aae20
void IQuestsManager::Register(lua_State* L) {
    if (!ms_pkInitializer) ms_pkInitializer = std::make_shared<IQuestsManager>();
}

// Linux XP2 RVA 0x27aaea0
void IQuestsManager::PushMethods(lua_State* L, int t) {
    GameCore::Lua::detail::setMethod(L, t, "HasActiveQuestFromPlayer", lHasActiveQuestFromPlayer);
    GameCore::Lua::detail::setMethod(L, t, "GetActiveQuestName", lGetActiveQuestName);
    GameCore::Lua::detail::setMethod(L, t, "GetActiveQuestDescription", lGetActiveQuestDescription);
    GameCore::Lua::detail::setMethod(L, t, "GetActiveQuestReward", lGetActiveQuestReward);
}

// XP2 pending 0x27aaf60
int32_t IQuestsManager::lGetActiveQuestName(lua_State * L) {
    /* XP2 assembly
    0x27aaf60: push   rbp
    0x27aaf61: push   r15
    0x27aaf63: push   r14
    0x27aaf65: push   r12
    0x27aaf67: push   rbx
    0x27aaf68: sub    rsp,0x10
    0x27aaf6c: mov    rbx,rdi
    0x27aaf6f: mov    esi,0x1
    0x27aaf74: mov    edx,0x1
    0x27aaf79: call   1eace10 <GameCore::Lua::ScopedVirtualInstance<GameCore::Cache::Lua::IQuestsManager, GameCore::Cache::Quests::Manager>::GetInstance(lua_State*, int, bool)@plt>
    0x27aaf7e: mov    r14,rax
    0x27aaf81: mov    esi,0x2
    0x27aaf86: mov    rdi,rbx
    0x27aaf89: call   1edda40 <lua_tointeger(lua_State*, int)@plt>
    0x27aaf8e: mov    r15d,eax
    0x27aaf91: mov    esi,0x3
    0x27aaf96: mov    rdi,rbx
    0x27aaf99: call   1edda40 <lua_tointeger(lua_State*, int)@plt>
    0x27aaf9e: mov    ebp,eax
    0x27aafa0: mov    esi,0x4
    0x27aafa5: mov    rdi,rbx
    0x27aafa8: call   1edda40 <lua_tointeger(lua_State*, int)@plt>
    0x27aafad: lea    r12,[rsp+0x8]
    0x27aafb2: mov    rdi,r12
    0x27aafb5: mov    rsi,r14
    0x27aafb8: mov    edx,r15d
    0x27aafbb: mov    ecx,ebp
    0x27aafbd: mov    r8d,eax
    0x27aafc0: call   1f6ced0 <GameCore::Cache::Quests::Manager::GetActiveQuestName(GameCore::PlayerTypes, GameCore::PlayerTypes, GameCore::QuestTypes) const@plt>
    0x27aafc5: mov    rdi,r12
    0x27aafc8: call   1f94de0 <String::Base<(String::Encoding)0>::c_str() const@plt>
    0x27aafcd: mov    rdi,rbx
    0x27aafd0: mov    rsi,rax
    0x27aafd3: call   1f91d40 <lua_pushstring(lua_State*, char const*)@plt>
    0x27aafd8: lea    rdi,[rsp+0x8]
    0x27aafdd: call   1fb9720 <String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0>::~BasicT()@plt>
    0x27aafe2: mov    eax,0x1
    0x27aafe7: add    rsp,0x10
    0x27aafeb: pop    rbx
    0x27aafec: pop    r12
    0x27aafee: pop    r14
    0x27aaff0: pop    r15
    0x27aaff2: pop    rbp
    0x27aaff3: ret
    0x27aaff4: mov    rbx,rax
    0x27aaff7: lea    rdi,[rsp+0x8]
    0x27aaffc: call   1fb9720 <String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0>::~BasicT()@plt>
    0x27ab001: mov    rdi,rbx
    0x27ab004: call   1f76d40 <_Unwind_Resume@plt>
    */
    xp2::unimplemented(0x27aaf60);
}

// XP2 pending 0x27ab010
int32_t IQuestsManager::lGetActiveQuestDescription(lua_State * L) {
    /* XP2 assembly
    0x27ab010: push   rbp
    0x27ab011: push   r15
    0x27ab013: push   r14
    0x27ab015: push   r12
    0x27ab017: push   rbx
    0x27ab018: sub    rsp,0x10
    0x27ab01c: mov    rbx,rdi
    0x27ab01f: mov    esi,0x1
    0x27ab024: mov    edx,0x1
    0x27ab029: call   1eace10 <GameCore::Lua::ScopedVirtualInstance<GameCore::Cache::Lua::IQuestsManager, GameCore::Cache::Quests::Manager>::GetInstance(lua_State*, int, bool)@plt>
    0x27ab02e: mov    r14,rax
    0x27ab031: mov    esi,0x2
    0x27ab036: mov    rdi,rbx
    0x27ab039: call   1edda40 <lua_tointeger(lua_State*, int)@plt>
    0x27ab03e: mov    r15d,eax
    0x27ab041: mov    esi,0x3
    0x27ab046: mov    rdi,rbx
    0x27ab049: call   1edda40 <lua_tointeger(lua_State*, int)@plt>
    0x27ab04e: mov    ebp,eax
    0x27ab050: mov    esi,0x4
    0x27ab055: mov    rdi,rbx
    0x27ab058: call   1edda40 <lua_tointeger(lua_State*, int)@plt>
    0x27ab05d: lea    r12,[rsp+0x8]
    0x27ab062: mov    rdi,r12
    0x27ab065: mov    rsi,r14
    0x27ab068: mov    edx,r15d
    0x27ab06b: mov    ecx,ebp
    0x27ab06d: mov    r8d,eax
    0x27ab070: call   1e4c480 <GameCore::Cache::Quests::Manager::GetActiveQuestDescription(GameCore::PlayerTypes, GameCore::PlayerTypes, GameCore::QuestTypes) const@plt>
    0x27ab075: mov    rdi,r12
    0x27ab078: call   1f94de0 <String::Base<(String::Encoding)0>::c_str() const@plt>
    0x27ab07d: mov    rdi,rbx
    0x27ab080: mov    rsi,rax
    0x27ab083: call   1f91d40 <lua_pushstring(lua_State*, char const*)@plt>
    0x27ab088: lea    rdi,[rsp+0x8]
    0x27ab08d: call   1fb9720 <String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0>::~BasicT()@plt>
    0x27ab092: mov    eax,0x1
    0x27ab097: add    rsp,0x10
    0x27ab09b: pop    rbx
    0x27ab09c: pop    r12
    0x27ab09e: pop    r14
    0x27ab0a0: pop    r15
    0x27ab0a2: pop    rbp
    0x27ab0a3: ret
    0x27ab0a4: mov    rbx,rax
    0x27ab0a7: lea    rdi,[rsp+0x8]
    0x27ab0ac: call   1fb9720 <String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0>::~BasicT()@plt>
    0x27ab0b1: mov    rdi,rbx
    0x27ab0b4: call   1f76d40 <_Unwind_Resume@plt>
    */
    xp2::unimplemented(0x27ab010);
}

// XP2 pending 0x27ab0c0
int32_t IQuestsManager::lGetActiveQuestReward(lua_State * L) {
    /* XP2 assembly
    0x27ab0c0: push   rbp
    0x27ab0c1: push   r15
    0x27ab0c3: push   r14
    0x27ab0c5: push   r12
    0x27ab0c7: push   rbx
    0x27ab0c8: sub    rsp,0x10
    0x27ab0cc: mov    rbx,rdi
    0x27ab0cf: mov    esi,0x1
    0x27ab0d4: mov    edx,0x1
    0x27ab0d9: call   1eace10 <GameCore::Lua::ScopedVirtualInstance<GameCore::Cache::Lua::IQuestsManager, GameCore::Cache::Quests::Manager>::GetInstance(lua_State*, int, bool)@plt>
    0x27ab0de: mov    r14,rax
    0x27ab0e1: mov    esi,0x2
    0x27ab0e6: mov    rdi,rbx
    0x27ab0e9: call   1edda40 <lua_tointeger(lua_State*, int)@plt>
    0x27ab0ee: mov    r15d,eax
    0x27ab0f1: mov    esi,0x3
    0x27ab0f6: mov    rdi,rbx
    0x27ab0f9: call   1edda40 <lua_tointeger(lua_State*, int)@plt>
    0x27ab0fe: mov    ebp,eax
    0x27ab100: mov    esi,0x4
    0x27ab105: mov    rdi,rbx
    0x27ab108: call   1edda40 <lua_tointeger(lua_State*, int)@plt>
    0x27ab10d: lea    r12,[rsp+0x8]
    0x27ab112: mov    rdi,r12
    0x27ab115: mov    rsi,r14
    0x27ab118: mov    edx,r15d
    0x27ab11b: mov    ecx,ebp
    0x27ab11d: mov    r8d,eax
    0x27ab120: call   1f07dd0 <GameCore::Cache::Quests::Manager::GetActiveQuestReward(GameCore::PlayerTypes, GameCore::PlayerTypes, GameCore::QuestTypes) const@plt>
    0x27ab125: mov    rdi,r12
    0x27ab128: call   1f94de0 <String::Base<(String::Encoding)0>::c_str() const@plt>
    0x27ab12d: mov    rdi,rbx
    0x27ab130: mov    rsi,rax
    0x27ab133: call   1f91d40 <lua_pushstring(lua_State*, char const*)@plt>
    0x27ab138: lea    rdi,[rsp+0x8]
    0x27ab13d: call   1fb9720 <String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0>::~BasicT()@plt>
    0x27ab142: mov    eax,0x1
    0x27ab147: add    rsp,0x10
    0x27ab14b: pop    rbx
    0x27ab14c: pop    r12
    0x27ab14e: pop    r14
    0x27ab150: pop    r15
    0x27ab152: pop    rbp
    0x27ab153: ret
    0x27ab154: mov    rbx,rax
    0x27ab157: lea    rdi,[rsp+0x8]
    0x27ab15c: call   1fb9720 <String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0>::~BasicT()@plt>
    0x27ab161: mov    rdi,rbx
    0x27ab164: call   1f76d40 <_Unwind_Resume@plt>
    */
    xp2::unimplemented(0x27ab0c0);
}

// Linux XP2 RVA 0x27ab170
IQuestsManager::IQuestsManager() = default;

// XP2 pending 0x27ab190
int32_t IQuestsManager::lHasActiveQuestFromPlayer(lua_State * L) {
    /* XP2 assembly
    0x27ab190: mov    rsi,QWORD PTR [rip+0x136e4d1]        # 3b19668 <GameCore::Cache::Quests::Manager::HasActiveQuestFromPlayer(GameCore::PlayerTypes, GameCore::PlayerTypes, GameCore::QuestTypes) const+0x1320938>
    0x27ab197: xor    edx,edx
    0x27ab199: jmp    1e3c660 <int GameCore::Lua::MethodWrapper<GameCore::Cache::Lua::IQuestsManager, GameCore::Cache::Quests::Manager>::BasicLuaMethod<bool, GameCore::PlayerTypes, GameCore::PlayerTypes, GameCore::QuestTypes>(lua_State*, bool (GameCore::Cache::Quests::Manager::*)(GameCore::PlayerTypes, GameCore::PlayerTypes, GameCore::QuestTypes) const)@plt>
    */
    xp2::unimplemented(0x27ab190);
}

// Linux XP2 RVA 0x278b200
const char* IQuestsManager::GetTypeName() { return "CacheQuestsManager"; }

// Linux XP2 RVA 0x27aae90
void IQuestsManager::HandleMissingInstance(lua_State* L) { DefaultHandleMissingInstance(L); }

} // namespace GameCore::Cache::Lua
