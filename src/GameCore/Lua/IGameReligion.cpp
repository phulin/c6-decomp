#include "GameCore/Lua/IGameReligion.hpp"

namespace GameCore::Lua {

// Linux XP2 RVA 0x2cbec80
void IGameReligion::Register(lua_State* L) {
    if (!ms_pkInitializer) ms_pkInitializer = std::make_shared<IGameReligion>();
}

// Linux XP2 RVA 0x2cbed00
void IGameReligion::PushMethods(lua_State* L, int t) {
    GameCore::Lua::detail::setMethod(L, t, "GetReligions", lGetReligions);
    GameCore::Lua::detail::setMethod(L, t, "HasBeenFounded", lHasBeenFounded);
    GameCore::Lua::detail::setMethod(L, t, "HasBeliefEachType", lHasBeliefEachType);
    GameCore::Lua::detail::setMethod(L, t, "IsInSomePantheon", lIsInSomePantheon);
    GameCore::Lua::detail::setMethod(L, t, "IsInSomeReligion", lIsInSomeReligion);
    GameCore::Lua::detail::setMethod(L, t, "IsNewTypeForReligion", lIsNewTypeForReligion);
    GameCore::Lua::detail::setMethod(L, t, "IsTooManyForReligion", lIsTooManyForReligion);
    GameCore::Lua::detail::setMethod(L, t, "FoundPantheon", lFoundPantheon);
    GameCore::Lua::detail::setMethod(L, t, "FoundReligion", lFoundReligion);
    GameCore::Lua::detail::setMethod(L, t, "AddBelief", lAddBelief);
    GameCore::Lua::detail::setMethod(L, t, "AddBuilding", lAddBuilding);
    GameCore::Lua::detail::setMethod(L, t, "FoundPantheonHash", lFoundPantheonHash);
    GameCore::Lua::detail::setMethod(L, t, "AddBeliefHash", lAddBeliefHash);
}

// XP2 pending 0x2cbef50
int32_t IGameReligion::lGetReligions(lua_State * L) {
    /* XP2 assembly
    0x2cbef50: push   rbp
    0x2cbef51: push   r15
    0x2cbef53: push   r14
    0x2cbef55: push   r13
    0x2cbef57: push   r12
    0x2cbef59: push   rbx
    0x2cbef5a: push   rax
    0x2cbef5b: mov    rbx,rdi
    0x2cbef5e: mov    r14d,0x1
    0x2cbef64: mov    esi,0x1
    0x2cbef69: mov    edx,0x1
    0x2cbef6e: call   1fb8540 <GameCore::Lua::ScopedVirtualInstance<GameCore::Lua::IGameReligion, GameCore::Game::Religion>::GetInstance(lua_State*, int, bool)@plt>
    0x2cbef73: mov    rdi,rax
    0x2cbef76: call   1f3d1f0 <GameCore::Game::Religion::GetReligions() const@plt>
    0x2cbef7b: mov    rbp,rax
    0x2cbef7e: mov    rdi,rbp
    0x2cbef81: call   1f52610 <eastl::vector<GameCore::Game::ReligionData, eastl::allocator>::size() const@plt>
    0x2cbef86: xor    edx,edx
    0x2cbef88: mov    rdi,rbx
    0x2cbef8b: mov    esi,eax
    0x2cbef8d: call   1e658d0 <lua_createtable(lua_State*, int, int)@plt>
    0x2cbef92: mov    rdi,rbp
    0x2cbef95: call   1f267e0 <eastl::vector<GameCore::Game::ReligionData, eastl::allocator>::begin() const@plt>
    0x2cbef9a: mov    r15,rax
    0x2cbef9d: mov    rdi,rbp
    0x2cbefa0: call   1ebba80 <eastl::vector<GameCore::Game::ReligionData, eastl::allocator>::end() const@plt>
    0x2cbefa5: mov    QWORD PTR [rsp],rax
    0x2cbefa9: cmp    r15,rax
    0x2cbefac: je     2cbf0ca
    0x2cbefb2: data16 data16 data16 data16 cs nop WORD PTR [rax+rax*1+0x0]
    0x2cbefc0: xor    esi,esi
    0x2cbefc2: mov    edx,0x4
    0x2cbefc7: mov    rdi,rbx
    0x2cbefca: call   1e658d0 <lua_createtable(lua_State*, int, int)@plt>
    0x2cbefcf: mov    esi,DWORD PTR [r15]
    0x2cbefd2: mov    rdi,rbx
    0x2cbefd5: call   1f7e260 <lua_pushinteger(lua_State*, int)@plt>
    0x2cbefda: mov    esi,0xfffffffe
    0x2cbefdf: mov    rdi,rbx
    0x2cbefe2: lea    rdx,[rip+0x174f42]        # 2e33f2b <typeinfo name for std::__1::__function::__base<int (int, GameCore::Definition::Project const* const&)>+0x14b>
    0x2cbefe9: call   1f30360 <lua_setfield(lua_State*, int, char const*)@plt>
    0x2cbefee: mov    esi,DWORD PTR [r15+0x4]
    0x2cbeff2: mov    rdi,rbx
    0x2cbeff5: call   1f7e260 <lua_pushinteger(lua_State*, int)@plt>
    0x2cbeffa: mov    esi,0xfffffffe
    0x2cbefff: mov    rdi,rbx
    0x2cbf002: lea    rdx,[rip+0x293e4d]        # 2f52e56 <typeinfo name for GameCore::Game::Religion+0x1a6>
    0x2cbf009: call   1f30360 <lua_setfield(lua_State*, int, char const*)@plt>
    0x2cbf00e: lea    rdi,[r15+0x18]
    0x2cbf012: call   1f94de0 <String::Base<(String::Encoding)0>::c_str() const@plt>
    0x2cbf017: mov    rdi,rbx
    0x2cbf01a: mov    rsi,rax
    0x2cbf01d: call   1f91d40 <lua_pushstring(lua_State*, char const*)@plt>
    0x2cbf022: mov    esi,0xfffffffe
    0x2cbf027: mov    rdi,rbx
    0x2cbf02a: lea    rdx,[rip+0x250523]        # 2f0f554 <typeinfo name for GameCore::Lua::MethodWrapper<GameCore::Cache::Lua::IGameNationalParks, GameCore::Cache::Game::NationalParks>+0x154>
    0x2cbf031: call   1f30360 <lua_setfield(lua_State*, int, char const*)@plt>
    0x2cbf036: lea    r13,[r15+0x20]
    0x2cbf03a: mov    rdi,r13
    0x2cbf03d: call   1e6c270 <eastl::vector<GameCore::BeliefTypes, eastl::allocator>::size() const@plt>
    0x2cbf042: mov    ebp,eax
    0x2cbf044: xor    edx,edx
    0x2cbf046: mov    rdi,rbx
    0x2cbf049: mov    esi,ebp
    0x2cbf04b: call   1e658d0 <lua_createtable(lua_State*, int, int)@plt>
    0x2cbf050: test   ebp,ebp
    0x2cbf052: jle    2cbf08e
    0x2cbf054: xor    r12d,r12d
    0x2cbf057: nop    WORD PTR [rax+rax*1+0x0]
    0x2cbf060: mov    rdi,r13
    0x2cbf063: mov    esi,r12d
    0x2cbf066: call   1f13c00 <eastl::vector<GameCore::BeliefTypes, eastl::allocator>::operator[](unsigned int) const@plt>
    0x2cbf06b: mov    esi,DWORD PTR [rax]
    0x2cbf06d: mov    rdi,rbx
    0x2cbf070: call   1f7e260 <lua_pushinteger(lua_State*, int)@plt>
    0x2cbf075: add    r12d,0x1
    0x2cbf079: mov    esi,0xfffffffe
    0x2cbf07e: mov    rdi,rbx
    0x2cbf081: mov    edx,r12d
    0x2cbf084: call   1e68e70 <lua_rawseti(lua_State*, int, int)@plt>
    0x2cbf089: cmp    ebp,r12d
    0x2cbf08c: jne    2cbf060
    0x2cbf08e: mov    esi,0xfffffffe
    0x2cbf093: mov    rdi,rbx
    0x2cbf096: lea    rdx,[rip+0x177be4]        # 2e36c81 <typeinfo name for std::__1::__function::__maybe_derive_from_binary_function<void (GameCore::Player::Instance const*)>+0x1061>
    0x2cbf09d: call   1f30360 <lua_setfield(lua_State*, int, char const*)@plt>
    0x2cbf0a2: lea    ebp,[r14+0x1]
    0x2cbf0a6: mov    esi,0xfffffffe
    0x2cbf0ab: mov    rdi,rbx
    0x2cbf0ae: mov    edx,r14d
    0x2cbf0b1: call   1e68e70 <lua_rawseti(lua_State*, int, int)@plt>
    0x2cbf0b6: add    r15,0x90
    0x2cbf0bd: mov    r14d,ebp
    0x2cbf0c0: cmp    r15,QWORD PTR [rsp]
    0x2cbf0c4: jne    2cbefc0
    0x2cbf0ca: mov    eax,0x1
    0x2cbf0cf: add    rsp,0x8
    0x2cbf0d3: pop    rbx
    0x2cbf0d4: pop    r12
    0x2cbf0d6: pop    r13
    0x2cbf0d8: pop    r14
    0x2cbf0da: pop    r15
    0x2cbf0dc: pop    rbp
    0x2cbf0dd: ret
    */
    xp2::unimplemented(0x2cbef50);
}

// XP2 pending 0x2cbf0e0
int32_t IGameReligion::lFoundPantheonHash(lua_State * L) {
    /* XP2 assembly
    0x2cbf0e0: push   rbp
    0x2cbf0e1: push   r14
    0x2cbf0e3: push   rbx
    0x2cbf0e4: mov    rbx,rdi
    0x2cbf0e7: mov    esi,0x1
    0x2cbf0ec: mov    edx,0x1
    0x2cbf0f1: call   1fb8540 <GameCore::Lua::ScopedVirtualInstance<GameCore::Lua::IGameReligion, GameCore::Game::Religion>::GetInstance(lua_State*, int, bool)@plt>
    0x2cbf0f6: mov    r14,rax
    0x2cbf0f9: mov    esi,0x2
    0x2cbf0fe: mov    rdi,rbx
    0x2cbf101: call   1edda40 <lua_tointeger(lua_State*, int)@plt>
    0x2cbf106: mov    ebp,eax
    0x2cbf108: mov    esi,0x3
    0x2cbf10d: mov    rdi,rbx
    0x2cbf110: call   1edda40 <lua_tointeger(lua_State*, int)@plt>
    0x2cbf115: mov    ebx,eax
    0x2cbf117: call   1ea46f0 <GameCore::Definitions::GetBeliefDefinitions()@plt>
    0x2cbf11c: mov    rdi,rax
    0x2cbf11f: mov    esi,ebx
    0x2cbf121: call   1ef16b0 <GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::Belief>::Find(unsigned int) const@plt>
    0x2cbf126: mov    rdi,rax
    0x2cbf129: call   1eb8f60 <GameCore::Definition::Belief::GetCollectionIndex() const@plt>
    0x2cbf12e: cmp    eax,0xffffffff
    0x2cbf131: je     2cbf13f
    0x2cbf133: mov    rdi,r14
    0x2cbf136: mov    esi,ebp
    0x2cbf138: mov    edx,eax
    0x2cbf13a: call   1fb8bd8 <GameCore::Game::Religion::FoundPantheon(GameCore::PlayerTypes, GameCore::BeliefTypes)@plt>
    0x2cbf13f: xor    eax,eax
    0x2cbf141: pop    rbx
    0x2cbf142: pop    r14
    0x2cbf144: pop    rbp
    0x2cbf145: ret
    */
    xp2::unimplemented(0x2cbf0e0);
}

// XP2 pending 0x2cbf150
int32_t IGameReligion::lAddBeliefHash(lua_State * L) {
    /* XP2 assembly
    0x2cbf150: push   rbp
    0x2cbf151: push   r14
    0x2cbf153: push   rbx
    0x2cbf154: mov    rbx,rdi
    0x2cbf157: mov    esi,0x1
    0x2cbf15c: mov    edx,0x1
    0x2cbf161: call   1fb8540 <GameCore::Lua::ScopedVirtualInstance<GameCore::Lua::IGameReligion, GameCore::Game::Religion>::GetInstance(lua_State*, int, bool)@plt>
    0x2cbf166: mov    r14,rax
    0x2cbf169: mov    esi,0x2
    0x2cbf16e: mov    rdi,rbx
    0x2cbf171: call   1edda40 <lua_tointeger(lua_State*, int)@plt>
    0x2cbf176: mov    ebp,eax
    0x2cbf178: mov    esi,0x3
    0x2cbf17d: mov    rdi,rbx
    0x2cbf180: call   1edda40 <lua_tointeger(lua_State*, int)@plt>
    0x2cbf185: mov    ebx,eax
    0x2cbf187: call   1ea46f0 <GameCore::Definitions::GetBeliefDefinitions()@plt>
    0x2cbf18c: mov    rdi,rax
    0x2cbf18f: mov    esi,ebx
    0x2cbf191: call   1ef16b0 <GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::Belief>::Find(unsigned int) const@plt>
    0x2cbf196: mov    rdi,rax
    0x2cbf199: call   1eb8f60 <GameCore::Definition::Belief::GetCollectionIndex() const@plt>
    0x2cbf19e: cmp    eax,0xffffffff
    0x2cbf1a1: je     2cbf1af
    0x2cbf1a3: mov    rdi,r14
    0x2cbf1a6: mov    esi,ebp
    0x2cbf1a8: mov    edx,eax
    0x2cbf1aa: call   1fb8a78 <GameCore::Game::Religion::AddBelief(GameCore::PlayerTypes, GameCore::BeliefTypes)@plt>
    0x2cbf1af: xor    eax,eax
    0x2cbf1b1: pop    rbx
    0x2cbf1b2: pop    r14
    0x2cbf1b4: pop    rbp
    0x2cbf1b5: ret
    */
    xp2::unimplemented(0x2cbf150);
}

// Linux XP2 RVA 0x2cbf1c0
IGameReligion::IGameReligion() = default;

// XP2 pending 0x2cbf1e0
int32_t IGameReligion::lHasBeenFounded(lua_State * L) {
    /* XP2 assembly
    0x2cbf1e0: mov    rsi,QWORD PTR [rip+0xe4fd11]        # 3b0eef8 <GameCore::Game::Religion::HasBeenFounded(GameCore::ReligionTypes) const+0x10f8088>
    0x2cbf1e7: xor    edx,edx
    0x2cbf1e9: jmp    1f62160 <int GameCore::Lua::MethodWrapper<GameCore::Lua::IGameReligion, GameCore::Game::Religion>::BasicLuaMethod<bool, GameCore::ReligionTypes>(lua_State*, bool (GameCore::Game::Religion::*)(GameCore::ReligionTypes) const)@plt>
    */
    xp2::unimplemented(0x2cbf1e0);
}

// XP2 pending 0x2cbf1f0
int32_t IGameReligion::lHasBeliefEachType(lua_State * L) {
    /* XP2 assembly
    0x2cbf1f0: mov    rsi,QWORD PTR [rip+0xe49da1]        # 3b08f98 <GameCore::Game::Religion::HasBeliefEachType(GameCore::ReligionTypes, GameCore::PlayerTypes) const+0x10f20c8>
    0x2cbf1f7: xor    edx,edx
    0x2cbf1f9: jmp    1f2cd70 <int GameCore::Lua::MethodWrapper<GameCore::Lua::IGameReligion, GameCore::Game::Religion>::BasicLuaMethod<bool, GameCore::ReligionTypes, GameCore::PlayerTypes>(lua_State*, bool (GameCore::Game::Religion::*)(GameCore::ReligionTypes, GameCore::PlayerTypes) const)@plt>
    */
    xp2::unimplemented(0x2cbf1f0);
}

// XP2 pending 0x2cbf200
int32_t IGameReligion::lIsInSomePantheon(lua_State * L) {
    /* XP2 assembly
    0x2cbf200: mov    rsi,QWORD PTR [rip+0xe58889]        # 3b17a90 <GameCore::Game::Religion::IsInSomePantheon(GameCore::BeliefTypes) const+0x1101610>
    0x2cbf207: xor    edx,edx
    0x2cbf209: jmp    1e756c0 <int GameCore::Lua::MethodWrapper<GameCore::Lua::IGameReligion, GameCore::Game::Religion>::BasicLuaMethod<bool, GameCore::BeliefTypes>(lua_State*, bool (GameCore::Game::Religion::*)(GameCore::BeliefTypes) const)@plt>
    */
    xp2::unimplemented(0x2cbf200);
}

// XP2 pending 0x2cbf210
int32_t IGameReligion::lIsInSomeReligion(lua_State * L) {
    /* XP2 assembly
    0x2cbf210: mov    rsi,QWORD PTR [rip+0xe5a031]        # 3b19248 <GameCore::Game::Religion::IsInSomeReligion(GameCore::BeliefTypes) const+0x1102338>
    0x2cbf217: xor    edx,edx
    0x2cbf219: jmp    1e756c0 <int GameCore::Lua::MethodWrapper<GameCore::Lua::IGameReligion, GameCore::Game::Religion>::BasicLuaMethod<bool, GameCore::BeliefTypes>(lua_State*, bool (GameCore::Game::Religion::*)(GameCore::BeliefTypes) const)@plt>
    */
    xp2::unimplemented(0x2cbf210);
}

// XP2 pending 0x2cbf220
int32_t IGameReligion::lIsNewTypeForReligion(lua_State * L) {
    /* XP2 assembly
    0x2cbf220: mov    rsi,QWORD PTR [rip+0xe5d951]        # 3b1cb78 <GameCore::Game::Religion::IsNewTypeForReligion(GameCore::BeliefTypes, GameCore::ReligionTypes) const+0x1105bd8>
    0x2cbf227: xor    edx,edx
    0x2cbf229: jmp    1f13400 <int GameCore::Lua::MethodWrapper<GameCore::Lua::IGameReligion, GameCore::Game::Religion>::BasicLuaMethod<bool, GameCore::BeliefTypes, GameCore::ReligionTypes>(lua_State*, bool (GameCore::Game::Religion::*)(GameCore::BeliefTypes, GameCore::ReligionTypes) const)@plt>
    */
    xp2::unimplemented(0x2cbf220);
}

// XP2 pending 0x2cbf230
int32_t IGameReligion::lIsTooManyForReligion(lua_State * L) {
    /* XP2 assembly
    0x2cbf230: mov    rsi,QWORD PTR [rip+0xe54c91]        # 3b13ec8 <GameCore::Game::Religion::IsTooManyForReligion(GameCore::BeliefTypes, GameCore::ReligionTypes) const+0x10fce28>
    0x2cbf237: xor    edx,edx
    0x2cbf239: jmp    1f13400 <int GameCore::Lua::MethodWrapper<GameCore::Lua::IGameReligion, GameCore::Game::Religion>::BasicLuaMethod<bool, GameCore::BeliefTypes, GameCore::ReligionTypes>(lua_State*, bool (GameCore::Game::Religion::*)(GameCore::BeliefTypes, GameCore::ReligionTypes) const)@plt>
    */
    xp2::unimplemented(0x2cbf230);
}

// XP2 pending 0x2cbf240
int32_t IGameReligion::lFoundPantheon(lua_State * L) {
    /* XP2 assembly
    0x2cbf240: mov    rsi,QWORD PTR [rip+0xe4dc59]        # 3b0cea0 <GameCore::Game::Religion::FoundPantheon(GameCore::PlayerTypes, GameCore::BeliefTypes)+0x10f6c70>
    0x2cbf247: xor    edx,edx
    0x2cbf249: jmp    1ec6770 <int GameCore::Lua::MethodWrapper<GameCore::Lua::IGameReligion, GameCore::Game::Religion>::BasicLuaMethod<GameCore::PlayerTypes, GameCore::BeliefTypes>(lua_State*, void (GameCore::Game::Religion::*)(GameCore::PlayerTypes, GameCore::BeliefTypes))@plt>
    */
    xp2::unimplemented(0x2cbf240);
}

// XP2 pending 0x2cbf250
int32_t IGameReligion::lFoundReligion(lua_State * L) {
    /* XP2 assembly
    0x2cbf250: mov    rsi,QWORD PTR [rip+0xe4c4a1]        # 3b0b6f8 <GameCore::Game::Religion::FoundReligion(GameCore::PlayerTypes, GameCore::ReligionTypes, char const*)+0x10f50a8>
    0x2cbf257: xor    edx,edx
    0x2cbf259: jmp    1e91730 <int GameCore::Lua::MethodWrapper<GameCore::Lua::IGameReligion, GameCore::Game::Religion>::BasicLuaMethod<GameCore::PlayerTypes, GameCore::ReligionTypes, char const*>(lua_State*, void (GameCore::Game::Religion::*)(GameCore::PlayerTypes, GameCore::ReligionTypes, char const*))@plt>
    */
    xp2::unimplemented(0x2cbf250);
}

// XP2 pending 0x2cbf260
int32_t IGameReligion::lAddBelief(lua_State * L) {
    /* XP2 assembly
    0x2cbf260: mov    rsi,QWORD PTR [rip+0xe4b721]        # 3b0a988 <GameCore::Game::Religion::AddBelief(GameCore::PlayerTypes, GameCore::BeliefTypes)+0x10f4078>
    0x2cbf267: xor    edx,edx
    0x2cbf269: jmp    1ec6770 <int GameCore::Lua::MethodWrapper<GameCore::Lua::IGameReligion, GameCore::Game::Religion>::BasicLuaMethod<GameCore::PlayerTypes, GameCore::BeliefTypes>(lua_State*, void (GameCore::Game::Religion::*)(GameCore::PlayerTypes, GameCore::BeliefTypes))@plt>
    */
    xp2::unimplemented(0x2cbf260);
}

// XP2 pending 0x2cbf270
int32_t IGameReligion::lAddBuilding(lua_State * L) {
    /* XP2 assembly
    0x2cbf270: mov    rsi,QWORD PTR [rip+0xe5cb29]        # 3b1bda0 <GameCore::Game::Religion::AddBuilding(GameCore::ReligionTypes, GameCore::BuildingTypes)+0x11050e0>
    0x2cbf277: xor    edx,edx
    0x2cbf279: jmp    1ec3200 <int GameCore::Lua::MethodWrapper<GameCore::Lua::IGameReligion, GameCore::Game::Religion>::BasicLuaMethod<GameCore::ReligionTypes, GameCore::BuildingTypes>(lua_State*, void (GameCore::Game::Religion::*)(GameCore::ReligionTypes, GameCore::BuildingTypes))@plt>
    */
    xp2::unimplemented(0x2cbf270);
}

} // namespace GameCore::Lua
