#include "GameCore/Lua/IWorldBuilderModManager.hpp"

namespace GameCore::Lua {

// Linux XP2 RVA 0x2d45ef0
void IWorldBuilderModManager::PushMethods(lua_State* L, int t) {
    GameCore::Lua::detail::setMethod(L, t, "GetLanguageByIndex", lGetLanguageByIndex);
    GameCore::Lua::detail::setMethod(L, t, "GetKeyStringPairByIndex", lGetKeyStringPairByIndex);
    GameCore::Lua::detail::setMethod(L, t, "SetKeyStringPairByIndex", lSetKeyStringPairByIndex);
    GameCore::Lua::detail::setMethod(L, t, "GetString", lGetString);
    GameCore::Lua::detail::setMethod(L, t, "SetString", lSetString);
    GameCore::Lua::detail::setMethod(L, t, "RemoveString", lRemoveString);
}

// XP2 pending 0x2d46010
int32_t IWorldBuilderModManager::lGetLanguageByIndex(lua_State * L) {
    /* XP2 assembly
    0x2d46010: push   rbp
    0x2d46011: push   r15
    0x2d46013: push   r14
    0x2d46015: push   rbx
    0x2d46016: push   rax
    0x2d46017: mov    rbx,rdi
    0x2d4601a: mov    esi,0x1
    0x2d4601f: mov    edx,0x1
    0x2d46024: call   1f7fcf0 <GameCore::Lua::ScopedInstance<GameCore::Lua::IWorldBuilderModManager, GameCore::WorldBuilder::Mod::Manager>::GetInstance(lua_State*, int, bool)@plt>
    0x2d46029: mov    r15,rax
    0x2d4602c: mov    rdi,rbx
    0x2d4602f: call   1f12de0 <lua_gettop(lua_State*)@plt>
    0x2d46034: xor    r14d,r14d
    0x2d46037: cmp    eax,0x2
    0x2d4603a: jl     2d460a0
    0x2d4603c: mov    esi,0x2
    0x2d46041: mov    rdi,rbx
    0x2d46044: call   1edda40 <lua_tointeger(lua_State*, int)@plt>
    0x2d46049: mov    ebp,eax
    0x2d4604b: test   ebp,ebp
    0x2d4604d: jle    2d460a0
    0x2d4604f: mov    rdi,r15
    0x2d46052: call   1e6dc40 <GameCore::WorldBuilder::Mod::Manager::GetLocalizationStrings() const@plt>
    0x2d46057: mov    rdi,rax
    0x2d4605a: call   1f359a0 <GameCore::WorldBuilder::Mod::LocalizationStringTable::GetLanguages() const@plt>
    0x2d4605f: mov    rdi,QWORD PTR [rax+0x8]
    0x2d46063: cmp    rax,rdi
    0x2d46066: jne    2d46079
    0x2d46068: jmp    2d460a0
    0x2d4606a: nop    WORD PTR [rax+rax*1+0x0]
    0x2d46070: mov    rdi,QWORD PTR [rdi+0x8]
    0x2d46074: cmp    rax,rdi
    0x2d46077: je     2d460a0
    0x2d46079: add    ebp,0xffffffff
    0x2d4607c: jne    2d46070
    0x2d4607e: add    rdi,0x10
    0x2d46082: call   1e71ad0 <GameCore::WorldBuilder::Mod::LocalizationLanguageTable::GetLocale() const@plt>
    0x2d46087: mov    rdi,rax
    0x2d4608a: call   1f3d700 <String::Base<(String::Encoding)1>::c_str() const@plt>
    0x2d4608f: mov    rdi,rbx
    0x2d46092: mov    rsi,rax
    0x2d46095: call   1f91d40 <lua_pushstring(lua_State*, char const*)@plt>
    0x2d4609a: mov    r14d,0x1
    0x2d460a0: mov    eax,r14d
    0x2d460a3: add    rsp,0x8
    0x2d460a7: pop    rbx
    0x2d460a8: pop    r14
    0x2d460aa: pop    r15
    0x2d460ac: pop    rbp
    0x2d460ad: ret
    */
    xp2::unimplemented(0x2d46010);
}

// XP2 pending 0x2d460b0
int32_t IWorldBuilderModManager::lGetKeyStringPairByIndex(lua_State * L) {
    /* XP2 assembly
    0x2d460b0: push   rbp
    0x2d460b1: push   r15
    0x2d460b3: push   r14
    0x2d460b5: push   r12
    0x2d460b7: push   rbx
    0x2d460b8: mov    r12,rdi
    0x2d460bb: mov    esi,0x1
    0x2d460c0: mov    edx,0x1
    0x2d460c5: call   1f7fcf0 <GameCore::Lua::ScopedInstance<GameCore::Lua::IWorldBuilderModManager, GameCore::WorldBuilder::Mod::Manager>::GetInstance(lua_State*, int, bool)@plt>
    0x2d460ca: mov    r15,rax
    0x2d460cd: mov    rdi,r12
    0x2d460d0: call   1f12de0 <lua_gettop(lua_State*)@plt>
    0x2d460d5: mov    ebx,eax
    0x2d460d7: xor    r14d,r14d
    0x2d460da: cmp    ebx,0x2
    0x2d460dd: jl     2d461be
    0x2d460e3: mov    esi,0x2
    0x2d460e8: mov    rdi,r12
    0x2d460eb: call   1edda40 <lua_tointeger(lua_State*, int)@plt>
    0x2d460f0: mov    ebp,eax
    0x2d460f2: test   ebp,ebp
    0x2d460f4: jle    2d461be
    0x2d460fa: cmp    ebx,0x3
    0x2d460fd: jl     2d4610e
    0x2d460ff: mov    esi,0x3
    0x2d46104: mov    rdi,r12
    0x2d46107: call   1ebce50 <lua_tostring(lua_State*, int)@plt>
    0x2d4610c: jmp    2d4611b
    0x2d4610e: call   1f07940 <Localization::GetCurrentLanguage()@plt>
    0x2d46113: mov    rdi,rax
    0x2d46116: call   1e13ff0 <Localization::Language::GetType() const@plt>
    0x2d4611b: mov    rbx,rax
    0x2d4611e: mov    rdi,r15
    0x2d46121: call   1e6dc40 <GameCore::WorldBuilder::Mod::Manager::GetLocalizationStrings() const@plt>
    0x2d46126: mov    rdi,rax
    0x2d46129: mov    rsi,rbx
    0x2d4612c: call   1f50af0 <GameCore::WorldBuilder::Mod::LocalizationStringTable::FindLocale(char const*) const@plt>
    0x2d46131: mov    rbx,rax
    0x2d46134: mov    rdi,r15
    0x2d46137: call   1e6dc40 <GameCore::WorldBuilder::Mod::Manager::GetLocalizationStrings() const@plt>
    0x2d4613c: mov    rdi,rax
    0x2d4613f: call   1f359a0 <GameCore::WorldBuilder::Mod::LocalizationStringTable::GetLanguages() const@plt>
    0x2d46144: cmp    rbx,rax
    0x2d46147: je     2d461be
    0x2d46149: add    rbx,0x10
    0x2d4614d: mov    rdi,rbx
    0x2d46150: call   1e603d0 <GameCore::WorldBuilder::Mod::LocalizationLanguageTable::GetStrings() const@plt>
    0x2d46155: mov    rdi,rax
    0x2d46158: call   1f58ae0 <GameCore::WorldBuilder::Mod::LocalizationPairs::GetList() const@plt>
    0x2d4615d: mov    rbx,QWORD PTR [rax+0x8]
    0x2d46161: cmp    rax,rbx
    0x2d46164: jne    2d46179
    0x2d46166: jmp    2d461be
    0x2d46168: nop    DWORD PTR [rax+rax*1+0x0]
    0x2d46170: mov    rbx,QWORD PTR [rbx+0x8]
    0x2d46174: cmp    rax,rbx
    0x2d46177: je     2d461be
    0x2d46179: add    ebp,0xffffffff
    0x2d4617c: jne    2d46170
    0x2d4617e: add    rbx,0x10
    0x2d46182: mov    rdi,rbx
    0x2d46185: call   1e4af20 <GameCore::WorldBuilder::Mod::LocalizationPair::GetID() const@plt>
    0x2d4618a: mov    rdi,rax
    0x2d4618d: call   1f3d700 <String::Base<(String::Encoding)1>::c_str() const@plt>
    0x2d46192: mov    rdi,r12
    0x2d46195: mov    rsi,rax
    0x2d46198: call   1f91d40 <lua_pushstring(lua_State*, char const*)@plt>
    0x2d4619d: mov    rdi,rbx
    0x2d461a0: call   1e89b30 <GameCore::WorldBuilder::Mod::LocalizationPair::GetString() const@plt>
    0x2d461a5: mov    rdi,rax
    0x2d461a8: call   1f3d700 <String::Base<(String::Encoding)1>::c_str() const@plt>
    0x2d461ad: mov    rdi,r12
    0x2d461b0: mov    rsi,rax
    0x2d461b3: call   1f91d40 <lua_pushstring(lua_State*, char const*)@plt>
    0x2d461b8: mov    r14d,0x2
    0x2d461be: mov    eax,r14d
    0x2d461c1: pop    rbx
    0x2d461c2: pop    r12
    0x2d461c4: pop    r14
    0x2d461c6: pop    r15
    0x2d461c8: pop    rbp
    0x2d461c9: ret
    */
    xp2::unimplemented(0x2d460b0);
}

// XP2 pending 0x2d461d0
int32_t IWorldBuilderModManager::lSetKeyStringPairByIndex(lua_State * L) {
    /* XP2 assembly
    0x2d461d0: push   rbp
    0x2d461d1: push   r15
    0x2d461d3: push   r14
    0x2d461d5: push   r13
    0x2d461d7: push   r12
    0x2d461d9: push   rbx
    0x2d461da: push   rax
    0x2d461db: mov    rbx,rdi
    0x2d461de: mov    esi,0x1
    0x2d461e3: mov    edx,0x1
    0x2d461e8: call   1f7fcf0 <GameCore::Lua::ScopedInstance<GameCore::Lua::IWorldBuilderModManager, GameCore::WorldBuilder::Mod::Manager>::GetInstance(lua_State*, int, bool)@plt>
    0x2d461ed: mov    r14,rax
    0x2d461f0: mov    rdi,rbx
    0x2d461f3: call   1f12de0 <lua_gettop(lua_State*)@plt>
    0x2d461f8: mov    r15d,eax
    0x2d461fb: xor    ebp,ebp
    0x2d461fd: cmp    r15d,0x4
    0x2d46201: jl     2d46282
    0x2d46203: mov    esi,0x2
    0x2d46208: mov    rdi,rbx
    0x2d4620b: call   1edda40 <lua_tointeger(lua_State*, int)@plt>
    0x2d46210: mov    r13d,eax
    0x2d46213: test   r13d,r13d
    0x2d46216: jle    2d46282
    0x2d46218: mov    esi,0x3
    0x2d4621d: mov    rdi,rbx
    0x2d46220: call   1ebce50 <lua_tostring(lua_State*, int)@plt>
    0x2d46225: mov    QWORD PTR [rsp],rax
    0x2d46229: mov    esi,0x4
    0x2d4622e: mov    rdi,rbx
    0x2d46231: call   1ebce50 <lua_tostring(lua_State*, int)@plt>
    0x2d46236: mov    r12,rax
    0x2d46239: cmp    r15d,0x5
    0x2d4623d: jl     2d4624e
    0x2d4623f: mov    esi,0x5
    0x2d46244: mov    rdi,rbx
    0x2d46247: call   1ebce50 <lua_tostring(lua_State*, int)@plt>
    0x2d4624c: jmp    2d4625b
    0x2d4624e: call   1f07940 <Localization::GetCurrentLanguage()@plt>
    0x2d46253: mov    rdi,rax
    0x2d46256: call   1e13ff0 <Localization::Language::GetType() const@plt>
    0x2d4625b: mov    rbp,rax
    0x2d4625e: mov    rdi,r14
    0x2d46261: call   1e318e0 <GameCore::WorldBuilder::Mod::Manager::EditLocalizationStrings()@plt>
    0x2d46266: add    r13d,0xffffffff
    0x2d4626a: mov    rdi,rax
    0x2d4626d: mov    esi,r13d
    0x2d46270: mov    rdx,rbp
    0x2d46273: mov    rcx,QWORD PTR [rsp]
    0x2d46277: mov    r8,r12
    0x2d4627a: call   1f21640 <GameCore::WorldBuilder::Mod::LocalizationStringTable::SetByIndex(int, char const*, char const*, char const*)@plt>
    0x2d4627f: movzx  ebp,al
    0x2d46282: mov    rdi,rbx
    0x2d46285: mov    esi,ebp
    0x2d46287: call   1f79bd0 <lua_pushboolean(lua_State*, int)@plt>
    0x2d4628c: mov    eax,0x1
    0x2d46291: add    rsp,0x8
    0x2d46295: pop    rbx
    0x2d46296: pop    r12
    0x2d46298: pop    r13
    0x2d4629a: pop    r14
    0x2d4629c: pop    r15
    0x2d4629e: pop    rbp
    0x2d4629f: ret
    */
    xp2::unimplemented(0x2d461d0);
}

// XP2 pending 0x2d462a0
int32_t IWorldBuilderModManager::lGetString(lua_State * L) {
    /* XP2 assembly
    0x2d462a0: push   rbp
    0x2d462a1: push   r15
    0x2d462a3: push   r14
    0x2d462a5: push   r13
    0x2d462a7: push   r12
    0x2d462a9: push   rbx
    0x2d462aa: push   rax
    0x2d462ab: mov    rbx,rdi
    0x2d462ae: mov    esi,0x1
    0x2d462b3: mov    edx,0x1
    0x2d462b8: call   1f7fcf0 <GameCore::Lua::ScopedInstance<GameCore::Lua::IWorldBuilderModManager, GameCore::WorldBuilder::Mod::Manager>::GetInstance(lua_State*, int, bool)@plt>
    0x2d462bd: mov    r14,rax
    0x2d462c0: mov    rdi,rbx
    0x2d462c3: call   1f12de0 <lua_gettop(lua_State*)@plt>
    0x2d462c8: mov    ebp,eax
    0x2d462ca: xor    r13d,r13d
    0x2d462cd: cmp    ebp,0x2
    0x2d462d0: jl     2d4633c
    0x2d462d2: mov    esi,0x2
    0x2d462d7: mov    rdi,rbx
    0x2d462da: call   1ebce50 <lua_tostring(lua_State*, int)@plt>
    0x2d462df: mov    r15,rax
    0x2d462e2: test   r15,r15
    0x2d462e5: je     2d4633c
    0x2d462e7: cmp    ebp,0x3
    0x2d462ea: jl     2d462fb
    0x2d462ec: mov    esi,0x3
    0x2d462f1: mov    rdi,rbx
    0x2d462f4: call   1ebce50 <lua_tostring(lua_State*, int)@plt>
    0x2d462f9: jmp    2d46308
    0x2d462fb: call   1f07940 <Localization::GetCurrentLanguage()@plt>
    0x2d46300: mov    rdi,rax
    0x2d46303: call   1e13ff0 <Localization::Language::GetType() const@plt>
    0x2d46308: mov    r12,rax
    0x2d4630b: test   r12,r12
    0x2d4630e: je     2d4633c
    0x2d46310: mov    rdi,r14
    0x2d46313: call   1e6dc40 <GameCore::WorldBuilder::Mod::Manager::GetLocalizationStrings() const@plt>
    0x2d46318: mov    rdi,rax
    0x2d4631b: mov    rsi,r12
    0x2d4631e: mov    rdx,r15
    0x2d46321: call   1f1b2a0 <GameCore::WorldBuilder::Mod::LocalizationStringTable::Find(char const*, char const*) const@plt>
    0x2d46326: test   rax,rax
    0x2d46329: je     2d4633c
    0x2d4632b: mov    rdi,rbx
    0x2d4632e: mov    rsi,rax
    0x2d46331: call   1f91d40 <lua_pushstring(lua_State*, char const*)@plt>
    0x2d46336: mov    r13d,0x1
    0x2d4633c: mov    eax,r13d
    0x2d4633f: add    rsp,0x8
    0x2d46343: pop    rbx
    0x2d46344: pop    r12
    0x2d46346: pop    r13
    0x2d46348: pop    r14
    0x2d4634a: pop    r15
    0x2d4634c: pop    rbp
    0x2d4634d: ret
    */
    xp2::unimplemented(0x2d462a0);
}

// XP2 pending 0x2d46350
int32_t IWorldBuilderModManager::lSetString(lua_State * L) {
    /* XP2 assembly
    0x2d46350: push   rbp
    0x2d46351: push   r15
    0x2d46353: push   r14
    0x2d46355: push   r12
    0x2d46357: push   rbx
    0x2d46358: mov    rbx,rdi
    0x2d4635b: mov    esi,0x1
    0x2d46360: mov    edx,0x1
    0x2d46365: call   1f7fcf0 <GameCore::Lua::ScopedInstance<GameCore::Lua::IWorldBuilderModManager, GameCore::WorldBuilder::Mod::Manager>::GetInstance(lua_State*, int, bool)@plt>
    0x2d4636a: mov    r14,rax
    0x2d4636d: mov    rdi,rbx
    0x2d46370: call   1f12de0 <lua_gettop(lua_State*)@plt>
    0x2d46375: mov    ebp,eax
    0x2d46377: xor    esi,esi
    0x2d46379: cmp    ebp,0x3
    0x2d4637c: jl     2d463de
    0x2d4637e: mov    esi,0x2
    0x2d46383: mov    rdi,rbx
    0x2d46386: call   1ebce50 <lua_tostring(lua_State*, int)@plt>
    0x2d4638b: mov    r15,rax
    0x2d4638e: mov    esi,0x3
    0x2d46393: mov    rdi,rbx
    0x2d46396: call   1ebce50 <lua_tostring(lua_State*, int)@plt>
    0x2d4639b: mov    r12,rax
    0x2d4639e: cmp    ebp,0x3
    0x2d463a1: jne    2d463b2
    0x2d463a3: call   1f07940 <Localization::GetCurrentLanguage()@plt>
    0x2d463a8: mov    rdi,rax
    0x2d463ab: call   1e13ff0 <Localization::Language::GetType() const@plt>
    0x2d463b0: jmp    2d463bf
    0x2d463b2: mov    esi,0x4
    0x2d463b7: mov    rdi,rbx
    0x2d463ba: call   1ebce50 <lua_tostring(lua_State*, int)@plt>
    0x2d463bf: mov    rbp,rax
    0x2d463c2: mov    rdi,r14
    0x2d463c5: call   1e318e0 <GameCore::WorldBuilder::Mod::Manager::EditLocalizationStrings()@plt>
    0x2d463ca: mov    rdi,rax
    0x2d463cd: mov    rsi,rbp
    0x2d463d0: mov    rdx,r15
    0x2d463d3: mov    rcx,r12
    0x2d463d6: call   1fb7eb0 <GameCore::WorldBuilder::Mod::LocalizationStringTable::Add(char const*, char const*, char const*)@plt>
    0x2d463db: movzx  esi,al
    0x2d463de: mov    rdi,rbx
    0x2d463e1: call   1f79bd0 <lua_pushboolean(lua_State*, int)@plt>
    0x2d463e6: mov    eax,0x1
    0x2d463eb: pop    rbx
    0x2d463ec: pop    r12
    0x2d463ee: pop    r14
    0x2d463f0: pop    r15
    0x2d463f2: pop    rbp
    0x2d463f3: ret
    */
    xp2::unimplemented(0x2d46350);
}

// XP2 pending 0x2d46400
int32_t IWorldBuilderModManager::lRemoveString(lua_State * L) {
    /* XP2 assembly
    0x2d46400: push   rbp
    0x2d46401: push   r15
    0x2d46403: push   r14
    0x2d46405: push   rbx
    0x2d46406: push   rax
    0x2d46407: mov    rbx,rdi
    0x2d4640a: mov    esi,0x1
    0x2d4640f: mov    edx,0x1
    0x2d46414: call   1f7fcf0 <GameCore::Lua::ScopedInstance<GameCore::Lua::IWorldBuilderModManager, GameCore::WorldBuilder::Mod::Manager>::GetInstance(lua_State*, int, bool)@plt>
    0x2d46419: mov    r14,rax
    0x2d4641c: mov    rdi,rbx
    0x2d4641f: call   1f12de0 <lua_gettop(lua_State*)@plt>
    0x2d46424: mov    ebp,eax
    0x2d46426: xor    esi,esi
    0x2d46428: cmp    ebp,0x2
    0x2d4642b: jl     2d4647a
    0x2d4642d: mov    esi,0x2
    0x2d46432: mov    rdi,rbx
    0x2d46435: call   1ebce50 <lua_tostring(lua_State*, int)@plt>
    0x2d4643a: mov    r15,rax
    0x2d4643d: cmp    ebp,0x2
    0x2d46440: jne    2d46451
    0x2d46442: call   1f07940 <Localization::GetCurrentLanguage()@plt>
    0x2d46447: mov    rdi,rax
    0x2d4644a: call   1e13ff0 <Localization::Language::GetType() const@plt>
    0x2d4644f: jmp    2d4645e
    0x2d46451: mov    esi,0x3
    0x2d46456: mov    rdi,rbx
    0x2d46459: call   1ebce50 <lua_tostring(lua_State*, int)@plt>
    0x2d4645e: mov    rbp,rax
    0x2d46461: mov    rdi,r14
    0x2d46464: call   1e318e0 <GameCore::WorldBuilder::Mod::Manager::EditLocalizationStrings()@plt>
    0x2d46469: mov    rdi,rax
    0x2d4646c: mov    rsi,rbp
    0x2d4646f: mov    rdx,r15
    0x2d46472: call   1e94270 <GameCore::WorldBuilder::Mod::LocalizationStringTable::Remove(char const*, char const*)@plt>
    0x2d46477: movzx  esi,al
    0x2d4647a: mov    rdi,rbx
    0x2d4647d: call   1f79bd0 <lua_pushboolean(lua_State*, int)@plt>
    0x2d46482: mov    eax,0x1
    0x2d46487: add    rsp,0x8
    0x2d4648b: pop    rbx
    0x2d4648c: pop    r14
    0x2d4648e: pop    r15
    0x2d46490: pop    rbp
    0x2d46491: ret
    */
    xp2::unimplemented(0x2d46400);
}

// Linux XP2 RVA 0x2d42230
const char* IWorldBuilderModManager::GetTypeName() { return "WorldBuilderModManager"; }

// Linux XP2 RVA 0x2d464a0
void IWorldBuilderModManager::HandleMissingInstance(lua_State* L) { DefaultHandleMissingInstance(L); }

} // namespace GameCore::Lua
