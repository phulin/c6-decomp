#include "GameCore/Cache/Lua/ICityBuildings.hpp"

namespace GameCore::Cache::Lua {

// Linux XP2 RVA 0x2775ab0
void ICityBuildings::Register(lua_State* L) {
    if (!ms_pkInitializer) ms_pkInitializer = std::make_shared<ICityBuildings>();
}

// Linux XP2 RVA 0x2775b30
void ICityBuildings::PushMethods(lua_State* L, int t) {
    GameCore::Lua::detail::setMethod(L, t, "GetCity", lGetCity);
    GameCore::Lua::detail::setMethod(L, t, "GetBuildingsAtLocation", lGetBuildingsAtLocation);
    GameCore::Lua::detail::setMethod(L, t, "HasBuilding", lHasBuilding);
    GameCore::Lua::detail::setMethod(L, t, "IsPillaged", lIsPillaged);
    GameCore::Lua::detail::setMethod(L, t, "GetNumGreatWorkSlots", lGetNumGreatWorkSlots);
    GameCore::Lua::detail::setMethod(L, t, "GetGreatWorkInSlot", lGetGreatWorkInSlot);
    GameCore::Lua::detail::setMethod(L, t, "GetGreatWorkSlotType", lGetGreatWorkSlotType);
    GameCore::Lua::detail::setMethod(L, t, "GetGreatWorkTypeFromIndex", lGetGreatWorkTypeFromIndex);
    GameCore::Lua::detail::setMethod(L, t, "GetPlayerFromIndex", lGetPlayerFromIndex);
    GameCore::Lua::detail::setMethod(L, t, "GetTurnFromIndex", lGetTurnFromIndex);
    GameCore::Lua::detail::setMethod(L, t, "GetCreatorNameFromIndex", lGetCreatorNameFromIndex);
    GameCore::Lua::detail::setMethod(L, t, "IsBuildingThemedCorrectly", lIsBuildingThemedCorrectly);
    GameCore::Lua::detail::setMethod(L, t, "GetBuildingYieldFromGreatWorks", lGetBuildingYieldFromGreatWorks);
    GameCore::Lua::detail::setMethod(L, t, "GetBuildingTourismFromGreatWorks", lGetBuildingTourismFromGreatWorks);
    GameCore::Lua::detail::setMethod(L, t, "GetBuildingMaintenance", lGetBuildingMaintenance);
    GameCore::Lua::detail::setMethod(L, t, "GetBuildingNameOverride", lGetBuildingNameOverride);
}

// XP2 pending 0x2775e00
int32_t ICityBuildings::lGetCity(lua_State * L) {
    /* XP2 assembly
    0x2775e00: push   rbx
    0x2775e01: mov    rbx,rdi
    0x2775e04: mov    esi,0x1
    0x2775e09: mov    edx,0x1
    0x2775e0e: call   1fa96c0 <GameCore::Lua::ScopedVirtualInstance<GameCore::Cache::Lua::ICityBuildings, GameCore::Cache::City::Buildings>::GetInstance(lua_State*, int, bool)@plt>
    0x2775e13: mov    rdi,rax
    0x2775e16: call   1e39200 <GameCore::Cache::City::Buildings::GetCity() const@plt>
    0x2775e1b: mov    rdi,rbx
    0x2775e1e: mov    rsi,rax
    0x2775e21: call   1e6c1d0 <GameCore::Lua::ScopedVirtualInstance<GameCore::Cache::Lua::ICity, GameCore::Cache::City::Instance>::Push(lua_State*, GameCore::Cache::City::Instance*)@plt>
    0x2775e26: mov    eax,0x1
    0x2775e2b: pop    rbx
    0x2775e2c: ret
    */
    xp2::unimplemented(0x2775e00);
}

// XP2 pending 0x2775e30
int32_t ICityBuildings::lGetBuildingsAtLocation(lua_State * L) {
    /* XP2 assembly
    0x2775e30: push   rbp
    0x2775e31: push   r15
    0x2775e33: push   r14
    0x2775e35: push   rbx
    0x2775e36: sub    rsp,0x28
    0x2775e3a: mov    r14,rdi
    0x2775e3d: mov    esi,0x1
    0x2775e42: mov    edx,0x1
    0x2775e47: call   1fa96c0 <GameCore::Lua::ScopedVirtualInstance<GameCore::Cache::Lua::ICityBuildings, GameCore::Cache::City::Buildings>::GetInstance(lua_State*, int, bool)@plt>
    0x2775e4c: mov    rbx,rax
    0x2775e4f: lea    rdi,[rsp+0x10]
    0x2775e54: call   1e32900 <Types::Vector<GameCore::BuildingTypes, Types::LinearAlloc::Default<1u, 0u> >::Vector()@plt>
    0x2775e59: lea    rsi,[rsp+0xc]
    0x2775e5e: mov    edx,0x2
    0x2775e63: xor    ecx,ecx
    0x2775e65: xor    r8d,r8d
    0x2775e68: mov    rdi,r14
    0x2775e6b: call   1e10730 <GameCore::Cache::Lua::Utility::GetPlotIndex(lua_State*, int*, int, int, int*)@plt>
    0x2775e70: test   al,al
    0x2775e72: je     2775ee5
    0x2775e74: mov    esi,DWORD PTR [rsp+0xc]
    0x2775e78: lea    rdx,[rsp+0x10]
    0x2775e7d: mov    rdi,rbx
    0x2775e80: call   1eec810 <GameCore::Cache::City::Buildings::GetBuildingsAtLocation(int, Types::Vector<GameCore::BuildingTypes, Types::LinearAlloc::Default<1u, 0u> >&) const@plt>
    0x2775e85: lea    rdi,[rsp+0x10]
    0x2775e8a: call   1f6ec90 <Types::Vector<GameCore::BuildingTypes, Types::LinearAlloc::Default<1u, 0u> >::size() const@plt>
    0x2775e8f: xor    edx,edx
    0x2775e91: mov    rdi,r14
    0x2775e94: mov    esi,eax
    0x2775e96: call   1e658d0 <lua_createtable(lua_State*, int, int)@plt>
    0x2775e9b: lea    rbp,[rsp+0x10]
    0x2775ea0: mov    rdi,rbp
    0x2775ea3: call   1ea5e00 <Types::Vector<GameCore::BuildingTypes, Types::LinearAlloc::Default<1u, 0u> >::begin()@plt>
    0x2775ea8: mov    rbx,rax
    0x2775eab: mov    rdi,rbp
    0x2775eae: call   1ee0740 <Types::Vector<GameCore::BuildingTypes, Types::LinearAlloc::Default<1u, 0u> >::end()@plt>
    0x2775eb3: mov    r15,rax
    0x2775eb6: cmp    rbx,r15
    0x2775eb9: je     2775ee5
    0x2775ebb: mov    ebp,0x1
    0x2775ec0: mov    esi,DWORD PTR [rbx]
    0x2775ec2: mov    rdi,r14
    0x2775ec5: call   1f7e260 <lua_pushinteger(lua_State*, int)@plt>
    0x2775eca: mov    esi,0xfffffffe
    0x2775ecf: mov    rdi,r14
    0x2775ed2: mov    edx,ebp
    0x2775ed4: call   1e68e70 <lua_rawseti(lua_State*, int, int)@plt>
    0x2775ed9: add    ebp,0x1
    0x2775edc: add    rbx,0x4
    0x2775ee0: cmp    r15,rbx
    0x2775ee3: jne    2775ec0
    0x2775ee5: lea    rdi,[rsp+0x10]
    0x2775eea: call   1fb9150 <Types::Vector<GameCore::BuildingTypes, Types::LinearAlloc::Default<1u, 0u> >::~Vector()@plt>
    0x2775eef: mov    eax,0x1
    0x2775ef4: add    rsp,0x28
    0x2775ef8: pop    rbx
    0x2775ef9: pop    r14
    0x2775efb: pop    r15
    0x2775efd: pop    rbp
    0x2775efe: ret
    0x2775eff: jmp    2775f01
    0x2775f01: mov    rbx,rax
    0x2775f04: lea    rdi,[rsp+0x10]
    0x2775f09: call   1fb9150 <Types::Vector<GameCore::BuildingTypes, Types::LinearAlloc::Default<1u, 0u> >::~Vector()@plt>
    0x2775f0e: mov    rdi,rbx
    0x2775f11: call   1f76d40 <_Unwind_Resume@plt>
    */
    xp2::unimplemented(0x2775e30);
}

// XP2 pending 0x2775f20
int32_t ICityBuildings::lIsPillaged(lua_State * L) {
    /* XP2 assembly
    0x2775f20: push   r14
    0x2775f22: push   rbx
    0x2775f23: push   rax
    0x2775f24: mov    rbx,rdi
    0x2775f27: mov    esi,0x1
    0x2775f2c: mov    edx,0x1
    0x2775f31: call   1fa96c0 <GameCore::Lua::ScopedVirtualInstance<GameCore::Cache::Lua::ICityBuildings, GameCore::Cache::City::Buildings>::GetInstance(lua_State*, int, bool)@plt>
    0x2775f36: mov    r14,rax
    0x2775f39: mov    esi,0x2
    0x2775f3e: mov    rdi,rbx
    0x2775f41: call   1edda40 <lua_tointeger(lua_State*, int)@plt>
    0x2775f46: mov    rdi,r14
    0x2775f49: mov    esi,eax
    0x2775f4b: call   1eb8ca0 <GameCore::Cache::City::Buildings::IsPillaged(GameCore::BuildingTypes) const@plt>
    0x2775f50: movzx  esi,al
    0x2775f53: mov    rdi,rbx
    0x2775f56: call   1f79bd0 <lua_pushboolean(lua_State*, int)@plt>
    0x2775f5b: mov    eax,0x1
    0x2775f60: add    rsp,0x8
    0x2775f64: pop    rbx
    0x2775f65: pop    r14
    0x2775f67: ret
    */
    xp2::unimplemented(0x2775f20);
}

// XP2 pending 0x2775f70
int32_t ICityBuildings::lGetBuildingMaintenance(lua_State * L) {
    /* XP2 assembly
    0x2775f70: push   r14
    0x2775f72: push   rbx
    0x2775f73: push   rax
    0x2775f74: mov    rbx,rdi
    0x2775f77: mov    esi,0x1
    0x2775f7c: mov    edx,0x1
    0x2775f81: call   1fa96c0 <GameCore::Lua::ScopedVirtualInstance<GameCore::Cache::Lua::ICityBuildings, GameCore::Cache::City::Buildings>::GetInstance(lua_State*, int, bool)@plt>
    0x2775f86: mov    r14,rax
    0x2775f89: mov    esi,0x2
    0x2775f8e: mov    rdi,rbx
    0x2775f91: call   1edda40 <lua_tointeger(lua_State*, int)@plt>
    0x2775f96: mov    rdi,r14
    0x2775f99: mov    esi,eax
    0x2775f9b: call   1f287e0 <GameCore::Cache::City::Buildings::GetBuildingMaintenance(GameCore::BuildingTypes) const@plt>
    0x2775fa0: mov    rdi,rbx
    0x2775fa3: mov    esi,eax
    0x2775fa5: call   1f7e260 <lua_pushinteger(lua_State*, int)@plt>
    0x2775faa: mov    eax,0x1
    0x2775faf: add    rsp,0x8
    0x2775fb3: pop    rbx
    0x2775fb4: pop    r14
    0x2775fb6: ret
    */
    xp2::unimplemented(0x2775f70);
}

// XP2 pending 0x2775fc0
int32_t ICityBuildings::lGetBuildingNameOverride(lua_State * L) {
    /* XP2 assembly
    0x2775fc0: push   rbp
    0x2775fc1: push   r15
    0x2775fc3: push   r14
    0x2775fc5: push   r12
    0x2775fc7: push   rbx
    0x2775fc8: sub    rsp,0x80
    0x2775fcf: mov    rbx,rdi
    0x2775fd2: mov    esi,0x1
    0x2775fd7: mov    edx,0x1
    0x2775fdc: call   1fa96c0 <GameCore::Lua::ScopedVirtualInstance<GameCore::Cache::Lua::ICityBuildings, GameCore::Cache::City::Buildings>::GetInstance(lua_State*, int, bool)@plt>
    0x2775fe1: mov    rbp,rax
    0x2775fe4: xor    r14d,r14d
    0x2775fe7: test   rbp,rbp
    0x2775fea: je     2776044
    0x2775fec: mov    esi,0x2
    0x2775ff1: mov    rdi,rbx
    0x2775ff4: call   1edda40 <lua_tointeger(lua_State*, int)@plt>
    0x2775ff9: mov    r15d,eax
    0x2775ffc: mov    r12,rsp
    0x2775fff: mov    rdi,r12
    0x2776002: call   1eeb740 <Localization::String::String()@plt>
    0x2776007: mov    rdi,rbp
    0x277600a: mov    esi,r15d
    0x277600d: mov    rdx,r12
    0x2776010: call   1f13830 <GameCore::Cache::City::Buildings::GetBuildingNameOverride(GameCore::BuildingTypes, Localization::String&) const@plt>
    0x2776015: test   al,al
    0x2776017: je     277603c
    0x2776019: mov    rdi,rsp
    0x277601c: call   1e68110 <Localization::String::toUTF8()@plt>
    0x2776021: mov    rdi,rbx
    0x2776024: mov    rsi,rax
    0x2776027: call   1f91d40 <lua_pushstring(lua_State*, char const*)@plt>
    0x277602c: mov    rdi,rsp
    0x277602f: call   1e2f960 <Localization::String::~String()@plt>
    0x2776034: mov    r14d,0x1
    0x277603a: jmp    2776044
    0x277603c: mov    rdi,rsp
    0x277603f: call   1e2f960 <Localization::String::~String()@plt>
    0x2776044: mov    eax,r14d
    0x2776047: add    rsp,0x80
    0x277604e: pop    rbx
    0x277604f: pop    r12
    0x2776051: pop    r14
    0x2776053: pop    r15
    0x2776055: pop    rbp
    0x2776056: ret
    0x2776057: jmp    2776059
    0x2776059: mov    rbx,rax
    0x277605c: mov    rdi,rsp
    0x277605f: call   1e2f960 <Localization::String::~String()@plt>
    0x2776064: mov    rdi,rbx
    0x2776067: call   1f76d40 <_Unwind_Resume@plt>
    */
    xp2::unimplemented(0x2775fc0);
}

// Linux XP2 RVA 0x2776070
ICityBuildings::ICityBuildings() = default;

// XP2 pending 0x2776090
int32_t ICityBuildings::lHasBuilding(lua_State * L) {
    /* XP2 assembly
    0x2776090: mov    rsi,QWORD PTR [rip+0x13a2709]        # 3b187a0 <GameCore::Cache::City::Buildings::HasBuilding(GameCore::BuildingTypes) const+0x140a950>
    0x2776097: xor    edx,edx
    0x2776099: jmp    1e37340 <int GameCore::Lua::MethodWrapper<GameCore::Cache::Lua::ICityBuildings, GameCore::Cache::City::Buildings>::BasicLuaMethod<bool, GameCore::BuildingTypes>(lua_State*, bool (GameCore::Cache::City::Buildings::*)(GameCore::BuildingTypes) const)@plt>
    */
    xp2::unimplemented(0x2776090);
}

// XP2 pending 0x27760a0
int32_t ICityBuildings::lGetNumGreatWorkSlots(lua_State * L) {
    /* XP2 assembly
    0x27760a0: mov    rsi,QWORD PTR [rip+0x13a3049]        # 3b190f0 <GameCore::Cache::City::Buildings::GetNumGreatWorkSlots(GameCore::BuildingTypes) const+0x140b110>
    0x27760a7: xor    edx,edx
    0x27760a9: jmp    1ef51c0 <int GameCore::Lua::MethodWrapper<GameCore::Cache::Lua::ICityBuildings, GameCore::Cache::City::Buildings>::BasicLuaMethod<int, GameCore::BuildingTypes>(lua_State*, int (GameCore::Cache::City::Buildings::*)(GameCore::BuildingTypes) const)@plt>
    */
    xp2::unimplemented(0x27760a0);
}

// XP2 pending 0x27760b0
int32_t ICityBuildings::lGetGreatWorkInSlot(lua_State * L) {
    /* XP2 assembly
    0x27760b0: mov    rsi,QWORD PTR [rip+0x1397291]        # 3b0d348 <GameCore::Cache::City::Buildings::GetGreatWorkInSlot(GameCore::BuildingTypes, int) const+0x13ff2e8>
    0x27760b7: xor    edx,edx
    0x27760b9: jmp    1eb5100 <int GameCore::Lua::MethodWrapper<GameCore::Cache::Lua::ICityBuildings, GameCore::Cache::City::Buildings>::BasicLuaMethod<GameCore::GreatWorkListIndex, GameCore::BuildingTypes, int>(lua_State*, GameCore::GreatWorkListIndex (GameCore::Cache::City::Buildings::*)(GameCore::BuildingTypes, int) const)@plt>
    */
    xp2::unimplemented(0x27760b0);
}

// XP2 pending 0x27760c0
int32_t ICityBuildings::lGetGreatWorkSlotType(lua_State * L) {
    /* XP2 assembly
    0x27760c0: mov    rsi,QWORD PTR [rip+0x1396741]        # 3b0c808 <GameCore::Cache::City::Buildings::GetGreatWorkSlotType(GameCore::BuildingTypes, int) const+0x13fe728>
    0x27760c7: xor    edx,edx
    0x27760c9: jmp    1e5f840 <int GameCore::Lua::MethodWrapper<GameCore::Cache::Lua::ICityBuildings, GameCore::Cache::City::Buildings>::BasicLuaMethod<GameCore::GreatWorkSlotTypes, GameCore::BuildingTypes, int>(lua_State*, GameCore::GreatWorkSlotTypes (GameCore::Cache::City::Buildings::*)(GameCore::BuildingTypes, int) const)@plt>
    */
    xp2::unimplemented(0x27760c0);
}

// XP2 pending 0x27760d0
int32_t ICityBuildings::lGetGreatWorkTypeFromIndex(lua_State * L) {
    /* XP2 assembly
    0x27760d0: mov    rsi,QWORD PTR [rip+0x13a9821]        # 3b1f8f8 <GameCore::Cache::City::Buildings::GetGreatWorkTypeFromIndex(GameCore::GreatWorkListIndex) const+0x1411798>
    0x27760d7: xor    edx,edx
    0x27760d9: jmp    1eec5f0 <int GameCore::Lua::MethodWrapper<GameCore::Cache::Lua::ICityBuildings, GameCore::Cache::City::Buildings>::BasicLuaMethod<GameCore::GreatWorkTypes, GameCore::GreatWorkListIndex>(lua_State*, GameCore::GreatWorkTypes (GameCore::Cache::City::Buildings::*)(GameCore::GreatWorkListIndex) const)@plt>
    */
    xp2::unimplemented(0x27760d0);
}

// XP2 pending 0x27760e0
int32_t ICityBuildings::lGetPlayerFromIndex(lua_State * L) {
    /* XP2 assembly
    0x27760e0: mov    rsi,QWORD PTR [rip+0x1390cc1]        # 3b06da8 <GameCore::Cache::City::Buildings::GetPlayerFromIndex(GameCore::GreatWorkListIndex) const+0x13f8c18>
    0x27760e7: xor    edx,edx
    0x27760e9: jmp    1f2fd90 <int GameCore::Lua::MethodWrapper<GameCore::Cache::Lua::ICityBuildings, GameCore::Cache::City::Buildings>::BasicLuaMethod<GameCore::PlayerTypes, GameCore::GreatWorkListIndex>(lua_State*, GameCore::PlayerTypes (GameCore::Cache::City::Buildings::*)(GameCore::GreatWorkListIndex) const)@plt>
    */
    xp2::unimplemented(0x27760e0);
}

// XP2 pending 0x27760f0
int32_t ICityBuildings::lGetTurnFromIndex(lua_State * L) {
    /* XP2 assembly
    0x27760f0: mov    rsi,QWORD PTR [rip+0x13a4479]        # 3b1a570 <GameCore::Cache::City::Buildings::GetTurnFromIndex(GameCore::GreatWorkListIndex) const+0x140c3c0>
    0x27760f7: xor    edx,edx
    0x27760f9: jmp    1f4a690 <int GameCore::Lua::MethodWrapper<GameCore::Cache::Lua::ICityBuildings, GameCore::Cache::City::Buildings>::BasicLuaMethod<int, GameCore::GreatWorkListIndex>(lua_State*, int (GameCore::Cache::City::Buildings::*)(GameCore::GreatWorkListIndex) const)@plt>
    */
    xp2::unimplemented(0x27760f0);
}

// XP2 pending 0x2776100
int32_t ICityBuildings::lGetCreatorNameFromIndex(lua_State * L) {
    /* XP2 assembly
    0x2776100: mov    rsi,QWORD PTR [rip+0x1395de9]        # 3b0bef0 <GameCore::Cache::City::Buildings::GetCreatorNameFromIndex(GameCore::GreatWorkListIndex) const+0x13fdd20>
    0x2776107: xor    edx,edx
    0x2776109: jmp    1e452a0 <int GameCore::Lua::MethodWrapper<GameCore::Cache::Lua::ICityBuildings, GameCore::Cache::City::Buildings>::BasicLuaMethod<char const*, GameCore::GreatWorkListIndex>(lua_State*, char const* (GameCore::Cache::City::Buildings::*)(GameCore::GreatWorkListIndex) const)@plt>
    */
    xp2::unimplemented(0x2776100);
}

// XP2 pending 0x2776110
int32_t ICityBuildings::lIsBuildingThemedCorrectly(lua_State * L) {
    /* XP2 assembly
    0x2776110: mov    rsi,QWORD PTR [rip+0x13a5b11]        # 3b1bc28 <GameCore::Cache::City::Buildings::IsBuildingThemedCorrectly(GameCore::BuildingTypes) const+0x140d9a8>
    0x2776117: xor    edx,edx
    0x2776119: jmp    1e37340 <int GameCore::Lua::MethodWrapper<GameCore::Cache::Lua::ICityBuildings, GameCore::Cache::City::Buildings>::BasicLuaMethod<bool, GameCore::BuildingTypes>(lua_State*, bool (GameCore::Cache::City::Buildings::*)(GameCore::BuildingTypes) const)@plt>
    */
    xp2::unimplemented(0x2776110);
}

// XP2 pending 0x2776120
int32_t ICityBuildings::lGetBuildingYieldFromGreatWorks(lua_State * L) {
    /* XP2 assembly
    0x2776120: mov    rsi,QWORD PTR [rip+0x1396361]        # 3b0c488 <GameCore::Cache::City::Buildings::GetBuildingYieldFromGreatWorks(GameCore::YieldTypes, GameCore::BuildingTypes) const+0x13fe188>
    0x2776127: xor    edx,edx
    0x2776129: jmp    1e09c60 <int GameCore::Lua::MethodWrapper<GameCore::Cache::Lua::ICityBuildings, GameCore::Cache::City::Buildings>::BasicLuaMethod<int, GameCore::YieldTypes, GameCore::BuildingTypes>(lua_State*, int (GameCore::Cache::City::Buildings::*)(GameCore::YieldTypes, GameCore::BuildingTypes) const)@plt>
    */
    xp2::unimplemented(0x2776120);
}

// XP2 pending 0x2776130
int32_t ICityBuildings::lGetBuildingTourismFromGreatWorks(lua_State * L) {
    /* XP2 assembly
    0x2776130: mov    rsi,QWORD PTR [rip+0x139ed31]        # 3b14e68 <GameCore::Cache::City::Buildings::GetBuildingTourismFromGreatWorks(bool, GameCore::BuildingTypes) const+0x1406ae8>
    0x2776137: xor    edx,edx
    0x2776139: jmp    1f05f90 <int GameCore::Lua::MethodWrapper<GameCore::Cache::Lua::ICityBuildings, GameCore::Cache::City::Buildings>::BasicLuaMethod<int, bool, GameCore::BuildingTypes>(lua_State*, int (GameCore::Cache::City::Buildings::*)(bool, GameCore::BuildingTypes) const)@plt>
    */
    xp2::unimplemented(0x2776130);
}

// Linux XP2 RVA 0x2773e20
const char* ICityBuildings::GetTypeName() { return "CacheCityBuildings"; }

// Linux XP2 RVA 0x2775b20
void ICityBuildings::HandleMissingInstance(lua_State* L) { DefaultHandleMissingInstance(L); }

} // namespace GameCore::Cache::Lua
