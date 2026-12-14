#include "GameCore/Lua/Utility/functions.hpp"
#include "c6/found_city/found_city.hpp"
#include "GameCore/Lua/ICity.hpp"
#include "GameCore/Lua/ICityBuildQueue.hpp"
#include "GameCore/Lua/ICityCitizens.hpp"
#include "GameCore/Lua/ICityReligion.hpp"
#include "GameCore/Lua/ScriptMap.hpp"
#include "c6/modifiers/events/effect_owners.hpp"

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

// Linux XP2 RVA 0x2ca1930
int32_t ICity::lGetID(lua_State* L) {
    auto* city = GetInstance(L, 1);
    if (!city) return 0;
    lua_pushinteger(L, int(city->GetID()));
    return 1;
}

// Linux XP2 RVA 0x2ca1970
int32_t ICity::lGetX(lua_State* L) {
    auto* city = GetInstance(L, 1);
    if (!city) return 0;
    lua_pushinteger(L, int(city->GetX()));
    return 1;
}

// Linux XP2 RVA 0x2ca19b0
int32_t ICity::lGetY(lua_State* L) {
    auto* city = GetInstance(L, 1);
    if (!city) return 0;
    lua_pushinteger(L, int(city->GetY()));
    return 1;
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

// Linux XP2 RVA 0x2ca1a60
int32_t ICity::lGetOwner(lua_State* L) {
    auto* city = GetInstance(L, 1);
    if (!city) return 0;
    lua_pushinteger(L, int(city->GetOwner()));
    return 1;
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

// Linux XP2 RVA 0x2ca1b60
int32_t ICity::lGetCitizens(lua_State* L) {
    auto* city = GetInstance(L, 1);
    ICityCitizens::Push(L, &city->EditCitizens());
    return 1;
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

// Linux XP2 RVA 0x2ca1bc0
int32_t ICity::lGetBuildQueue(lua_State* L) {
    auto* city = GetInstance(L, 1);
    ICityBuildQueue::Push(L, &city->EditBuildQueue());
    return 1;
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

// Linux XP2 RVA 0x2ca1c20
int32_t ICity::lGetReligion(lua_State* L) {
    auto* city = GetInstance(L, 1);
    ICityReligion::Push(L, &city->EditReligion());
    return 1;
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

// Linux XP2 RVA 0x2ca1d30
int32_t ICity::lGetBuildingFaithPurchaseEnabled(lua_State* L) {
    auto* city = GetInstance(L, 1);
    const int index = int(lua_tointeger(L, 2));
    if (index != -1 && unsigned(index) >= city->GetGold().building_faith.size())
        return luaL_error(L, "Invalid building index.");
    lua_pushboolean(L, city->GetGold().IsBuildingFaithPurchaseEnabled(index));
    return 1;
}

// Linux XP2 RVA 0x2ca1d80
int32_t ICity::lSetBuildingFaithPurchaseEnabled(lua_State* L) {
    auto* city = GetInstance(L, 1);
    const int index = int(lua_tointeger(L, 2));
    const bool enabled = lua_toboolean(L, 3);
    if (index != -1 && unsigned(index) >= city->GetGold().building_faith.size())
        return luaL_error(L, "Invalid building index.");
    city->EditGold().SetBuildingFaithPurchaseEnabled(index, enabled);
    return 0;
}

// Linux XP2 RVA 0x2ca1de0
int32_t ICity::lGetUnitFaithPurchaseEnabled(lua_State* L) {
    auto* city = GetInstance(L, 1);
    const int index = int(lua_tointeger(L, 2));
    if (index != -1 && unsigned(index) >= city->GetGold().unit_faith.size())
        return luaL_error(L, "Invalid unit index.");
    lua_pushboolean(L, city->GetGold().IsUnitFaithPurchaseEnabled(index));
    return 1;
}

// Linux XP2 RVA 0x2ca1e30
int32_t ICity::lSetUnitFaithPurchaseEnabled(lua_State* L) {
    auto* city = GetInstance(L, 1);
    const int index = int(lua_tointeger(L, 2));
    const bool enabled = lua_toboolean(L, 3);
    if (index != -1 && unsigned(index) >= city->GetGold().unit_faith.size())
        return luaL_error(L, "Invalid unit index.");
    city->EditGold().SetUnitFaithPurchaseEnabled(index, enabled);
    return 0;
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

// Linux XP2 RVA 0x2ca1ef0
int32_t ICity::lGetProperty(lua_State* L) {
    auto* owner = GetInstance(L, 1);
    return Utility::GetProperty(L, 2, owner->GetDynamicProperties());
}

// Linux XP2 RVA 0x2ca1f20
int32_t ICity::lSetProperty(lua_State* L) {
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
    auto* owner = GetInstance(L, 1);
    unsigned key;
    Utility::SetProperty(L, 2, owner->EditDynamicProperties(), &key);
    return 0;
}

// Linux XP2 RVA 0x2ca1fa0
int32_t ICity::lGetProperties(lua_State* L) {
    Utility::PushProperties(L, GetInstance(L, 1)->EditDynamicProperties());
    return 1;
}

// Linux XP2 RVA 0x2ca1ff0
int32_t ICity::lAttachModifierByID(lua_State* L) {
    auto* city = GetInstance(L, 1);
    const auto* name = lua_tolstring(L, 2, nullptr);
    if (!name) return luaL_error(L, "Missing modifier ID.");
    auto& host = ScriptMapBindings::Get(L);
    if (auto* system = host.map.world.game.GetGameEffects()) {
        if (!host.objects) return luaL_error(L, "Missing modifier object cache.");
        auto owner = host.objects->MakeObject(city);
        auto result = system->AttachModifier(owner, name, true);
        if (result.code == 0) {
            lua_pushinteger(L, result.modifier->GetInstanceId());
            return 1;
        }
    }
    lua_pushinteger(L, -1);
    return 1;
}

// Linux XP2 RVA 0x2ca2130
ICity::ICity() = default;

// Linux XP2 RVA 0x2ca2150
int32_t ICity::lGetPopulation(lua_State* L) {
    auto* city = GetInstance(L, 1);
    Args::pushValue(L, city->city.GetPopulation());
    return 1;
}

// Linux XP2 RVA 0x2ca2160
int32_t ICity::lChangePopulation(lua_State* L) {
    auto* city = GetInstance(L, 1);
    const int delta = Args::toValue<int>(L, 2);
    auto& world = ScriptMapBindings::Get(L).map.world.build.game;
    if (!world.workers) return luaL_error(L, "Missing city worker inputs.");
    c6::PopulationEffects effects{city->EditCitizens(), world.workers(*city),
                                  &city->EditReligion(), &world.religions};
    city->city.ChangePopulation(delta, &effects);
    return 0;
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
