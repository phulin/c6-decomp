#include "GameCore/Cache/Lua/ICityDistricts.hpp"

namespace GameCore::Cache::Lua {

// Linux XP2 RVA 0x277a070
void ICityDistricts::Register(lua_State* L) {
    if (!ms_pkInitializer) ms_pkInitializer = std::make_shared<ICityDistricts>();
}

// Linux XP2 RVA 0x277a0f0
void ICityDistricts::PushMethods(lua_State* L, int t) {
    lua_pushcclosure(L, lMembersAux, 0);
    GameCore::Lua::detail::setMethod(L, t, "Members", lMembers, 1);
    GameCore::Lua::detail::setMethod(L, t, "GetCount", lGetCount);
    GameCore::Lua::detail::setMethod(L, t, "FindID", lFindID);
    GameCore::Lua::detail::setMethod(L, t, "HasDistrict", lHasDistrict);
    GameCore::Lua::detail::setMethod(L, t, "GetDistrict", lGetDistrict);
    GameCore::Lua::detail::setMethod(L, t, "GetNumZonedDistrictsRequiringPopulation", lGetNumZonedDistrictsRequiringPopulation);
    GameCore::Lua::detail::setMethod(L, t, "GetNumAllowedDistrictsRequiringPopulation", lGetNumAllowedDistrictsRequiringPopulation);
    GameCore::Lua::detail::setMethod(L, t, "IsComplete", lIsComplete);
    GameCore::Lua::detail::setMethod(L, t, "IsPillaged", lIsPillaged);
    GameCore::Lua::detail::setMethod(L, t, "IsContaminated", lIsContaminated);
    GameCore::Lua::detail::setMethod(L, t, "GetNumDistricts", lGetNumDistricts);
}

// XP2 pending 0x277a300
int32_t ICityDistricts::lMembersAux(lua_State * L) {
    /* XP2 assembly
    0x277a300: push   rbp
    0x277a301: push   r15
    0x277a303: push   r14
    0x277a305: push   rbx
    0x277a306: push   rax
    0x277a307: mov    r14,rdi
    0x277a30a: mov    esi,0x1
    0x277a30f: mov    edx,0x1
    0x277a314: call   1f069a0 <GameCore::Lua::ScopedVirtualInstance<GameCore::Cache::Lua::ICityDistricts, GameCore::Cache::City::Districts>::GetInstance(lua_State*, int, bool)@plt>
    0x277a319: mov    rbx,rax
    0x277a31c: mov    esi,0x2
    0x277a321: mov    rdi,r14
    0x277a324: call   1edda40 <lua_tointeger(lua_State*, int)@plt>
    0x277a329: mov    ebp,eax
    0x277a32b: mov    rdi,rbx
    0x277a32e: call   1e2a420 <GameCore::Cache::City::Districts::GetList() const@plt>
    0x277a333: mov    rdi,rax
    0x277a336: call   1f581d0 <Types::Vector<unsigned int, Types::LinearAlloc::Default<1u, 0u> >::size() const@plt>
    0x277a33b: xor    r15d,r15d
    0x277a33e: cmp    ebp,eax
    0x277a340: jge    277a385
    0x277a342: mov    rdi,rbx
    0x277a345: call   1e2a420 <GameCore::Cache::City::Districts::GetList() const@plt>
    0x277a34a: movsxd rsi,ebp
    0x277a34d: mov    rdi,rax
    0x277a350: call   1fa6f50 <Types::Vector<unsigned int, Types::LinearAlloc::Default<1u, 0u> >::operator[](unsigned long) const@plt>
    0x277a355: mov    esi,DWORD PTR [rax]
    0x277a357: mov    rdi,rbx
    0x277a35a: call   1fb58e0 <GameCore::Cache::City::Districts::Find(unsigned int) const@plt>
    0x277a35f: mov    rbx,rax
    0x277a362: test   rbx,rbx
    0x277a365: je     277a385
    0x277a367: add    ebp,0x1
    0x277a36a: mov    rdi,r14
    0x277a36d: mov    esi,ebp
    0x277a36f: call   1f7e260 <lua_pushinteger(lua_State*, int)@plt>
    0x277a374: mov    rdi,r14
    0x277a377: mov    rsi,rbx
    0x277a37a: call   1e44000 <GameCore::Lua::ScopedVirtualInstance<GameCore::Cache::Lua::IDistrict, GameCore::Cache::District::Instance>::Push(lua_State*, GameCore::Cache::District::Instance*)@plt>
    0x277a37f: mov    r15d,0x2
    0x277a385: mov    eax,r15d
    0x277a388: add    rsp,0x8
    0x277a38c: pop    rbx
    0x277a38d: pop    r14
    0x277a38f: pop    r15
    0x277a391: pop    rbp
    0x277a392: ret
    */
    xp2::unimplemented(0x277a300);
}

// XP2 pending 0x277a3a0
int32_t ICityDistricts::lMembers(lua_State * L) {
    /* XP2 assembly
    0x277a3a0: push   rbx
    0x277a3a1: mov    rbx,rdi
    0x277a3a4: mov    esi,0xffffd8ed
    0x277a3a9: call   1e46800 <lua_pushvalue(lua_State*, int)@plt>
    0x277a3ae: mov    esi,0x1
    0x277a3b3: mov    rdi,rbx
    0x277a3b6: call   1e46800 <lua_pushvalue(lua_State*, int)@plt>
    0x277a3bb: xor    esi,esi
    0x277a3bd: mov    rdi,rbx
    0x277a3c0: call   1f7e260 <lua_pushinteger(lua_State*, int)@plt>
    0x277a3c5: mov    eax,0x3
    0x277a3ca: pop    rbx
    0x277a3cb: ret
    */
    xp2::unimplemented(0x277a3a0);
}

// XP2 pending 0x277a3d0
int32_t ICityDistricts::lGetCount(lua_State * L) {
    /* XP2 assembly
    0x277a3d0: push   rbx
    0x277a3d1: mov    rbx,rdi
    0x277a3d4: mov    esi,0x1
    0x277a3d9: mov    edx,0x1
    0x277a3de: call   1f069a0 <GameCore::Lua::ScopedVirtualInstance<GameCore::Cache::Lua::ICityDistricts, GameCore::Cache::City::Districts>::GetInstance(lua_State*, int, bool)@plt>
    0x277a3e3: mov    rdi,rax
    0x277a3e6: call   1e2a420 <GameCore::Cache::City::Districts::GetList() const@plt>
    0x277a3eb: mov    rdi,rax
    0x277a3ee: call   1f581d0 <Types::Vector<unsigned int, Types::LinearAlloc::Default<1u, 0u> >::size() const@plt>
    0x277a3f3: mov    rdi,rbx
    0x277a3f6: mov    esi,eax
    0x277a3f8: call   1f7e260 <lua_pushinteger(lua_State*, int)@plt>
    0x277a3fd: mov    eax,0x1
    0x277a402: pop    rbx
    0x277a403: ret
    */
    xp2::unimplemented(0x277a3d0);
}

// XP2 pending 0x277a410
int32_t ICityDistricts::lFindID(lua_State * L) {
    /* XP2 assembly
    0x277a410: push   r14
    0x277a412: push   rbx
    0x277a413: push   rax
    0x277a414: mov    rbx,rdi
    0x277a417: mov    esi,0x1
    0x277a41c: mov    edx,0x1
    0x277a421: call   1f069a0 <GameCore::Lua::ScopedVirtualInstance<GameCore::Cache::Lua::ICityDistricts, GameCore::Cache::City::Districts>::GetInstance(lua_State*, int, bool)@plt>
    0x277a426: mov    r14,rax
    0x277a429: mov    esi,0x2
    0x277a42e: mov    rdi,rbx
    0x277a431: call   1edda40 <lua_tointeger(lua_State*, int)@plt>
    0x277a436: mov    rdi,r14
    0x277a439: mov    esi,eax
    0x277a43b: call   1fb58e0 <GameCore::Cache::City::Districts::Find(unsigned int) const@plt>
    0x277a440: mov    rdi,rbx
    0x277a443: mov    rsi,rax
    0x277a446: call   1e44000 <GameCore::Lua::ScopedVirtualInstance<GameCore::Cache::Lua::IDistrict, GameCore::Cache::District::Instance>::Push(lua_State*, GameCore::Cache::District::Instance*)@plt>
    0x277a44b: mov    eax,0x1
    0x277a450: add    rsp,0x8
    0x277a454: pop    rbx
    0x277a455: pop    r14
    0x277a457: ret
    */
    xp2::unimplemented(0x277a410);
}

// XP2 pending 0x277a460
int32_t ICityDistricts::lGetDistrict(lua_State * L) {
    /* XP2 assembly
    0x277a460: push   rbp
    0x277a461: push   r14
    0x277a463: push   rbx
    0x277a464: mov    rbx,rdi
    0x277a467: mov    esi,0x1
    0x277a46c: mov    edx,0x1
    0x277a471: call   1f069a0 <GameCore::Lua::ScopedVirtualInstance<GameCore::Cache::Lua::ICityDistricts, GameCore::Cache::City::Districts>::GetInstance(lua_State*, int, bool)@plt>
    0x277a476: mov    r14,rax
    0x277a479: mov    esi,0x2
    0x277a47e: mov    rdi,rbx
    0x277a481: call   1e92080 <GameCore::Cache::Lua::Utility::GetTypeHash(lua_State*, int)@plt>
    0x277a486: mov    ebp,eax
    0x277a488: call   1f23800 <GameCore::Definitions::GetDistrictDefinitions()@plt>
    0x277a48d: mov    rdi,rax
    0x277a490: mov    esi,ebp
    0x277a492: call   1e008d0 <GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::District>::Find(unsigned int) const@plt>
    0x277a497: test   rax,rax
    0x277a49a: je     277a4bb
    0x277a49c: mov    rdi,rax
    0x277a49f: call   1f3df00 <GameCore::Definition::District::GetCollectionIndex() const@plt>
    0x277a4a4: mov    rdi,r14
    0x277a4a7: mov    esi,eax
    0x277a4a9: call   1f74d00 <GameCore::Cache::City::Districts::GetDistrict(GameCore::DistrictTypes) const@plt>
    0x277a4ae: mov    rdi,rbx
    0x277a4b1: mov    rsi,rax
    0x277a4b4: call   1e44000 <GameCore::Lua::ScopedVirtualInstance<GameCore::Cache::Lua::IDistrict, GameCore::Cache::District::Instance>::Push(lua_State*, GameCore::Cache::District::Instance*)@plt>
    0x277a4b9: jmp    277a4c3
    0x277a4bb: mov    rdi,rbx
    0x277a4be: call   1eea980 <lua_pushnil(lua_State*)@plt>
    0x277a4c3: mov    eax,0x1
    0x277a4c8: pop    rbx
    0x277a4c9: pop    r14
    0x277a4cb: pop    rbp
    0x277a4cc: ret
    */
    xp2::unimplemented(0x277a460);
}

// XP2 pending 0x277a4d0
int32_t ICityDistricts::lIsComplete(lua_State * L) {
    /* XP2 assembly
    0x277a4d0: push   rbp
    0x277a4d1: push   r14
    0x277a4d3: push   rbx
    0x277a4d4: mov    rbx,rdi
    0x277a4d7: mov    esi,0x1
    0x277a4dc: mov    edx,0x1
    0x277a4e1: call   1f069a0 <GameCore::Lua::ScopedVirtualInstance<GameCore::Cache::Lua::ICityDistricts, GameCore::Cache::City::Districts>::GetInstance(lua_State*, int, bool)@plt>
    0x277a4e6: mov    r14,rax
    0x277a4e9: mov    esi,0x2
    0x277a4ee: mov    rdi,rbx
    0x277a4f1: call   1edda40 <lua_tointeger(lua_State*, int)@plt>
    0x277a4f6: mov    ebp,eax
    0x277a4f8: mov    esi,0x3
    0x277a4fd: mov    rdi,rbx
    0x277a500: call   1eb9780 <lua_isnumber(lua_State*, int)@plt>
    0x277a505: test   eax,eax
    0x277a507: je     277a51a
    0x277a509: mov    esi,0x3
    0x277a50e: mov    rdi,rbx
    0x277a511: call   1edda40 <lua_tointeger(lua_State*, int)@plt>
    0x277a516: mov    edx,eax
    0x277a518: jmp    277a51f
    0x277a51a: mov    edx,0xffffffff
    0x277a51f: mov    rdi,r14
    0x277a522: mov    esi,ebp
    0x277a524: call   1e3b9a0 <GameCore::Cache::City::Districts::IsComplete(GameCore::DistrictTypes, int) const@plt>
    0x277a529: movzx  esi,al
    0x277a52c: mov    rdi,rbx
    0x277a52f: call   1f79bd0 <lua_pushboolean(lua_State*, int)@plt>
    0x277a534: mov    eax,0x1
    0x277a539: pop    rbx
    0x277a53a: pop    r14
    0x277a53c: pop    rbp
    0x277a53d: ret
    */
    xp2::unimplemented(0x277a4d0);
}

// XP2 pending 0x277a540
int32_t ICityDistricts::lIsPillaged(lua_State * L) {
    /* XP2 assembly
    0x277a540: push   rbp
    0x277a541: push   r14
    0x277a543: push   rbx
    0x277a544: mov    rbx,rdi
    0x277a547: mov    esi,0x1
    0x277a54c: mov    edx,0x1
    0x277a551: call   1f069a0 <GameCore::Lua::ScopedVirtualInstance<GameCore::Cache::Lua::ICityDistricts, GameCore::Cache::City::Districts>::GetInstance(lua_State*, int, bool)@plt>
    0x277a556: mov    r14,rax
    0x277a559: mov    esi,0x2
    0x277a55e: mov    rdi,rbx
    0x277a561: call   1edda40 <lua_tointeger(lua_State*, int)@plt>
    0x277a566: mov    ebp,eax
    0x277a568: mov    esi,0x3
    0x277a56d: mov    rdi,rbx
    0x277a570: call   1eb9780 <lua_isnumber(lua_State*, int)@plt>
    0x277a575: test   eax,eax
    0x277a577: je     277a58a
    0x277a579: mov    esi,0x3
    0x277a57e: mov    rdi,rbx
    0x277a581: call   1edda40 <lua_tointeger(lua_State*, int)@plt>
    0x277a586: mov    edx,eax
    0x277a588: jmp    277a58f
    0x277a58a: mov    edx,0xffffffff
    0x277a58f: mov    rdi,r14
    0x277a592: mov    esi,ebp
    0x277a594: call   1f49060 <GameCore::Cache::City::Districts::IsPillaged(GameCore::DistrictTypes, int) const@plt>
    0x277a599: movzx  esi,al
    0x277a59c: mov    rdi,rbx
    0x277a59f: call   1f79bd0 <lua_pushboolean(lua_State*, int)@plt>
    0x277a5a4: mov    eax,0x1
    0x277a5a9: pop    rbx
    0x277a5aa: pop    r14
    0x277a5ac: pop    rbp
    0x277a5ad: ret
    */
    xp2::unimplemented(0x277a540);
}

// Linux XP2 RVA 0x277a5b0
ICityDistricts::ICityDistricts() = default;

// XP2 pending 0x277a5d0
int32_t ICityDistricts::lHasDistrict(lua_State * L) {
    /* XP2 assembly
    0x277a5d0: mov    rsi,QWORD PTR [rip+0x138c959]        # 3b06f30 <GameCore::Cache::City::Districts::HasDistrict(GameCore::DistrictTypes, bool, bool) const+0x13f16e0>
    0x277a5d7: xor    edx,edx
    0x277a5d9: jmp    1e8d9d0 <int GameCore::Lua::MethodWrapper<GameCore::Cache::Lua::ICityDistricts, GameCore::Cache::City::Districts>::BasicLuaMethod<bool, GameCore::DistrictTypes, bool, bool>(lua_State*, bool (GameCore::Cache::City::Districts::*)(GameCore::DistrictTypes, bool, bool) const)@plt>
    */
    xp2::unimplemented(0x277a5d0);
}

// XP2 pending 0x277a5e0
int32_t ICityDistricts::lGetNumZonedDistrictsRequiringPopulation(lua_State * L) {
    /* XP2 assembly
    0x277a5e0: mov    rsi,QWORD PTR [rip+0x13a2561]        # 3b1cb48 <GameCore::Cache::City::Districts::GetNumZonedDistrictsRequiringPopulation() const+0x1406ee8>
    0x277a5e7: xor    edx,edx
    0x277a5e9: jmp    1e60260 <int GameCore::Lua::MethodWrapper<GameCore::Cache::Lua::ICityDistricts, GameCore::Cache::City::Districts>::BasicLuaMethod<int>(lua_State*, int (GameCore::Cache::City::Districts::*)() const)@plt>
    */
    xp2::unimplemented(0x277a5e0);
}

// XP2 pending 0x277a5f0
int32_t ICityDistricts::lGetNumAllowedDistrictsRequiringPopulation(lua_State * L) {
    /* XP2 assembly
    0x277a5f0: mov    rsi,QWORD PTR [rip+0x13a7471]        # 3b21a68 <GameCore::Cache::City::Districts::GetNumAllowedDistrictsRequiringPopulation() const+0x140bdf8>
    0x277a5f7: xor    edx,edx
    0x277a5f9: jmp    1e60260 <int GameCore::Lua::MethodWrapper<GameCore::Cache::Lua::ICityDistricts, GameCore::Cache::City::Districts>::BasicLuaMethod<int>(lua_State*, int (GameCore::Cache::City::Districts::*)() const)@plt>
    */
    xp2::unimplemented(0x277a5f0);
}

// XP2 pending 0x277a600
int32_t ICityDistricts::lIsContaminated(lua_State * L) {
    /* XP2 assembly
    0x277a600: mov    rsi,QWORD PTR [rip+0x138ba99]        # 3b060a0 <GameCore::Cache::City::Districts::IsContaminated(GameCore::DistrictTypes) const+0x13f0490>
    0x277a607: xor    edx,edx
    0x277a609: jmp    1e5d250 <int GameCore::Lua::MethodWrapper<GameCore::Cache::Lua::ICityDistricts, GameCore::Cache::City::Districts>::BasicLuaMethod<bool, GameCore::DistrictTypes>(lua_State*, bool (GameCore::Cache::City::Districts::*)(GameCore::DistrictTypes) const)@plt>
    */
    xp2::unimplemented(0x277a600);
}

// XP2 pending 0x277a610
int32_t ICityDistricts::lGetNumDistricts(lua_State * L) {
    /* XP2 assembly
    0x277a610: mov    rsi,QWORD PTR [rip+0x1396a51]        # 3b11068 <GameCore::Cache::City::Districts::GetNumDistricts(bool, bool, bool, bool) const+0x13fb6b8>
    0x277a617: xor    edx,edx
    0x277a619: jmp    1ea5a60 <int GameCore::Lua::MethodWrapper<GameCore::Cache::Lua::ICityDistricts, GameCore::Cache::City::Districts>::BasicLuaMethod<int, bool, bool, bool, bool>(lua_State*, int (GameCore::Cache::City::Districts::*)(bool, bool, bool, bool) const)@plt>
    */
    xp2::unimplemented(0x277a610);
}

// Linux XP2 RVA 0x2773e50
const char* ICityDistricts::GetTypeName() { return "CacheCityDistricts"; }

// Linux XP2 RVA 0x277a0e0
void ICityDistricts::HandleMissingInstance(lua_State* L) { DefaultHandleMissingInstance(L); }

} // namespace GameCore::Cache::Lua
