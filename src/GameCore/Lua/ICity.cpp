#include "GameCore/Lua/ICity.hpp"

namespace GameCore::Lua {

// Linux XP2 RVA 0x2ca13f0
void ICity::Register(lua_State* L) {
    if (!ms_pkInitializer) ms_pkInitializer = std::make_shared<ICity>();
}

// Linux XP2 RVA 0x2ca1470
void ICity::PushMethods(lua_State* L, int t) {
    GameCore::Lua::detail::setMethod(L, t, "GetID", lGetID);
    GameCore::Lua::detail::setMethod(L, t, "GetX", lGetX);
    GameCore::Lua::detail::setMethod(L, t, "GetY", lGetY);
    GameCore::Lua::detail::setMethod(L, t, "GetLocation", lGetLocation);
    GameCore::Lua::detail::setMethod(L, t, "GetPlot", lGetPlot);
    GameCore::Lua::detail::setMethod(L, t, "GetOwner", lGetOwner);
    GameCore::Lua::detail::setMethod(L, t, "GetOriginalOwner", lGetOriginalOwner);
    GameCore::Lua::detail::setMethod(L, t, "GetPopulation", lGetPopulation);
    GameCore::Lua::detail::setMethod(L, t, "ChangePopulation", lChangePopulation);
    GameCore::Lua::detail::setMethod(L, t, "GetName", lGetName);
    GameCore::Lua::detail::setMethod(L, t, "SetName", lSetName);
    GameCore::Lua::detail::setMethod(L, t, "GetBuildings", lGetBuildings);
    GameCore::Lua::detail::setMethod(L, t, "GetCitizens", lGetCitizens);
    GameCore::Lua::detail::setMethod(L, t, "GetGrowth", lGetGrowth);
    GameCore::Lua::detail::setMethod(L, t, "GetBuildQueue", lGetBuildQueue);
    GameCore::Lua::detail::setMethod(L, t, "GetDistricts", lGetDistricts);
    GameCore::Lua::detail::setMethod(L, t, "GetReligion", lGetReligion);
    GameCore::Lua::detail::setMethod(L, t, "GetOwnedPlots", lGetOwnedPlots);
    GameCore::Lua::detail::setMethod(L, t, "GetBuildingFaithPurchaseEnabled", lGetBuildingFaithPurchaseEnabled);
    GameCore::Lua::detail::setMethod(L, t, "SetBuildingFaithPurchaseEnabled", lSetBuildingFaithPurchaseEnabled);
    GameCore::Lua::detail::setMethod(L, t, "GetUnitFaithPurchaseEnabled", lGetUnitFaithPurchaseEnabled);
    GameCore::Lua::detail::setMethod(L, t, "SetUnitFaithPurchaseEnabled", lSetUnitFaithPurchaseEnabled);
    GameCore::Lua::detail::setMethod(L, t, "GetYield", lGetYield);
    GameCore::Lua::detail::setMethod(L, t, "GetProperty", lGetProperty);
    GameCore::Lua::detail::setMethod(L, t, "SetProperty", lSetProperty);
    GameCore::Lua::detail::setMethod(L, t, "GetProperties", lGetProperties);
    GameCore::Lua::detail::setMethod(L, t, "AttachModifierByID", lAttachModifierByID);
}

// XP2 pending 0x2ca1930
int32_t ICity::lGetID(lua_State * L) {
    /* XP2 assembly
    0x2ca1930: push   rbp
    0x2ca1931: push   rbx
    0x2ca1932: push   rax
    0x2ca1933: mov    rbx,rdi
    0x2ca1936: mov    ebp,0x1
    0x2ca193b: mov    esi,0x1
    0x2ca1940: mov    edx,0x1
    0x2ca1945: call   1fb5130 <GameCore::Lua::ScopedVirtualInstance<GameCore::Lua::ICity, GameCore::City::Instance>::GetInstance(lua_State*, int, bool)@plt>
    0x2ca194a: test   rax,rax
    0x2ca194d: je     2ca1963
    0x2ca194f: mov    rdi,rax
    0x2ca1952: call   1e9f7e0 <GameCore::City::IInstance::GetID() const@plt>
    0x2ca1957: mov    rdi,rbx
    0x2ca195a: mov    esi,eax
    0x2ca195c: call   1f7e260 <lua_pushinteger(lua_State*, int)@plt>
    0x2ca1961: jmp    2ca1965
    0x2ca1963: xor    ebp,ebp
    0x2ca1965: mov    eax,ebp
    0x2ca1967: add    rsp,0x8
    0x2ca196b: pop    rbx
    0x2ca196c: pop    rbp
    0x2ca196d: ret
    */
    xp2::unimplemented(0x2ca1930);
}

// XP2 pending 0x2ca1970
int32_t ICity::lGetX(lua_State * L) {
    /* XP2 assembly
    0x2ca1970: push   rbp
    0x2ca1971: push   rbx
    0x2ca1972: push   rax
    0x2ca1973: mov    rbx,rdi
    0x2ca1976: mov    ebp,0x1
    0x2ca197b: mov    esi,0x1
    0x2ca1980: mov    edx,0x1
    0x2ca1985: call   1fb5130 <GameCore::Lua::ScopedVirtualInstance<GameCore::Lua::ICity, GameCore::City::Instance>::GetInstance(lua_State*, int, bool)@plt>
    0x2ca198a: test   rax,rax
    0x2ca198d: je     2ca19a3
    0x2ca198f: mov    rdi,rax
    0x2ca1992: call   1eab1c0 <GameCore::City::IInstance::GetX() const@plt>
    0x2ca1997: mov    rdi,rbx
    0x2ca199a: mov    esi,eax
    0x2ca199c: call   1f7e260 <lua_pushinteger(lua_State*, int)@plt>
    0x2ca19a1: jmp    2ca19a5
    0x2ca19a3: xor    ebp,ebp
    0x2ca19a5: mov    eax,ebp
    0x2ca19a7: add    rsp,0x8
    0x2ca19ab: pop    rbx
    0x2ca19ac: pop    rbp
    0x2ca19ad: ret
    */
    xp2::unimplemented(0x2ca1970);
}

// XP2 pending 0x2ca19b0
int32_t ICity::lGetY(lua_State * L) {
    /* XP2 assembly
    0x2ca19b0: push   rbp
    0x2ca19b1: push   rbx
    0x2ca19b2: push   rax
    0x2ca19b3: mov    rbx,rdi
    0x2ca19b6: mov    ebp,0x1
    0x2ca19bb: mov    esi,0x1
    0x2ca19c0: mov    edx,0x1
    0x2ca19c5: call   1fb5130 <GameCore::Lua::ScopedVirtualInstance<GameCore::Lua::ICity, GameCore::City::Instance>::GetInstance(lua_State*, int, bool)@plt>
    0x2ca19ca: test   rax,rax
    0x2ca19cd: je     2ca19e3
    0x2ca19cf: mov    rdi,rax
    0x2ca19d2: call   1f2fb50 <GameCore::City::IInstance::GetY() const@plt>
    0x2ca19d7: mov    rdi,rbx
    0x2ca19da: mov    esi,eax
    0x2ca19dc: call   1f7e260 <lua_pushinteger(lua_State*, int)@plt>
    0x2ca19e1: jmp    2ca19e5
    0x2ca19e3: xor    ebp,ebp
    0x2ca19e5: mov    eax,ebp
    0x2ca19e7: add    rsp,0x8
    0x2ca19eb: pop    rbx
    0x2ca19ec: pop    rbp
    0x2ca19ed: ret
    */
    xp2::unimplemented(0x2ca19b0);
}

// XP2 pending 0x2ca19f0
int32_t ICity::lGetLocation(lua_State * L) {
    /* XP2 assembly
    0x2ca19f0: push   rbx
    0x2ca19f1: mov    rbx,rdi
    0x2ca19f4: mov    esi,0x1
    0x2ca19f9: mov    edx,0x1
    0x2ca19fe: call   1fb5130 <GameCore::Lua::ScopedVirtualInstance<GameCore::Lua::ICity, GameCore::City::Instance>::GetInstance(lua_State*, int, bool)@plt>
    0x2ca1a03: mov    rdi,rax
    0x2ca1a06: call   1eb8090 <GameCore::City::IInstance::GetLocation() const@plt>
    0x2ca1a0b: mov    rdi,rbx
    0x2ca1a0e: mov    rsi,rax
    0x2ca1a11: call   1f65ab0 <Lua::Details::Push(lua_State*, GameCore::PlotCoord const&)@plt>
    0x2ca1a16: mov    eax,0x1
    0x2ca1a1b: pop    rbx
    0x2ca1a1c: ret
    */
    xp2::unimplemented(0x2ca19f0);
}

// XP2 pending 0x2ca1a20
int32_t ICity::lGetPlot(lua_State * L) {
    /* XP2 assembly
    0x2ca1a20: push   rbp
    0x2ca1a21: push   rbx
    0x2ca1a22: push   rax
    0x2ca1a23: mov    rbx,rdi
    0x2ca1a26: mov    ebp,0x1
    0x2ca1a2b: mov    esi,0x1
    0x2ca1a30: mov    edx,0x1
    0x2ca1a35: call   1fb5130 <GameCore::Lua::ScopedVirtualInstance<GameCore::Lua::ICity, GameCore::City::Instance>::GetInstance(lua_State*, int, bool)@plt>
    0x2ca1a3a: mov    rdi,rax
    0x2ca1a3d: call   1f8bf40 <GameCore::City::IInstance::GetPlot() const@plt>
    0x2ca1a42: test   rax,rax
    0x2ca1a45: je     2ca1a54
    0x2ca1a47: mov    rdi,rbx
    0x2ca1a4a: mov    rsi,rax
    0x2ca1a4d: call   1f48b30 <GameCore::Lua::ScopedInstance<GameCore::Lua::IMapPlot, GameCore::Map::Plot::Instance>::Push(lua_State*, GameCore::Map::Plot::Instance*)@plt>
    0x2ca1a52: jmp    2ca1a56
    0x2ca1a54: xor    ebp,ebp
    0x2ca1a56: mov    eax,ebp
    0x2ca1a58: add    rsp,0x8
    0x2ca1a5c: pop    rbx
    0x2ca1a5d: pop    rbp
    0x2ca1a5e: ret
    */
    xp2::unimplemented(0x2ca1a20);
}

// XP2 pending 0x2ca1a60
int32_t ICity::lGetOwner(lua_State * L) {
    /* XP2 assembly
    0x2ca1a60: push   rbp
    0x2ca1a61: push   rbx
    0x2ca1a62: push   rax
    0x2ca1a63: mov    rbx,rdi
    0x2ca1a66: mov    ebp,0x1
    0x2ca1a6b: mov    esi,0x1
    0x2ca1a70: mov    edx,0x1
    0x2ca1a75: call   1fb5130 <GameCore::Lua::ScopedVirtualInstance<GameCore::Lua::ICity, GameCore::City::Instance>::GetInstance(lua_State*, int, bool)@plt>
    0x2ca1a7a: test   rax,rax
    0x2ca1a7d: je     2ca1a93
    0x2ca1a7f: mov    rdi,rax
    0x2ca1a82: call   1ed4ef0 <GameCore::City::IInstance::GetOwner() const@plt>
    0x2ca1a87: mov    rdi,rbx
    0x2ca1a8a: mov    esi,eax
    0x2ca1a8c: call   1f7e260 <lua_pushinteger(lua_State*, int)@plt>
    0x2ca1a91: jmp    2ca1a95
    0x2ca1a93: xor    ebp,ebp
    0x2ca1a95: mov    eax,ebp
    0x2ca1a97: add    rsp,0x8
    0x2ca1a9b: pop    rbx
    0x2ca1a9c: pop    rbp
    0x2ca1a9d: ret
    */
    xp2::unimplemented(0x2ca1a60);
}

// XP2 pending 0x2ca1aa0
int32_t ICity::lGetOriginalOwner(lua_State * L) {
    /* XP2 assembly
    0x2ca1aa0: push   rbp
    0x2ca1aa1: push   rbx
    0x2ca1aa2: push   rax
    0x2ca1aa3: mov    rbx,rdi
    0x2ca1aa6: mov    ebp,0x1
    0x2ca1aab: mov    esi,0x1
    0x2ca1ab0: mov    edx,0x1
    0x2ca1ab5: call   1fb5130 <GameCore::Lua::ScopedVirtualInstance<GameCore::Lua::ICity, GameCore::City::Instance>::GetInstance(lua_State*, int, bool)@plt>
    0x2ca1aba: test   rax,rax
    0x2ca1abd: je     2ca1ad3
    0x2ca1abf: mov    rdi,rax
    0x2ca1ac2: call   1f5db80 <GameCore::City::IInstance::GetOriginalOwner() const@plt>
    0x2ca1ac7: mov    rdi,rbx
    0x2ca1aca: mov    esi,eax
    0x2ca1acc: call   1f7e260 <lua_pushinteger(lua_State*, int)@plt>
    0x2ca1ad1: jmp    2ca1ad5
    0x2ca1ad3: xor    ebp,ebp
    0x2ca1ad5: mov    eax,ebp
    0x2ca1ad7: add    rsp,0x8
    0x2ca1adb: pop    rbx
    0x2ca1adc: pop    rbp
    0x2ca1add: ret
    */
    xp2::unimplemented(0x2ca1aa0);
}

// XP2 pending 0x2ca1ae0
int32_t ICity::lGetName(lua_State * L) {
    /* XP2 assembly
    0x2ca1ae0: push   rbp
    0x2ca1ae1: push   rbx
    0x2ca1ae2: push   rax
    0x2ca1ae3: mov    rbx,rdi
    0x2ca1ae6: mov    esi,0x1
    0x2ca1aeb: mov    edx,0x1
    0x2ca1af0: call   1fb5130 <GameCore::Lua::ScopedVirtualInstance<GameCore::Lua::ICity, GameCore::City::Instance>::GetInstance(lua_State*, int, bool)@plt>
    0x2ca1af5: xor    ebp,ebp
    0x2ca1af7: test   rax,rax
    0x2ca1afa: je     2ca1b1a
    0x2ca1afc: mov    rcx,QWORD PTR [rax]
    0x2ca1aff: mov    rdi,rax
    0x2ca1b02: call   QWORD PTR [rcx+0x30]
    0x2ca1b05: test   rax,rax
    0x2ca1b08: je     2ca1b1a
    0x2ca1b0a: mov    rdi,rbx
    0x2ca1b0d: mov    rsi,rax
    0x2ca1b10: call   1f91d40 <lua_pushstring(lua_State*, char const*)@plt>
    0x2ca1b15: mov    ebp,0x1
    0x2ca1b1a: mov    eax,ebp
    0x2ca1b1c: add    rsp,0x8
    0x2ca1b20: pop    rbx
    0x2ca1b21: pop    rbp
    0x2ca1b22: ret
    */
    xp2::unimplemented(0x2ca1ae0);
}

// XP2 pending 0x2ca1b30
int32_t ICity::lGetBuildings(lua_State * L) {
    /* XP2 assembly
    0x2ca1b30: push   rbx
    0x2ca1b31: mov    rbx,rdi
    0x2ca1b34: mov    esi,0x1
    0x2ca1b39: mov    edx,0x1
    0x2ca1b3e: call   1fb5130 <GameCore::Lua::ScopedVirtualInstance<GameCore::Lua::ICity, GameCore::City::Instance>::GetInstance(lua_State*, int, bool)@plt>
    0x2ca1b43: mov    rdi,rax
    0x2ca1b46: call   1e85bc0 <GameCore::City::Instance::EditBuildings()@plt>
    0x2ca1b4b: mov    rdi,rbx
    0x2ca1b4e: mov    rsi,rax
    0x2ca1b51: call   1f607d0 <GameCore::Lua::ScopedInstance<GameCore::Lua::ICityBuildings, GameCore::City::Buildings>::Push(lua_State*, GameCore::City::Buildings*)@plt>
    0x2ca1b56: mov    eax,0x1
    0x2ca1b5b: pop    rbx
    0x2ca1b5c: ret
    */
    xp2::unimplemented(0x2ca1b30);
}

// XP2 pending 0x2ca1b60
int32_t ICity::lGetCitizens(lua_State * L) {
    /* XP2 assembly
    0x2ca1b60: push   rbx
    0x2ca1b61: mov    rbx,rdi
    0x2ca1b64: mov    esi,0x1
    0x2ca1b69: mov    edx,0x1
    0x2ca1b6e: call   1fb5130 <GameCore::Lua::ScopedVirtualInstance<GameCore::Lua::ICity, GameCore::City::Instance>::GetInstance(lua_State*, int, bool)@plt>
    0x2ca1b73: mov    rdi,rax
    0x2ca1b76: call   1e05240 <GameCore::City::Instance::EditCitizens()@plt>
    0x2ca1b7b: mov    rdi,rbx
    0x2ca1b7e: mov    rsi,rax
    0x2ca1b81: call   1eb4390 <GameCore::Lua::ScopedInstance<GameCore::Lua::ICityCitizens, GameCore::City::Citizens>::Push(lua_State*, GameCore::City::Citizens*)@plt>
    0x2ca1b86: mov    eax,0x1
    0x2ca1b8b: pop    rbx
    0x2ca1b8c: ret
    */
    xp2::unimplemented(0x2ca1b60);
}

// XP2 pending 0x2ca1b90
int32_t ICity::lGetGrowth(lua_State * L) {
    /* XP2 assembly
    0x2ca1b90: push   rbx
    0x2ca1b91: mov    rbx,rdi
    0x2ca1b94: mov    esi,0x1
    0x2ca1b99: mov    edx,0x1
    0x2ca1b9e: call   1fb5130 <GameCore::Lua::ScopedVirtualInstance<GameCore::Lua::ICity, GameCore::City::Instance>::GetInstance(lua_State*, int, bool)@plt>
    0x2ca1ba3: mov    rdi,rax
    0x2ca1ba6: call   1faab00 <GameCore::City::Instance::EditGrowth()@plt>
    0x2ca1bab: mov    rdi,rbx
    0x2ca1bae: mov    rsi,rax
    0x2ca1bb1: call   1e48330 <GameCore::Lua::ScopedInstance<GameCore::Lua::ICityGrowth, GameCore::City::Growth>::Push(lua_State*, GameCore::City::Growth*)@plt>
    0x2ca1bb6: mov    eax,0x1
    0x2ca1bbb: pop    rbx
    0x2ca1bbc: ret
    */
    xp2::unimplemented(0x2ca1b90);
}

// XP2 pending 0x2ca1bc0
int32_t ICity::lGetBuildQueue(lua_State * L) {
    /* XP2 assembly
    0x2ca1bc0: push   rbx
    0x2ca1bc1: mov    rbx,rdi
    0x2ca1bc4: mov    esi,0x1
    0x2ca1bc9: mov    edx,0x1
    0x2ca1bce: call   1fb5130 <GameCore::Lua::ScopedVirtualInstance<GameCore::Lua::ICity, GameCore::City::Instance>::GetInstance(lua_State*, int, bool)@plt>
    0x2ca1bd3: mov    rdi,rax
    0x2ca1bd6: call   1eace90 <GameCore::City::Instance::EditBuildQueue()@plt>
    0x2ca1bdb: mov    rdi,rbx
    0x2ca1bde: mov    rsi,rax
    0x2ca1be1: call   1f87f10 <GameCore::Lua::ScopedInstance<GameCore::Lua::ICityBuildQueue, GameCore::City::BuildQueue>::Push(lua_State*, GameCore::City::BuildQueue*)@plt>
    0x2ca1be6: mov    eax,0x1
    0x2ca1beb: pop    rbx
    0x2ca1bec: ret
    */
    xp2::unimplemented(0x2ca1bc0);
}

// XP2 pending 0x2ca1bf0
int32_t ICity::lGetDistricts(lua_State * L) {
    /* XP2 assembly
    0x2ca1bf0: push   rbx
    0x2ca1bf1: mov    rbx,rdi
    0x2ca1bf4: mov    esi,0x1
    0x2ca1bf9: mov    edx,0x1
    0x2ca1bfe: call   1fb5130 <GameCore::Lua::ScopedVirtualInstance<GameCore::Lua::ICity, GameCore::City::Instance>::GetInstance(lua_State*, int, bool)@plt>
    0x2ca1c03: mov    rdi,rax
    0x2ca1c06: call   1f9d9d0 <GameCore::City::Instance::EditDistricts()@plt>
    0x2ca1c0b: mov    rdi,rbx
    0x2ca1c0e: mov    rsi,rax
    0x2ca1c11: call   1eb5bf0 <GameCore::Lua::ScopedInstance<GameCore::Lua::ICityDistricts, GameCore::City::Districts>::Push(lua_State*, GameCore::City::Districts*)@plt>
    0x2ca1c16: mov    eax,0x1
    0x2ca1c1b: pop    rbx
    0x2ca1c1c: ret
    */
    xp2::unimplemented(0x2ca1bf0);
}

// XP2 pending 0x2ca1c20
int32_t ICity::lGetReligion(lua_State * L) {
    /* XP2 assembly
    0x2ca1c20: push   rbx
    0x2ca1c21: mov    rbx,rdi
    0x2ca1c24: mov    esi,0x1
    0x2ca1c29: mov    edx,0x1
    0x2ca1c2e: call   1fb5130 <GameCore::Lua::ScopedVirtualInstance<GameCore::Lua::ICity, GameCore::City::Instance>::GetInstance(lua_State*, int, bool)@plt>
    0x2ca1c33: mov    rdi,rax
    0x2ca1c36: call   1e59c80 <GameCore::City::Instance::EditReligion()@plt>
    0x2ca1c3b: mov    rdi,rbx
    0x2ca1c3e: mov    rsi,rax
    0x2ca1c41: call   1f32540 <GameCore::Lua::ScopedInstance<GameCore::Lua::ICityReligion, GameCore::City::Religion>::Push(lua_State*, GameCore::City::Religion*)@plt>
    0x2ca1c46: mov    eax,0x1
    0x2ca1c4b: pop    rbx
    0x2ca1c4c: ret
    */
    xp2::unimplemented(0x2ca1c20);
}

// XP2 pending 0x2ca1c50
int32_t ICity::lGetOwnedPlots(lua_State * L) {
    /* XP2 assembly
    0x2ca1c50: push   rbp
    0x2ca1c51: push   r15
    0x2ca1c53: push   r14
    0x2ca1c55: push   r13
    0x2ca1c57: push   r12
    0x2ca1c59: push   rbx
    0x2ca1c5a: sub    rsp,0x18
    0x2ca1c5e: mov    rbx,rdi
    0x2ca1c61: mov    esi,0x1
    0x2ca1c66: mov    edx,0x1
    0x2ca1c6b: call   1fb5130 <GameCore::Lua::ScopedVirtualInstance<GameCore::Lua::ICity, GameCore::City::Instance>::GetInstance(lua_State*, int, bool)@plt>
    0x2ca1c70: mov    r14,rax
    0x2ca1c73: xor    ebp,ebp
    0x2ca1c75: xor    esi,esi
    0x2ca1c77: xor    edx,edx
    0x2ca1c79: mov    rdi,rbx
    0x2ca1c7c: call   1e658d0 <lua_createtable(lua_State*, int, int)@plt>
    0x2ca1c81: call   1f67cc0 <GameCore::City::CityHexspace::GetNumPlots()@plt>
    0x2ca1c86: mov    DWORD PTR [rsp+0x4],eax
    0x2ca1c8a: test   eax,eax
    0x2ca1c8c: jle    2ca1d0d
    0x2ca1c8e: xchg   ax,ax
    0x2ca1c90: mov    esi,ebp
    0x2ca1c92: lea    ebp,[rsi+0x1]
    0x2ca1c95: mov    rdi,r14
    0x2ca1c98: call   1f0bc30 <GameCore::City::CityHexspace::GetPlotFromCityIndex(GameCore::City::Instance const*, int)@plt>
    0x2ca1c9d: mov    r12,rax
    0x2ca1ca0: test   r12,r12
    0x2ca1ca3: je     2ca1cf0
    0x2ca1ca5: mov    rax,QWORD PTR [r12]
    0x2ca1ca9: mov    rdi,r12
    0x2ca1cac: call   QWORD PTR [rax+0x38]
    0x2ca1caf: lea    r13,[rsp+0x10]
    0x2ca1cb4: mov    rdi,r13
    0x2ca1cb7: mov    rsi,rax
    0x2ca1cba: call   1edf4d0 <GameCore::Map::Plot::CityAttributes::GetOwningCity() const@plt>
    0x2ca1cbf: lea    r15,[rsp+0x8]
    0x2ca1cc4: mov    rdi,r15
    0x2ca1cc7: mov    rsi,r14
    0x2ca1cca: call   1fb23b0 <GameCore::City::IInstance::GetComponentID() const@plt>
    0x2ca1ccf: mov    rdi,r13
    0x2ca1cd2: mov    rsi,r15
    0x2ca1cd5: call   1f814a0 <GameCore::Player::ComponentID::operator==(GameCore::Player::ComponentID const&) const@plt>
    0x2ca1cda: test   al,al
    0x2ca1cdc: je     2ca1cf0
    0x2ca1cde: mov    rdi,rbx
    0x2ca1ce1: mov    rsi,r12
    0x2ca1ce4: call   1f48b30 <GameCore::Lua::ScopedInstance<GameCore::Lua::IMapPlot, GameCore::Map::Plot::Instance>::Push(lua_State*, GameCore::Map::Plot::Instance*)@plt>
    0x2ca1ce9: jmp    2ca1cf8
    0x2ca1ceb: nop    DWORD PTR [rax+rax*1+0x0]
    0x2ca1cf0: mov    rdi,rbx
    0x2ca1cf3: call   1eea980 <lua_pushnil(lua_State*)@plt>
    0x2ca1cf8: mov    esi,0xfffffffe
    0x2ca1cfd: mov    rdi,rbx
    0x2ca1d00: mov    edx,ebp
    0x2ca1d02: call   1e68e70 <lua_rawseti(lua_State*, int, int)@plt>
    0x2ca1d07: cmp    DWORD PTR [rsp+0x4],ebp
    0x2ca1d0b: jne    2ca1c90
    0x2ca1d0d: mov    eax,0x1
    0x2ca1d12: add    rsp,0x18
    0x2ca1d16: pop    rbx
    0x2ca1d17: pop    r12
    0x2ca1d19: pop    r13
    0x2ca1d1b: pop    r14
    0x2ca1d1d: pop    r15
    0x2ca1d1f: pop    rbp
    0x2ca1d20: ret
    */
    xp2::unimplemented(0x2ca1c50);
}

// XP2 pending 0x2ca1d30
int32_t ICity::lGetBuildingFaithPurchaseEnabled(lua_State * L) {
    /* XP2 assembly
    0x2ca1d30: push   rbp
    0x2ca1d31: push   r14
    0x2ca1d33: push   rbx
    0x2ca1d34: mov    rbx,rdi
    0x2ca1d37: mov    esi,0x1
    0x2ca1d3c: mov    edx,0x1
    0x2ca1d41: call   1fb5130 <GameCore::Lua::ScopedVirtualInstance<GameCore::Lua::ICity, GameCore::City::Instance>::GetInstance(lua_State*, int, bool)@plt>
    0x2ca1d46: mov    r14,rax
    0x2ca1d49: mov    esi,0x2
    0x2ca1d4e: mov    rdi,rbx
    0x2ca1d51: call   1edda40 <lua_tointeger(lua_State*, int)@plt>
    0x2ca1d56: mov    ebp,eax
    0x2ca1d58: mov    rdi,r14
    0x2ca1d5b: call   1e8c9b0 <GameCore::City::Instance::GetGold() const@plt>
    0x2ca1d60: mov    rdi,rax
    0x2ca1d63: mov    esi,ebp
    0x2ca1d65: call   1f5ba10 <GameCore::City::Gold::IsBuildingFaithPurchaseEnabled(GameCore::BuildingTypes) const@plt>
    0x2ca1d6a: movzx  esi,al
    0x2ca1d6d: mov    rdi,rbx
    0x2ca1d70: call   1f79bd0 <lua_pushboolean(lua_State*, int)@plt>
    0x2ca1d75: mov    eax,0x1
    0x2ca1d7a: pop    rbx
    0x2ca1d7b: pop    r14
    0x2ca1d7d: pop    rbp
    0x2ca1d7e: ret
    */
    xp2::unimplemented(0x2ca1d30);
}

// XP2 pending 0x2ca1d80
int32_t ICity::lSetBuildingFaithPurchaseEnabled(lua_State * L) {
    /* XP2 assembly
    0x2ca1d80: push   rbp
    0x2ca1d81: push   r14
    0x2ca1d83: push   rbx
    0x2ca1d84: mov    rbx,rdi
    0x2ca1d87: mov    esi,0x1
    0x2ca1d8c: mov    edx,0x1
    0x2ca1d91: call   1fb5130 <GameCore::Lua::ScopedVirtualInstance<GameCore::Lua::ICity, GameCore::City::Instance>::GetInstance(lua_State*, int, bool)@plt>
    0x2ca1d96: mov    r14,rax
    0x2ca1d99: mov    esi,0x2
    0x2ca1d9e: mov    rdi,rbx
    0x2ca1da1: call   1edda40 <lua_tointeger(lua_State*, int)@plt>
    0x2ca1da6: mov    ebp,eax
    0x2ca1da8: mov    esi,0x3
    0x2ca1dad: mov    rdi,rbx
    0x2ca1db0: call   1e16f30 <lua_toboolean(lua_State*, int)@plt>
    0x2ca1db5: mov    ebx,eax
    0x2ca1db7: mov    rdi,r14
    0x2ca1dba: call   1e30f90 <GameCore::City::Instance::EditGold()@plt>
    0x2ca1dbf: movzx  edx,bl
    0x2ca1dc2: mov    rdi,rax
    0x2ca1dc5: mov    esi,ebp
    0x2ca1dc7: call   1f29210 <GameCore::City::Gold::SetBuildingFaithPurchaseEnabled(GameCore::BuildingTypes, bool)@plt>
    0x2ca1dcc: xor    eax,eax
    0x2ca1dce: pop    rbx
    0x2ca1dcf: pop    r14
    0x2ca1dd1: pop    rbp
    0x2ca1dd2: ret
    */
    xp2::unimplemented(0x2ca1d80);
}

// XP2 pending 0x2ca1de0
int32_t ICity::lGetUnitFaithPurchaseEnabled(lua_State * L) {
    /* XP2 assembly
    0x2ca1de0: push   rbp
    0x2ca1de1: push   r14
    0x2ca1de3: push   rbx
    0x2ca1de4: mov    rbx,rdi
    0x2ca1de7: mov    esi,0x1
    0x2ca1dec: mov    edx,0x1
    0x2ca1df1: call   1fb5130 <GameCore::Lua::ScopedVirtualInstance<GameCore::Lua::ICity, GameCore::City::Instance>::GetInstance(lua_State*, int, bool)@plt>
    0x2ca1df6: mov    r14,rax
    0x2ca1df9: mov    esi,0x2
    0x2ca1dfe: mov    rdi,rbx
    0x2ca1e01: call   1edda40 <lua_tointeger(lua_State*, int)@plt>
    0x2ca1e06: mov    ebp,eax
    0x2ca1e08: mov    rdi,r14
    0x2ca1e0b: call   1e8c9b0 <GameCore::City::Instance::GetGold() const@plt>
    0x2ca1e10: mov    rdi,rax
    0x2ca1e13: mov    esi,ebp
    0x2ca1e15: call   1e18dc0 <GameCore::City::Gold::IsUnitFaithPurchaseEnabled(GameCore::UnitTypes) const@plt>
    0x2ca1e1a: movzx  esi,al
    0x2ca1e1d: mov    rdi,rbx
    0x2ca1e20: call   1f79bd0 <lua_pushboolean(lua_State*, int)@plt>
    0x2ca1e25: mov    eax,0x1
    0x2ca1e2a: pop    rbx
    0x2ca1e2b: pop    r14
    0x2ca1e2d: pop    rbp
    0x2ca1e2e: ret
    */
    xp2::unimplemented(0x2ca1de0);
}

// XP2 pending 0x2ca1e30
int32_t ICity::lSetUnitFaithPurchaseEnabled(lua_State * L) {
    /* XP2 assembly
    0x2ca1e30: push   rbp
    0x2ca1e31: push   r14
    0x2ca1e33: push   rbx
    0x2ca1e34: mov    rbx,rdi
    0x2ca1e37: mov    esi,0x1
    0x2ca1e3c: mov    edx,0x1
    0x2ca1e41: call   1fb5130 <GameCore::Lua::ScopedVirtualInstance<GameCore::Lua::ICity, GameCore::City::Instance>::GetInstance(lua_State*, int, bool)@plt>
    0x2ca1e46: mov    r14,rax
    0x2ca1e49: mov    esi,0x2
    0x2ca1e4e: mov    rdi,rbx
    0x2ca1e51: call   1edda40 <lua_tointeger(lua_State*, int)@plt>
    0x2ca1e56: mov    ebp,eax
    0x2ca1e58: mov    esi,0x3
    0x2ca1e5d: mov    rdi,rbx
    0x2ca1e60: call   1e16f30 <lua_toboolean(lua_State*, int)@plt>
    0x2ca1e65: mov    ebx,eax
    0x2ca1e67: mov    rdi,r14
    0x2ca1e6a: call   1e30f90 <GameCore::City::Instance::EditGold()@plt>
    0x2ca1e6f: movzx  edx,bl
    0x2ca1e72: mov    rdi,rax
    0x2ca1e75: mov    esi,ebp
    0x2ca1e77: call   1e035d0 <GameCore::City::Gold::SetUnitFaithPurchaseEnabled(GameCore::UnitTypes, bool)@plt>
    0x2ca1e7c: xor    eax,eax
    0x2ca1e7e: pop    rbx
    0x2ca1e7f: pop    r14
    0x2ca1e81: pop    rbp
    0x2ca1e82: ret
    */
    xp2::unimplemented(0x2ca1e30);
}

// XP2 pending 0x2ca1e90
int32_t ICity::lGetYield(lua_State * L) {
    /* XP2 assembly
    0x2ca1e90: push   r15
    0x2ca1e92: push   r14
    0x2ca1e94: push   rbx
    0x2ca1e95: sub    rsp,0x10
    0x2ca1e99: mov    rbx,rdi
    0x2ca1e9c: mov    esi,0x1
    0x2ca1ea1: mov    edx,0x1
    0x2ca1ea6: call   1fb5130 <GameCore::Lua::ScopedVirtualInstance<GameCore::Lua::ICity, GameCore::City::Instance>::GetInstance(lua_State*, int, bool)@plt>
    0x2ca1eab: mov    r14,rax
    0x2ca1eae: mov    esi,0x2
    0x2ca1eb3: mov    rdi,rbx
    0x2ca1eb6: call   1e8d970 <GameCore::Lua::Utility::GetNumberOrHash(lua_State*, int)@plt>
    0x2ca1ebb: lea    r15,[rsp+0x8]
    0x2ca1ec0: mov    rdi,r15
    0x2ca1ec3: mov    rsi,r14
    0x2ca1ec6: mov    edx,eax
    0x2ca1ec8: call   1f88e80 <GameCore::City::Instance::GetYield(GameCore::YieldTypes) const@plt>
    0x2ca1ecd: mov    rdi,r15
    0x2ca1ed0: call   1f44d60 <FixedPointT<8u>::AsFloat() const@plt>
    0x2ca1ed5: cvtss2sd xmm0,xmm0
    0x2ca1ed9: mov    rdi,rbx
    0x2ca1edc: call   1e24050 <lua_pushnumber(lua_State*, double)@plt>
    0x2ca1ee1: mov    eax,0x1
    0x2ca1ee6: add    rsp,0x10
    0x2ca1eea: pop    rbx
    0x2ca1eeb: pop    r14
    0x2ca1eed: pop    r15
    0x2ca1eef: ret
    */
    xp2::unimplemented(0x2ca1e90);
}

// XP2 pending 0x2ca1ef0
int32_t ICity::lGetProperty(lua_State * L) {
    /* XP2 assembly
    0x2ca1ef0: push   rbx
    0x2ca1ef1: mov    rbx,rdi
    0x2ca1ef4: mov    esi,0x1
    0x2ca1ef9: mov    edx,0x1
    0x2ca1efe: call   1fb5130 <GameCore::Lua::ScopedVirtualInstance<GameCore::Lua::ICity, GameCore::City::Instance>::GetInstance(lua_State*, int, bool)@plt>
    0x2ca1f03: mov    rdi,rax
    0x2ca1f06: call   1f4be80 <GameCore::City::IInstance::GetDynamicProperties() const@plt>
    0x2ca1f0b: mov    esi,0x2
    0x2ca1f10: mov    rdi,rbx
    0x2ca1f13: mov    rdx,rax
    0x2ca1f16: pop    rbx
    0x2ca1f17: jmp    1f32fa0 <GameCore::Lua::Utility::GetProperty(lua_State*, int, Data::TypedVariantKeyedContainer const&)@plt>
    */
    xp2::unimplemented(0x2ca1ef0);
}

// XP2 pending 0x2ca1f20
int32_t ICity::lSetProperty(lua_State * L) {
    /* XP2 assembly
    0x2ca1f20: push   r14
    0x2ca1f22: push   rbx
    0x2ca1f23: sub    rsp,0x18
    0x2ca1f27: mov    rbx,rdi
    0x2ca1f2a: mov    esi,0x1
    0x2ca1f2f: mov    edx,0x1
    0x2ca1f34: call   1fb5130 <GameCore::Lua::ScopedVirtualInstance<GameCore::Lua::ICity, GameCore::City::Instance>::GetInstance(lua_State*, int, bool)@plt>
    0x2ca1f39: mov    r14,rax
    0x2ca1f3c: mov    rdi,r14
    0x2ca1f3f: call   1f1c170 <GameCore::City::Instance::EditDynamicProperties()@plt>
    0x2ca1f44: lea    rcx,[rsp+0x4]
    0x2ca1f49: mov    esi,0x2
    0x2ca1f4e: mov    rdi,rbx
    0x2ca1f51: mov    rdx,rax
    0x2ca1f54: call   1f2b0c0 <GameCore::Lua::Utility::SetProperty(lua_State*, int, Data::TypedVariantKeyedContainer&, unsigned int*)@plt>
    0x2ca1f59: add    eax,0xfffffffd
    0x2ca1f5c: cmp    eax,0x1
    0x2ca1f5f: ja     2ca1f91
    0x2ca1f61: lea    rdi,[rsp+0x8]
    0x2ca1f66: mov    esi,0x30fbf8d2
    0x2ca1f6b: call   1e51cb0 <GameCore::Reporting::Event::Type::Type(unsigned int)@plt>
    0x2ca1f70: lea    rbx,[rsp+0x10]
    0x2ca1f75: mov    rdi,rbx
    0x2ca1f78: mov    rsi,r14
    0x2ca1f7b: call   1fb23b0 <GameCore::City::IInstance::GetComponentID() const@plt>
    0x2ca1f80: mov    edx,DWORD PTR [rsp+0x4]
    0x2ca1f84: mov    rdi,QWORD PTR [rsp+0x8]
    0x2ca1f89: mov    rsi,rbx
    0x2ca1f8c: call   1fb5910 <GameCore::Reporting::Event::Send(GameCore::Reporting::Event::Type, GameCore::Player::ComponentID const&, int)@plt>
    0x2ca1f91: xor    eax,eax
    0x2ca1f93: add    rsp,0x18
    0x2ca1f97: pop    rbx
    0x2ca1f98: pop    r14
    0x2ca1f9a: ret
    */
    xp2::unimplemented(0x2ca1f20);
}

// XP2 pending 0x2ca1fa0
int32_t ICity::lGetProperties(lua_State * L) {
    /* XP2 assembly
    0x2ca1fa0: push   r15
    0x2ca1fa2: push   r14
    0x2ca1fa4: push   rbx
    0x2ca1fa5: mov    r15,rdi
    0x2ca1fa8: mov    esi,0x1
    0x2ca1fad: mov    edx,0x1
    0x2ca1fb2: call   1fb5130 <GameCore::Lua::ScopedVirtualInstance<GameCore::Lua::ICity, GameCore::City::Instance>::GetInstance(lua_State*, int, bool)@plt>
    0x2ca1fb7: mov    rdi,rax
    0x2ca1fba: call   1f1c170 <GameCore::City::Instance::EditDynamicProperties()@plt>
    0x2ca1fbf: mov    r14,rax
    0x2ca1fc2: call   1f614b0 <GameCore::Context::Globals::GetScriptSystem()@plt>
    0x2ca1fc7: mov    rbx,QWORD PTR [rax]
    0x2ca1fca: mov    ecx,0x1
    0x2ca1fcf: mov    rdi,rax
    0x2ca1fd2: mov    rsi,r15
    0x2ca1fd5: mov    rdx,r14
    0x2ca1fd8: call   QWORD PTR [rbx+0xa8]
    0x2ca1fde: mov    eax,0x1
    0x2ca1fe3: pop    rbx
    0x2ca1fe4: pop    r14
    0x2ca1fe6: pop    r15
    0x2ca1fe8: ret
    */
    xp2::unimplemented(0x2ca1fa0);
}

// XP2 pending 0x2ca1ff0
int32_t ICity::lAttachModifierByID(lua_State * L) {
    /* XP2 assembly
    0x2ca1ff0: push   r15
    0x2ca1ff2: push   r14
    0x2ca1ff4: push   rbx
    0x2ca1ff5: sub    rsp,0x40
    0x2ca1ff9: mov    r15,rdi
    0x2ca1ffc: mov    esi,0x1
    0x2ca2001: mov    edx,0x1
    0x2ca2006: call   1fb5130 <GameCore::Lua::ScopedVirtualInstance<GameCore::Lua::ICity, GameCore::City::Instance>::GetInstance(lua_State*, int, bool)@plt>
    0x2ca200b: mov    r14,rax
    0x2ca200e: mov    esi,0x2
    0x2ca2013: mov    rdi,r15
    0x2ca2016: call   1ebce50 <lua_tostring(lua_State*, int)@plt>
    0x2ca201b: mov    rbx,rax
    0x2ca201e: xorps  xmm0,xmm0
    0x2ca2021: movaps XMMWORD PTR [rsp+0x10],xmm0
    0x2ca2026: mov    QWORD PTR [rsp+0x20],0x0
    0x2ca202f: mov    rdi,rbx
    0x2ca2032: call   1efa060 <std::__1::char_traits<char>::length(char const*)@plt>
    0x2ca2037: lea    rdi,[rsp+0x10]
    0x2ca203c: mov    rsi,rbx
    0x2ca203f: mov    rdx,rax
    0x2ca2042: call   1faa3f0 <std::__1::basic_string<char, std::__1::char_traits<char>, std::__1::allocator<char> >::__init(char const*, unsigned long)@plt>
    0x2ca2047: call   1f78450 <GameCore::Context::Globals::GetGame()@plt>
    0x2ca204c: mov    rdi,rax
    0x2ca204f: call   1e51650 <GameCore::Game::Instance::GetGameEffects()@plt>
    0x2ca2054: mov    rbx,rax
    0x2ca2057: test   rbx,rbx
    0x2ca205a: je     2ca20a3
    0x2ca205c: mov    rdi,rsp
    0x2ca205f: mov    rsi,r14
    0x2ca2062: call   1e19f20 <GameEffects::MakeObject(GameCore::City::Instance const*)@plt>
    0x2ca2067: mov    rdi,rbx
    0x2ca206a: call   1f027c0 <GameEffects::Instance::GetModifierSystem()@plt>
    0x2ca206f: lea    rdi,[rsp+0x28]
    0x2ca2074: mov    rdx,rsp
    0x2ca2077: lea    rcx,[rsp+0x10]
    0x2ca207c: mov    r8d,0x1
    0x2ca2082: mov    rsi,rax
    0x2ca2085: call   1e18610 <GameEffects::ModifierSystem::AttachModifier(std::__1::shared_ptr<GameEffects::IModifierObject> const&, std::__1::basic_string<char, std::__1::char_traits<char>, std::__1::allocator<char> > const&, bool)@plt>
    0x2ca208a: cmp    DWORD PTR [rsp+0x28],0x0
    0x2ca208f: je     2ca20b2
    0x2ca2091: lea    rdi,[rsp+0x28]
    0x2ca2096: call   1f2f630 <GameEffects::AttachModifierResult::~AttachModifierResult()@plt>
    0x2ca209b: mov    rdi,rsp
    0x2ca209e: call   1e88af0 <std::__1::shared_ptr<GameEffects::IModifierObject>::~shared_ptr()@plt>
    0x2ca20a3: mov    esi,0xffffffff
    0x2ca20a8: mov    rdi,r15
    0x2ca20ab: call   1f7e260 <lua_pushinteger(lua_State*, int)@plt>
    0x2ca20b0: jmp    2ca20d9
    0x2ca20b2: mov    rdi,QWORD PTR [rsp+0x30]
    0x2ca20b7: mov    rax,QWORD PTR [rdi]
    0x2ca20ba: call   QWORD PTR [rax+0x10]
    0x2ca20bd: mov    rdi,r15
    0x2ca20c0: mov    esi,eax
    0x2ca20c2: call   1f7e260 <lua_pushinteger(lua_State*, int)@plt>
    0x2ca20c7: lea    rdi,[rsp+0x28]
    0x2ca20cc: call   1f2f630 <GameEffects::AttachModifierResult::~AttachModifierResult()@plt>
    0x2ca20d1: mov    rdi,rsp
    0x2ca20d4: call   1e88af0 <std::__1::shared_ptr<GameEffects::IModifierObject>::~shared_ptr()@plt>
    0x2ca20d9: lea    rdi,[rsp+0x10]
    0x2ca20de: call   1f26280 <std::__1::basic_string<char, std::__1::char_traits<char>, std::__1::allocator<char> >::~basic_string()@plt>
    0x2ca20e3: mov    eax,0x1
    0x2ca20e8: add    rsp,0x40
    0x2ca20ec: pop    rbx
    0x2ca20ed: pop    r14
    0x2ca20ef: pop    r15
    0x2ca20f1: ret
    0x2ca20f2: mov    rbx,rax
    0x2ca20f5: lea    rdi,[rsp+0x28]
    0x2ca20fa: call   1f2f630 <GameEffects::AttachModifierResult::~AttachModifierResult()@plt>
    0x2ca20ff: jmp    2ca2106
    0x2ca2101: jmp    2ca2110
    0x2ca2103: mov    rbx,rax
    0x2ca2106: mov    rdi,rsp
    0x2ca2109: call   1e88af0 <std::__1::shared_ptr<GameEffects::IModifierObject>::~shared_ptr()@plt>
    0x2ca210e: jmp    2ca2113
    0x2ca2110: mov    rbx,rax
    0x2ca2113: lea    rdi,[rsp+0x10]
    0x2ca2118: call   1f26280 <std::__1::basic_string<char, std::__1::char_traits<char>, std::__1::allocator<char> >::~basic_string()@plt>
    0x2ca211d: mov    rdi,rbx
    0x2ca2120: call   1f76d40 <_Unwind_Resume@plt>
    */
    xp2::unimplemented(0x2ca1ff0);
}

// Linux XP2 RVA 0x2ca2130
ICity::ICity() = default;

// XP2 pending 0x2ca2150
int32_t ICity::lGetPopulation(lua_State * L) {
    /* XP2 assembly
    0x2ca2150: mov    rsi,QWORD PTR [rip+0xe7b381]        # 3b1d4d8 <GameCore::City::Instance::GetPopulation() const+0x1b38918>
    0x2ca2157: xor    edx,edx
    0x2ca2159: jmp    1f02420 <int GameCore::Lua::MethodWrapper<GameCore::Lua::ICity, GameCore::City::Instance>::BasicLuaMethod<int>(lua_State*, int (GameCore::City::Instance::*)() const)@plt>
    */
    xp2::unimplemented(0x2ca2150);
}

// XP2 pending 0x2ca2160
int32_t ICity::lChangePopulation(lua_State * L) {
    /* XP2 assembly
    0x2ca2160: mov    rsi,QWORD PTR [rip+0xe67599]        # 3b09700 <GameCore::City::Instance::ChangePopulation(int)+0x1274a10>
    0x2ca2167: xor    edx,edx
    0x2ca2169: jmp    1ed02c0 <int GameCore::Lua::MethodWrapper<GameCore::Lua::ICity, GameCore::City::Instance>::BasicLuaMethod<int>(lua_State*, void (GameCore::City::Instance::*)(int))@plt>
    */
    xp2::unimplemented(0x2ca2160);
}

// XP2 pending 0x2ca2170
int32_t ICity::lSetName(lua_State * L) {
    /* XP2 assembly
    0x2ca2170: mov    rsi,QWORD PTR [rip+0xe788e9]        # 3b1aa60 <GameCore::City::Instance::SetName(char const*)+0x1285f10>
    0x2ca2177: xor    edx,edx
    0x2ca2179: jmp    1f133a0 <int GameCore::Lua::MethodWrapper<GameCore::Lua::ICity, GameCore::City::Instance>::BasicLuaMethod<char const*>(lua_State*, void (GameCore::City::Instance::*)(char const*))@plt>
    */
    xp2::unimplemented(0x2ca2170);
}

} // namespace GameCore::Lua
