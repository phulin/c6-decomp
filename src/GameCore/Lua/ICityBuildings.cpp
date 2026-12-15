#include "GameCore/Lua/ICityBuildings.hpp"

namespace GameCore::Lua {

// Linux XP2 RVA 0x2ca3df0
void ICityBuildings::PushMethods(lua_State* L, int t) {
    GameCore::Lua::detail::setMethod(L, t, "GetCity", lGetCity);
    GameCore::Lua::detail::setMethod(L, t, "HasBuilding", lHasBuilding);
    GameCore::Lua::detail::setMethod(L, t, "SetBuildingLocation", lSetBuildingLocation);
    GameCore::Lua::detail::setMethod(L, t, "GetBuildingLocation", lGetBuildingLocation);
    GameCore::Lua::detail::setMethod(L, t, "RemoveBuilding", lRemoveBuilding);
    GameCore::Lua::detail::setMethod(L, t, "IsPillaged", lIsPillaged);
    GameCore::Lua::detail::setMethod(L, t, "SetPillaged", lSetPillaged);
    GameCore::Lua::detail::setMethod(L, t, "GetBuildingMaintenance", lGetBuildingMaintenance);
    GameCore::Lua::detail::setMethod(L, t, "GetBuildingNameOverride", lGetBuildingNameOverride);
}

// XP2 pending 0x2ca3f90
int32_t ICityBuildings::lGetCity(lua_State * L) {
    /* XP2 assembly
    0x2ca3f90: push   rbx
    0x2ca3f91: mov    rbx,rdi
    0x2ca3f94: mov    esi,0x1
    0x2ca3f99: mov    edx,0x1
    0x2ca3f9e: call   1efa230 <GameCore::Lua::ScopedInstance<GameCore::Lua::ICityBuildings, GameCore::City::Buildings>::GetInstance(lua_State*, int, bool)@plt>
    0x2ca3fa3: mov    rdi,rax
    0x2ca3fa6: call   1ef7560 <GameCore::City::Buildings::EditCity()@plt>
    0x2ca3fab: mov    rdi,rbx
    0x2ca3fae: mov    rsi,rax
    0x2ca3fb1: call   1e74570 <GameCore::Lua::ScopedVirtualInstance<GameCore::Lua::ICity, GameCore::City::Instance>::Push(lua_State*, GameCore::City::Instance*)@plt>
    0x2ca3fb6: mov    eax,0x1
    0x2ca3fbb: pop    rbx
    0x2ca3fbc: ret
    */
    xp2::unimplemented(0x2ca3f90);
}

// XP2 pending 0x2ca3fc0
int32_t ICityBuildings::lSetBuildingLocation(lua_State * L) {
    /* XP2 assembly
    0x2ca3fc0: push   rbp
    0x2ca3fc1: push   r14
    0x2ca3fc3: push   rbx
    0x2ca3fc4: sub    rsp,0x10
    0x2ca3fc8: mov    rbx,rdi
    0x2ca3fcb: mov    esi,0x1
    0x2ca3fd0: mov    edx,0x1
    0x2ca3fd5: call   1efa230 <GameCore::Lua::ScopedInstance<GameCore::Lua::ICityBuildings, GameCore::City::Buildings>::GetInstance(lua_State*, int, bool)@plt>
    0x2ca3fda: mov    r14,rax
    0x2ca3fdd: test   r14,r14
    0x2ca3fe0: je     2ca401a
    0x2ca3fe2: mov    esi,0x2
    0x2ca3fe7: mov    rdi,rbx
    0x2ca3fea: call   1edda40 <lua_tointeger(lua_State*, int)@plt>
    0x2ca3fef: mov    ebp,eax
    0x2ca3ff1: lea    rsi,[rsp+0xc]
    0x2ca3ff6: mov    edx,0x3
    0x2ca3ffb: xor    ecx,ecx
    0x2ca3ffd: xor    r8d,r8d
    0x2ca4000: mov    rdi,rbx
    0x2ca4003: call   1e48550 <GameCore::Lua::Utility::GetPlotIndex(lua_State*, int*, int, int, int*)@plt>
    0x2ca4008: test   al,al
    0x2ca400a: je     2ca401a
    0x2ca400c: mov    edx,DWORD PTR [rsp+0xc]
    0x2ca4010: mov    rdi,r14
    0x2ca4013: mov    esi,ebp
    0x2ca4015: call   1ec0860 <GameCore::City::Buildings::SetBuildingLocation(GameCore::BuildingTypes, int)@plt>
    0x2ca401a: xor    eax,eax
    0x2ca401c: add    rsp,0x10
    0x2ca4020: pop    rbx
    0x2ca4021: pop    r14
    0x2ca4023: pop    rbp
    0x2ca4024: ret
    */
    xp2::unimplemented(0x2ca3fc0);
}

// XP2 pending 0x2ca4030
int32_t ICityBuildings::lGetBuildingNameOverride(lua_State * L) {
    /* XP2 assembly
    0x2ca4030: push   rbp
    0x2ca4031: push   r15
    0x2ca4033: push   r14
    0x2ca4035: push   r12
    0x2ca4037: push   rbx
    0x2ca4038: sub    rsp,0x80
    0x2ca403f: mov    rbx,rdi
    0x2ca4042: mov    esi,0x1
    0x2ca4047: mov    edx,0x1
    0x2ca404c: call   1efa230 <GameCore::Lua::ScopedInstance<GameCore::Lua::ICityBuildings, GameCore::City::Buildings>::GetInstance(lua_State*, int, bool)@plt>
    0x2ca4051: mov    rbp,rax
    0x2ca4054: xor    r14d,r14d
    0x2ca4057: test   rbp,rbp
    0x2ca405a: je     2ca40b4
    0x2ca405c: mov    esi,0x2
    0x2ca4061: mov    rdi,rbx
    0x2ca4064: call   1edda40 <lua_tointeger(lua_State*, int)@plt>
    0x2ca4069: mov    r15d,eax
    0x2ca406c: mov    r12,rsp
    0x2ca406f: mov    rdi,r12
    0x2ca4072: call   1eeb740 <Localization::String::String()@plt>
    0x2ca4077: mov    rdi,rbp
    0x2ca407a: mov    esi,r15d
    0x2ca407d: mov    rdx,r12
    0x2ca4080: call   1f35cd0 <GameCore::City::Buildings::GetBuildingNameOverride(GameCore::BuildingTypes, Localization::String&) const@plt>
    0x2ca4085: test   al,al
    0x2ca4087: je     2ca40ac
    0x2ca4089: mov    rdi,rsp
    0x2ca408c: call   1e68110 <Localization::String::toUTF8()@plt>
    0x2ca4091: mov    rdi,rbx
    0x2ca4094: mov    rsi,rax
    0x2ca4097: call   1f91d40 <lua_pushstring(lua_State*, char const*)@plt>
    0x2ca409c: mov    rdi,rsp
    0x2ca409f: call   1e2f960 <Localization::String::~String()@plt>
    0x2ca40a4: mov    r14d,0x1
    0x2ca40aa: jmp    2ca40b4
    0x2ca40ac: mov    rdi,rsp
    0x2ca40af: call   1e2f960 <Localization::String::~String()@plt>
    0x2ca40b4: mov    eax,r14d
    0x2ca40b7: add    rsp,0x80
    0x2ca40be: pop    rbx
    0x2ca40bf: pop    r12
    0x2ca40c1: pop    r14
    0x2ca40c3: pop    r15
    0x2ca40c5: pop    rbp
    0x2ca40c6: ret
    0x2ca40c7: jmp    2ca40c9
    0x2ca40c9: mov    rbx,rax
    0x2ca40cc: mov    rdi,rsp
    0x2ca40cf: call   1e2f960 <Localization::String::~String()@plt>
    0x2ca40d4: mov    rdi,rbx
    0x2ca40d7: call   1f76d40 <_Unwind_Resume@plt>
    */
    xp2::unimplemented(0x2ca4030);
}

// XP2 pending 0x2ca40f0
int32_t ICityBuildings::lHasBuilding(lua_State * L) {
    /* XP2 assembly
    0x2ca40f0: mov    rsi,QWORD PTR [rip+0xe68ab1]        # 3b0cba8 <GameCore::City::Buildings::HasBuilding(GameCore::BuildingTypes) const+0x12a8d38>
    0x2ca40f7: xor    edx,edx
    0x2ca40f9: jmp    1e76650 <int GameCore::Lua::MethodWrapper<GameCore::Lua::ICityBuildings, GameCore::City::Buildings>::BasicLuaMethod<bool, GameCore::BuildingTypes>(lua_State*, bool (GameCore::City::Buildings::*)(GameCore::BuildingTypes) const)@plt>
    */
    xp2::unimplemented(0x2ca40f0);
}

// XP2 pending 0x2ca4100
int32_t ICityBuildings::lGetBuildingLocation(lua_State * L) {
    /* XP2 assembly
    0x2ca4100: mov    rsi,QWORD PTR [rip+0xe76571]        # 3b1a678 <GameCore::City::Buildings::GetBuildingLocation(GameCore::BuildingTypes) const+0x12b67e8>
    0x2ca4107: xor    edx,edx
    0x2ca4109: jmp    1e88d00 <int GameCore::Lua::MethodWrapper<GameCore::Lua::ICityBuildings, GameCore::City::Buildings>::BasicLuaMethod<int, GameCore::BuildingTypes>(lua_State*, int (GameCore::City::Buildings::*)(GameCore::BuildingTypes) const)@plt>
    */
    xp2::unimplemented(0x2ca4100);
}

// XP2 pending 0x2ca4110
int32_t ICityBuildings::lRemoveBuilding(lua_State * L) {
    /* XP2 assembly
    0x2ca4110: mov    rsi,QWORD PTR [rip+0xe792c9]        # 3b1d3e0 <GameCore::City::Buildings::RemoveBuilding(GameCore::BuildingTypes)+0x12b9120>
    0x2ca4117: xor    edx,edx
    0x2ca4119: jmp    1ed9a80 <int GameCore::Lua::MethodWrapper<GameCore::Lua::ICityBuildings, GameCore::City::Buildings>::BasicLuaMethod<GameCore::BuildingTypes>(lua_State*, void (GameCore::City::Buildings::*)(GameCore::BuildingTypes))@plt>
    */
    xp2::unimplemented(0x2ca4110);
}

// XP2 pending 0x2ca4120
int32_t ICityBuildings::lIsPillaged(lua_State * L) {
    /* XP2 assembly
    0x2ca4120: mov    rsi,QWORD PTR [rip+0xe6f141]        # 3b13268 <GameCore::City::Buildings::IsPillaged(GameCore::BuildingTypes) const+0x12ae708>
    0x2ca4127: xor    edx,edx
    0x2ca4129: jmp    1e76650 <int GameCore::Lua::MethodWrapper<GameCore::Lua::ICityBuildings, GameCore::City::Buildings>::BasicLuaMethod<bool, GameCore::BuildingTypes>(lua_State*, bool (GameCore::City::Buildings::*)(GameCore::BuildingTypes) const)@plt>
    */
    xp2::unimplemented(0x2ca4120);
}

// XP2 pending 0x2ca4130
int32_t ICityBuildings::lSetPillaged(lua_State * L) {
    /* XP2 assembly
    0x2ca4130: mov    rsi,QWORD PTR [rip+0xe679e9]        # 3b0bb20 <GameCore::City::Buildings::SetPillaged(GameCore::BuildingTypes, bool, bool, GameCore::PlayerTypes)+0x12a6f80>
    0x2ca4137: xor    edx,edx
    0x2ca4139: jmp    1e1b790 <int GameCore::Lua::MethodWrapper<GameCore::Lua::ICityBuildings, GameCore::City::Buildings>::BasicLuaMethod<GameCore::BuildingTypes, bool, bool, GameCore::PlayerTypes>(lua_State*, void (GameCore::City::Buildings::*)(GameCore::BuildingTypes, bool, bool, GameCore::PlayerTypes))@plt>
    */
    xp2::unimplemented(0x2ca4130);
}

// XP2 pending 0x2ca4140
int32_t ICityBuildings::lGetBuildingMaintenance(lua_State * L) {
    /* XP2 assembly
    0x2ca4140: mov    rsi,QWORD PTR [rip+0xe63421]        # 3b07568 <GameCore::City::Buildings::GetBuildingMaintenance(GameCore::BuildingTypes) const+0x129f068>
    0x2ca4147: xor    edx,edx
    0x2ca4149: jmp    1e88d00 <int GameCore::Lua::MethodWrapper<GameCore::Lua::ICityBuildings, GameCore::City::Buildings>::BasicLuaMethod<int, GameCore::BuildingTypes>(lua_State*, int (GameCore::City::Buildings::*)(GameCore::BuildingTypes) const)@plt>
    */
    xp2::unimplemented(0x2ca4140);
}

// Linux XP2 RVA 0x2ca3080
const char* ICityBuildings::GetTypeName() { return "CityBuildings"; }

// Linux XP2 RVA 0x2ca40e0
void ICityBuildings::HandleMissingInstance(lua_State* L) { DefaultHandleMissingInstance(L); }

} // namespace GameCore::Lua
