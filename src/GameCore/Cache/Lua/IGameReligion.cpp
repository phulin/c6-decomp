#include "GameCore/Cache/Lua/IGameReligion.hpp"

namespace GameCore::Cache::Lua {

// Linux XP2 RVA 0x27960e0
void IGameReligion::Register(lua_State* L) {
    if (!ms_pkInitializer) ms_pkInitializer = std::make_shared<IGameReligion>();
}

// Linux XP2 RVA 0x2796160
void IGameReligion::PushMethods(lua_State* L, int t) {
    GameCore::Lua::detail::setMethod(L, t, "GetReligions", lGetReligions);
    GameCore::Lua::detail::setMethod(L, t, "HasBeenFounded", lHasBeenFounded);
    GameCore::Lua::detail::setMethod(L, t, "HasBeliefEachType", lHasBeliefEachType);
    GameCore::Lua::detail::setMethod(L, t, "IsInSomePantheon", lIsInSomePantheon);
    GameCore::Lua::detail::setMethod(L, t, "IsInSomeReligion", lIsInSomeReligion);
    GameCore::Lua::detail::setMethod(L, t, "IsNewTypeForReligion", lIsNewTypeForReligion);
    GameCore::Lua::detail::setMethod(L, t, "IsTooManyForReligion", lIsTooManyForReligion);
    GameCore::Lua::detail::setMethod(L, t, "GetMinimumFaithNextPantheon", lGetMinimumFaithNextPantheon);
    GameCore::Lua::detail::setMethod(L, t, "GetName", lGetName);
}

// XP2 pending 0x2796300
int32_t IGameReligion::lGetReligions(lua_State * L) {
    /* XP2 assembly
    0x2796300: push   rbp
    0x2796301: push   r15
    0x2796303: push   r14
    0x2796305: push   r13
    0x2796307: push   r12
    0x2796309: push   rbx
    0x279630a: sub    rsp,0x28
    0x279630e: mov    rbx,rdi
    0x2796311: mov    esi,0x1
    0x2796316: mov    edx,0x1
    0x279631b: call   1e9c7e0 <GameCore::Lua::ScopedVirtualInstance<GameCore::Cache::Lua::IGameReligion, GameCore::Cache::Game::Religion>::GetInstance(lua_State*, int, bool)@plt>
    0x2796320: mov    rbp,rax
    0x2796323: lea    r14,[rsp+0x8]
    0x2796328: mov    rdi,r14
    0x279632b: call   1f83000 <eastl::vector<GameCore::GameReligion::Reflection::ReligionEntry1, eastl::allocator>::vector()@plt>
    0x2796330: mov    rdi,rbp
    0x2796333: mov    rsi,r14
    0x2796336: call   1ee1410 <GameCore::Cache::Game::Religion::GetReligions(eastl::vector<GameCore::GameReligion::Reflection::ReligionEntry1, eastl::allocator>&) const@plt>
    0x279633b: lea    rdi,[rsp+0x8]
    0x2796340: call   1e1f210 <eastl::vector<GameCore::GameReligion::Reflection::ReligionEntry1, eastl::allocator>::size() const@plt>
    0x2796345: xor    edx,edx
    0x2796347: mov    rdi,rbx
    0x279634a: mov    esi,eax
    0x279634c: call   1e658d0 <lua_createtable(lua_State*, int, int)@plt>
    0x2796351: lea    rbp,[rsp+0x8]
    0x2796356: mov    rdi,rbp
    0x2796359: call   1eab8c0 <eastl::vector<GameCore::GameReligion::Reflection::ReligionEntry1, eastl::allocator>::begin()@plt>
    0x279635e: mov    r14,rax
    0x2796361: mov    rdi,rbp
    0x2796364: call   1f5f470 <eastl::vector<GameCore::GameReligion::Reflection::ReligionEntry1, eastl::allocator>::end()@plt>
    0x2796369: mov    rbp,rax
    0x279636c: cmp    r14,rbp
    0x279636f: je     2796496
    0x2796375: mov    r15d,0x1
    0x279637b: lea    r12,[rip+0x69dba9]        # 2e33f2b <typeinfo name for std::__1::__function::__base<int (int, GameCore::Definition::Project const* const&)>+0x14b>
    0x2796382: lea    r13,[rip+0x7bcacd]        # 2f52e56 <typeinfo name for GameCore::Game::Religion+0x1a6>
    0x2796389: xor    esi,esi
    0x279638b: mov    edx,0x4
    0x2796390: mov    rdi,rbx
    0x2796393: call   1e658d0 <lua_createtable(lua_State*, int, int)@plt>
    0x2796398: mov    esi,DWORD PTR [r14]
    0x279639b: mov    rdi,rbx
    0x279639e: call   1f7e260 <lua_pushinteger(lua_State*, int)@plt>
    0x27963a3: mov    esi,0xfffffffe
    0x27963a8: mov    rdi,rbx
    0x27963ab: mov    rdx,r12
    0x27963ae: call   1f30360 <lua_setfield(lua_State*, int, char const*)@plt>
    0x27963b3: mov    esi,DWORD PTR [r14+0x4]
    0x27963b7: mov    rdi,rbx
    0x27963ba: call   1f7e260 <lua_pushinteger(lua_State*, int)@plt>
    0x27963bf: mov    esi,0xfffffffe
    0x27963c4: mov    rdi,rbx
    0x27963c7: mov    rdx,r13
    0x27963ca: call   1f30360 <lua_setfield(lua_State*, int, char const*)@plt>
    0x27963cf: lea    rdi,[r14+0x10]
    0x27963d3: call   1f94de0 <String::Base<(String::Encoding)0>::c_str() const@plt>
    0x27963d8: mov    rdi,rbx
    0x27963db: mov    rsi,rax
    0x27963de: call   1f91d40 <lua_pushstring(lua_State*, char const*)@plt>
    0x27963e3: mov    esi,0xfffffffe
    0x27963e8: mov    rdi,rbx
    0x27963eb: lea    rdx,[rip+0x779162]        # 2f0f554 <typeinfo name for GameCore::Lua::MethodWrapper<GameCore::Cache::Lua::IGameNationalParks, GameCore::Cache::Game::NationalParks>+0x154>
    0x27963f2: call   1f30360 <lua_setfield(lua_State*, int, char const*)@plt>
    0x27963f7: lea    r13,[r14+0x18]
    0x27963fb: mov    rdi,r13
    0x27963fe: call   1e6c270 <eastl::vector<GameCore::BeliefTypes, eastl::allocator>::size() const@plt>
    0x2796403: mov    r12d,eax
    0x2796406: xor    edx,edx
    0x2796408: mov    rdi,rbx
    0x279640b: mov    esi,r12d
    0x279640e: call   1e658d0 <lua_createtable(lua_State*, int, int)@plt>
    0x2796413: mov    DWORD PTR [rsp+0x4],r15d
    0x2796418: test   r12d,r12d
    0x279641b: jle    279644e
    0x279641d: xor    r15d,r15d
    0x2796420: mov    rdi,r13
    0x2796423: mov    esi,r15d
    0x2796426: call   1f13c00 <eastl::vector<GameCore::BeliefTypes, eastl::allocator>::operator[](unsigned int) const@plt>
    0x279642b: mov    esi,DWORD PTR [rax]
    0x279642d: mov    rdi,rbx
    0x2796430: call   1f7e260 <lua_pushinteger(lua_State*, int)@plt>
    0x2796435: add    r15d,0x1
    0x2796439: mov    esi,0xfffffffe
    0x279643e: mov    rdi,rbx
    0x2796441: mov    edx,r15d
    0x2796444: call   1e68e70 <lua_rawseti(lua_State*, int, int)@plt>
    0x2796449: cmp    r15d,r12d
    0x279644c: jl     2796420
    0x279644e: mov    esi,0xfffffffe
    0x2796453: mov    rdi,rbx
    0x2796456: lea    rdx,[rip+0x6a0824]        # 2e36c81 <typeinfo name for std::__1::__function::__maybe_derive_from_binary_function<void (GameCore::Player::Instance const*)>+0x1061>
    0x279645d: call   1f30360 <lua_setfield(lua_State*, int, char const*)@plt>
    0x2796462: mov    r15d,DWORD PTR [rsp+0x4]
    0x2796467: mov    esi,0xfffffffe
    0x279646c: mov    rdi,rbx
    0x279646f: mov    edx,r15d
    0x2796472: call   1e68e70 <lua_rawseti(lua_State*, int, int)@plt>
    0x2796477: add    r15d,0x1
    0x279647b: add    r14,0x38
    0x279647f: cmp    r14,rbp
    0x2796482: lea    r12,[rip+0x69daa2]        # 2e33f2b <typeinfo name for std::__1::__function::__base<int (int, GameCore::Definition::Project const* const&)>+0x14b>
    0x2796489: lea    r13,[rip+0x7bc9c6]        # 2f52e56 <typeinfo name for GameCore::Game::Religion+0x1a6>
    0x2796490: jne    2796389
    0x2796496: lea    rdi,[rsp+0x8]
    0x279649b: call   1e91c60 <eastl::vector<GameCore::GameReligion::Reflection::ReligionEntry1, eastl::allocator>::~vector()@plt>
    0x27964a0: mov    eax,0x1
    0x27964a5: add    rsp,0x28
    0x27964a9: pop    rbx
    0x27964aa: pop    r12
    0x27964ac: pop    r13
    0x27964ae: pop    r14
    0x27964b0: pop    r15
    0x27964b2: pop    rbp
    0x27964b3: ret
    0x27964b4: jmp    27964ba
    0x27964b6: jmp    27964ba
    0x27964b8: jmp    27964ba
    0x27964ba: mov    rbx,rax
    0x27964bd: lea    rdi,[rsp+0x8]
    0x27964c2: call   1e91c60 <eastl::vector<GameCore::GameReligion::Reflection::ReligionEntry1, eastl::allocator>::~vector()@plt>
    0x27964c7: mov    rdi,rbx
    0x27964ca: call   1f76d40 <_Unwind_Resume@plt>
    */
    xp2::unimplemented(0x2796300);
}

// XP2 pending 0x27964d0
int32_t IGameReligion::lGetName(lua_State * L) {
    /* XP2 assembly
    0x27964d0: push   r15
    0x27964d2: push   r14
    0x27964d4: push   rbx
    0x27964d5: sub    rsp,0x80
    0x27964dc: mov    rbx,rdi
    0x27964df: mov    esi,0x1
    0x27964e4: mov    edx,0x1
    0x27964e9: call   1e9c7e0 <GameCore::Lua::ScopedVirtualInstance<GameCore::Cache::Lua::IGameReligion, GameCore::Cache::Game::Religion>::GetInstance(lua_State*, int, bool)@plt>
    0x27964ee: mov    r14,rax
    0x27964f1: mov    esi,0x2
    0x27964f6: mov    rdi,rbx
    0x27964f9: call   1edda40 <lua_tointeger(lua_State*, int)@plt>
    0x27964fe: cmp    eax,0xffffffff
    0x2796501: je     2796530
    0x2796503: mov    r15,rsp
    0x2796506: mov    rdi,r15
    0x2796509: mov    rsi,r14
    0x279650c: mov    edx,eax
    0x279650e: call   1e35a20 <GameCore::Cache::Game::Religion::GetName(GameCore::ReligionTypes) const@plt>
    0x2796513: mov    rdi,r15
    0x2796516: call   1e68110 <Localization::String::toUTF8()@plt>
    0x279651b: mov    rdi,rbx
    0x279651e: mov    rsi,rax
    0x2796521: call   1f91d40 <lua_pushstring(lua_State*, char const*)@plt>
    0x2796526: mov    rdi,rsp
    0x2796529: call   1e2f960 <Localization::String::~String()@plt>
    0x279652e: jmp    279653f
    0x2796530: lea    rsi,[rip+0x66681b]        # 2dfcd52 <typeinfo name for GameCore::AI::CityBuild::CalculateYields()::$_8+0x582>
    0x2796537: mov    rdi,rbx
    0x279653a: call   1f91d40 <lua_pushstring(lua_State*, char const*)@plt>
    0x279653f: mov    eax,0x1
    0x2796544: add    rsp,0x80
    0x279654b: pop    rbx
    0x279654c: pop    r14
    0x279654e: pop    r15
    0x2796550: ret
    0x2796551: mov    rbx,rax
    0x2796554: mov    rdi,rsp
    0x2796557: call   1e2f960 <Localization::String::~String()@plt>
    0x279655c: mov    rdi,rbx
    0x279655f: call   1f76d40 <_Unwind_Resume@plt>
    */
    xp2::unimplemented(0x27964d0);
}

// Linux XP2 RVA 0x2796570
IGameReligion::IGameReligion() = default;

// XP2 pending 0x2796590
int32_t IGameReligion::lHasBeenFounded(lua_State * L) {
    /* XP2 assembly
    0x2796590: mov    rsi,QWORD PTR [rip+0x1375199]        # 3b0b730 <GameCore::Cache::Game::Religion::HasBeenFounded(GameCore::ReligionTypes) const+0x13a47d0>
    0x2796597: xor    edx,edx
    0x2796599: jmp    1e212b0 <int GameCore::Lua::MethodWrapper<GameCore::Cache::Lua::IGameReligion, GameCore::Cache::Game::Religion>::BasicLuaMethod<bool, GameCore::ReligionTypes>(lua_State*, bool (GameCore::Cache::Game::Religion::*)(GameCore::ReligionTypes) const)@plt>
    */
    xp2::unimplemented(0x2796590);
}

// XP2 pending 0x27965a0
int32_t IGameReligion::lHasBeliefEachType(lua_State * L) {
    /* XP2 assembly
    0x27965a0: mov    rsi,QWORD PTR [rip+0x137f789]        # 3b15d30 <GameCore::Cache::Game::Religion::HasBeliefEachType(GameCore::ReligionTypes, GameCore::PlayerTypes) const+0x13aedb0>
    0x27965a7: xor    edx,edx
    0x27965a9: jmp    1e2f3f0 <int GameCore::Lua::MethodWrapper<GameCore::Cache::Lua::IGameReligion, GameCore::Cache::Game::Religion>::BasicLuaMethod<bool, GameCore::ReligionTypes, GameCore::PlayerTypes>(lua_State*, bool (GameCore::Cache::Game::Religion::*)(GameCore::ReligionTypes, GameCore::PlayerTypes) const)@plt>
    */
    xp2::unimplemented(0x27965a0);
}

// XP2 pending 0x27965b0
int32_t IGameReligion::lIsInSomePantheon(lua_State * L) {
    /* XP2 assembly
    0x27965b0: mov    rsi,QWORD PTR [rip+0x1389281]        # 3b1f838 <GameCore::Cache::Game::Religion::IsInSomePantheon(GameCore::BeliefTypes) const+0x13b8898>
    0x27965b7: xor    edx,edx
    0x27965b9: jmp    1f631a0 <int GameCore::Lua::MethodWrapper<GameCore::Cache::Lua::IGameReligion, GameCore::Cache::Game::Religion>::BasicLuaMethod<bool, GameCore::BeliefTypes>(lua_State*, bool (GameCore::Cache::Game::Religion::*)(GameCore::BeliefTypes) const)@plt>
    */
    xp2::unimplemented(0x27965b0);
}

// XP2 pending 0x27965c0
int32_t IGameReligion::lIsInSomeReligion(lua_State * L) {
    /* XP2 assembly
    0x27965c0: mov    rsi,QWORD PTR [rip+0x1380ab1]        # 3b17078 <GameCore::Cache::Game::Religion::IsInSomeReligion(GameCore::BeliefTypes) const+0x13b00b8>
    0x27965c7: xor    edx,edx
    0x27965c9: jmp    1f631a0 <int GameCore::Lua::MethodWrapper<GameCore::Cache::Lua::IGameReligion, GameCore::Cache::Game::Religion>::BasicLuaMethod<bool, GameCore::BeliefTypes>(lua_State*, bool (GameCore::Cache::Game::Religion::*)(GameCore::BeliefTypes) const)@plt>
    */
    xp2::unimplemented(0x27965c0);
}

// XP2 pending 0x27965d0
int32_t IGameReligion::lIsNewTypeForReligion(lua_State * L) {
    /* XP2 assembly
    0x27965d0: mov    rsi,QWORD PTR [rip+0x137e4d9]        # 3b14ab0 <GameCore::Cache::Game::Religion::IsNewTypeForReligion(GameCore::BeliefTypes, GameCore::ReligionTypes) const+0x13ada60>
    0x27965d7: xor    edx,edx
    0x27965d9: jmp    1e992c0 <int GameCore::Lua::MethodWrapper<GameCore::Cache::Lua::IGameReligion, GameCore::Cache::Game::Religion>::BasicLuaMethod<bool, GameCore::BeliefTypes, GameCore::ReligionTypes>(lua_State*, bool (GameCore::Cache::Game::Religion::*)(GameCore::BeliefTypes, GameCore::ReligionTypes) const)@plt>
    */
    xp2::unimplemented(0x27965d0);
}

// XP2 pending 0x27965e0
int32_t IGameReligion::lIsTooManyForReligion(lua_State * L) {
    /* XP2 assembly
    0x27965e0: mov    rsi,QWORD PTR [rip+0x13782e1]        # 3b0e8c8 <GameCore::Cache::Game::Religion::IsTooManyForReligion(GameCore::BeliefTypes, GameCore::ReligionTypes) const+0x13a7858>
    0x27965e7: xor    edx,edx
    0x27965e9: jmp    1e992c0 <int GameCore::Lua::MethodWrapper<GameCore::Cache::Lua::IGameReligion, GameCore::Cache::Game::Religion>::BasicLuaMethod<bool, GameCore::BeliefTypes, GameCore::ReligionTypes>(lua_State*, bool (GameCore::Cache::Game::Religion::*)(GameCore::BeliefTypes, GameCore::ReligionTypes) const)@plt>
    */
    xp2::unimplemented(0x27965e0);
}

// XP2 pending 0x27965f0
int32_t IGameReligion::lGetMinimumFaithNextPantheon(lua_State * L) {
    /* XP2 assembly
    0x27965f0: mov    rsi,QWORD PTR [rip+0x138b3a1]        # 3b21998 <GameCore::Cache::Game::Religion::GetMinimumFaithNextPantheon() const+0x13ba908>
    0x27965f7: xor    edx,edx
    0x27965f9: jmp    1e18860 <int GameCore::Lua::MethodWrapper<GameCore::Cache::Lua::IGameReligion, GameCore::Cache::Game::Religion>::BasicLuaMethod<int>(lua_State*, int (GameCore::Cache::Game::Religion::*)() const)@plt>
    */
    xp2::unimplemented(0x27965f0);
}

// Linux XP2 RVA 0x278b250
const char* IGameReligion::GetTypeName() { return "CacheGameReligion"; }

// Linux XP2 RVA 0x2796150
void IGameReligion::HandleMissingInstance(lua_State* L) { DefaultHandleMissingInstance(L); }

} // namespace GameCore::Cache::Lua
