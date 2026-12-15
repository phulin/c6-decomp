#include "GameCore/Cache/Lua/IDistrict.hpp"

namespace GameCore::Cache::Lua {

// Linux XP2 RVA 0x27815a0
void IDistrict::Register(lua_State* L) {
    if (!ms_pkInitializer) ms_pkInitializer = std::make_shared<IDistrict>();
}

// Linux XP2 RVA 0x2781620
void IDistrict::PushMethods(lua_State* L, int t) {
    GameCore::Lua::detail::setMethod(L, t, "GetX", lGetX);
    GameCore::Lua::detail::setMethod(L, t, "GetY", lGetY);
    GameCore::Lua::detail::setMethod(L, t, "GetLocation", lGetLocation);
    GameCore::Lua::detail::setMethod(L, t, "GetID", lGetID);
    GameCore::Lua::detail::setMethod(L, t, "IsComplete", lIsComplete);
    GameCore::Lua::detail::setMethod(L, t, "IsPillaged", lIsPillaged);
    GameCore::Lua::detail::setMethod(L, t, "GetOwner", lGetOwner);
    GameCore::Lua::detail::setMethod(L, t, "GetCity", lGetCity);
    GameCore::Lua::detail::setMethod(L, t, "GetType", lGetType);
    GameCore::Lua::detail::setMethod(L, t, "GetDamage", lGetDamage);
    GameCore::Lua::detail::setMethod(L, t, "GetMaxDamage", lGetMaxDamage);
    GameCore::Lua::detail::setMethod(L, t, "GetBaseDefenseStrength", lGetBaseDefenseStrength);
    GameCore::Lua::detail::setMethod(L, t, "GetDefenseStrength", lGetDefenseStrength);
    GameCore::Lua::detail::setMethod(L, t, "GetAttackStrength", lGetAttackStrength);
    GameCore::Lua::detail::setMethod(L, t, "CanAttack", lCanAttack);
    GameCore::Lua::detail::setMethod(L, t, "GetYield", lGetYield);
    GameCore::Lua::detail::setMethod(L, t, "GetAdjacencyYield", lGetAdjacencyYield);
    GameCore::Lua::detail::setMethod(L, t, "GetComponentID", lGetComponentID);
    GameCore::Lua::detail::setMethod(L, t, "GetAirUnitCount", lGetAirUnitCount);
    GameCore::Lua::detail::setMethod(L, t, "GetAirUnits", lGetAirUnits);
    GameCore::Lua::detail::setMethod(L, t, "GetAirSlots", lGetAirSlots);
    GameCore::Lua::detail::setMethod(L, t, "GetReligionHealRate", lGetReligionHealRate);
    GameCore::Lua::detail::setMethod(L, t, "GetExtraRegionalRange", lGetExtraRegionalRange);
    GameCore::Lua::detail::setMethod(L, t, "GetExtraRegionalEntertainment", lGetExtraRegionalEntertainment);
    GameCore::Lua::detail::setMethod(L, t, "IsUnderSiege", lIsUnderSiege);
}

// XP2 pending 0x2781a80
int32_t IDistrict::lGetLocation(lua_State * L) {
    /* XP2 assembly
    0x2781a80: push   r14
    0x2781a82: push   rbx
    0x2781a83: push   rax
    0x2781a84: mov    rbx,rdi
    0x2781a87: mov    esi,0x1
    0x2781a8c: mov    edx,0x1
    0x2781a91: call   1fa9600 <GameCore::Lua::ScopedVirtualInstance<GameCore::Cache::Lua::IDistrict, GameCore::Cache::District::Instance>::GetInstance(lua_State*, int, bool)@plt>
    0x2781a96: mov    r14,rsp
    0x2781a99: mov    rdi,r14
    0x2781a9c: mov    rsi,rax
    0x2781a9f: call   1eadfa0 <GameCore::Cache::District::Instance::GetLocation() const@plt>
    0x2781aa4: mov    rdi,rbx
    0x2781aa7: mov    rsi,r14
    0x2781aaa: call   1f65ab0 <Lua::Details::Push(lua_State*, GameCore::PlotCoord const&)@plt>
    0x2781aaf: mov    eax,0x1
    0x2781ab4: add    rsp,0x8
    0x2781ab8: pop    rbx
    0x2781ab9: pop    r14
    0x2781abb: ret
    */
    xp2::unimplemented(0x2781a80);
}

// XP2 pending 0x2781ac0
int32_t IDistrict::lGetCity(lua_State * L) {
    /* XP2 assembly
    0x2781ac0: push   rbp
    0x2781ac1: push   r14
    0x2781ac3: push   rbx
    0x2781ac4: sub    rsp,0x10
    0x2781ac8: mov    rbx,rdi
    0x2781acb: mov    ebp,0x1
    0x2781ad0: mov    esi,0x1
    0x2781ad5: mov    edx,0x1
    0x2781ada: call   1fa9600 <GameCore::Lua::ScopedVirtualInstance<GameCore::Cache::Lua::IDistrict, GameCore::Cache::District::Instance>::GetInstance(lua_State*, int, bool)@plt>
    0x2781adf: test   rax,rax
    0x2781ae2: je     2781b09
    0x2781ae4: lea    r14,[rsp+0x8]
    0x2781ae9: mov    rdi,r14
    0x2781aec: mov    rsi,rax
    0x2781aef: call   1e789a0 <GameCore::Cache::District::Instance::GetCityID() const@plt>
    0x2781af4: mov    rdi,r14
    0x2781af7: call   1eae990 <GameCore::Cache::City::Manager::GetCity(GameCore::Player::ComponentID const&)@plt>
    0x2781afc: mov    rdi,rbx
    0x2781aff: mov    rsi,rax
    0x2781b02: call   1e6c1d0 <GameCore::Lua::ScopedVirtualInstance<GameCore::Cache::Lua::ICity, GameCore::Cache::City::Instance>::Push(lua_State*, GameCore::Cache::City::Instance*)@plt>
    0x2781b07: jmp    2781b0b
    0x2781b09: xor    ebp,ebp
    0x2781b0b: mov    eax,ebp
    0x2781b0d: add    rsp,0x10
    0x2781b11: pop    rbx
    0x2781b12: pop    r14
    0x2781b14: pop    rbp
    0x2781b15: ret
    */
    xp2::unimplemented(0x2781ac0);
}

// XP2 pending 0x2781b20
int32_t IDistrict::lGetComponentID(lua_State * L) {
    /* XP2 assembly
    0x2781b20: push   r14
    0x2781b22: push   rbx
    0x2781b23: push   rax
    0x2781b24: mov    rbx,rdi
    0x2781b27: mov    esi,0x1
    0x2781b2c: mov    edx,0x1
    0x2781b31: call   1fa9600 <GameCore::Lua::ScopedVirtualInstance<GameCore::Cache::Lua::IDistrict, GameCore::Cache::District::Instance>::GetInstance(lua_State*, int, bool)@plt>
    0x2781b36: mov    r14,rsp
    0x2781b39: mov    rdi,r14
    0x2781b3c: mov    rsi,rax
    0x2781b3f: call   1f74100 <GameCore::Cache::District::Instance::GetComponentID() const@plt>
    0x2781b44: mov    rdi,rbx
    0x2781b47: mov    rsi,r14
    0x2781b4a: call   1e220b0 <Lua::Details::Push(lua_State*, GameCore::Player::ComponentID const&)@plt>
    0x2781b4f: mov    eax,0x1
    0x2781b54: add    rsp,0x8
    0x2781b58: pop    rbx
    0x2781b59: pop    r14
    0x2781b5b: ret
    */
    xp2::unimplemented(0x2781b20);
}

// XP2 pending 0x2781b60
int32_t IDistrict::lGetAirUnits(lua_State * L) {
    /* XP2 assembly
    0x2781b60: push   rbp
    0x2781b61: push   r15
    0x2781b63: push   r14
    0x2781b65: push   r13
    0x2781b67: push   r12
    0x2781b69: push   rbx
    0x2781b6a: sub    rsp,0x38
    0x2781b6e: mov    r14,rdi
    0x2781b71: lea    rdi,[rsp+0x20]
    0x2781b76: call   1f33080 <Types::Vector<GameCore::Player::ComponentID, Types::LinearAlloc::Default<1u, 0u> >::Vector()@plt>
    0x2781b7b: mov    rdi,rsp
    0x2781b7e: call   1e7a1d0 <Types::Vector<GameCore::Cache::Unit::Instance const*, Types::LinearAlloc::Default<1u, 0u> >::Vector()@plt>
    0x2781b83: mov    esi,0x1
    0x2781b88: mov    edx,0x1
    0x2781b8d: mov    rdi,r14
    0x2781b90: call   1fa9600 <GameCore::Lua::ScopedVirtualInstance<GameCore::Cache::Lua::IDistrict, GameCore::Cache::District::Instance>::GetInstance(lua_State*, int, bool)@plt>
    0x2781b95: test   rax,rax
    0x2781b98: je     2781c3e
    0x2781b9e: lea    rsi,[rsp+0x20]
    0x2781ba3: mov    rdi,rax
    0x2781ba6: call   1f0aeb0 <GameCore::Cache::District::Instance::GetAirUnits(Types::Vector<GameCore::Player::ComponentID, Types::LinearAlloc::Default<1u, 0u> >&)@plt>
    0x2781bab: lea    rbp,[rsp+0x20]
    0x2781bb0: mov    rdi,rbp
    0x2781bb3: call   1f8e450 <Types::Vector<GameCore::Player::ComponentID, Types::LinearAlloc::Default<1u, 0u> >::begin()@plt>
    0x2781bb8: mov    rbx,rax
    0x2781bbb: mov    rdi,rbp
    0x2781bbe: call   1fa8980 <Types::Vector<GameCore::Player::ComponentID, Types::LinearAlloc::Default<1u, 0u> >::end()@plt>
    0x2781bc3: cmp    rbx,rax
    0x2781bc6: je     2781c3e
    0x2781bc8: mov    r15,rsp
    0x2781bcb: lea    r12,[rsp+0x18]
    0x2781bd0: lea    r13,[rsp+0x20]
    0x2781bd5: data16 cs nop WORD PTR [rax+rax*1+0x0]
    0x2781be0: mov    rdi,rbx
    0x2781be3: call   1ec25c0 <GameCore::Player::ComponentID::IsValid() const@plt>
    0x2781be8: test   al,al
    0x2781bea: je     2781c2d
    0x2781bec: mov    rdi,rbx
    0x2781bef: call   1f37400 <GameCore::Player::ComponentID::GetOwner() const@plt>
    0x2781bf4: mov    edi,eax
    0x2781bf6: call   1f389b0 <GameCore::Cache::Context::GetPlayer(GameCore::PlayerTypes)@plt>
    0x2781bfb: mov    rdi,rax
    0x2781bfe: call   1e5f520 <GameCore::Cache::Player::Instance::GetUnits() const@plt>
    0x2781c03: mov    rbp,rax
    0x2781c06: mov    rdi,rbx
    0x2781c09: call   1f74f10 <GameCore::Player::ComponentID::GetID() const@plt>
    0x2781c0e: mov    rdi,rbp
    0x2781c11: mov    esi,eax
    0x2781c13: call   1f8c6c0 <GameCore::Cache::Player::Units::Find(unsigned int) const@plt>
    0x2781c18: test   rax,rax
    0x2781c1b: je     2781c2d
    0x2781c1d: mov    QWORD PTR [rsp+0x18],rax
    0x2781c22: mov    rdi,r15
    0x2781c25: mov    rsi,r12
    0x2781c28: call   1f51920 <Types::Vector<GameCore::Cache::Unit::Instance const*, Types::LinearAlloc::Default<1u, 0u> >::push_back(GameCore::Cache::Unit::Instance const*&&)@plt>
    0x2781c2d: add    rbx,0x8
    0x2781c31: mov    rdi,r13
    0x2781c34: call   1fa8980 <Types::Vector<GameCore::Player::ComponentID, Types::LinearAlloc::Default<1u, 0u> >::end()@plt>
    0x2781c39: cmp    rbx,rax
    0x2781c3c: jne    2781be0
    0x2781c3e: mov    rdi,rsp
    0x2781c41: call   1ee22e0 <Types::Vector<GameCore::Cache::Unit::Instance const*, Types::LinearAlloc::Default<1u, 0u> >::size() const@plt>
    0x2781c46: xor    esi,esi
    0x2781c48: test   eax,eax
    0x2781c4a: setne  sil
    0x2781c4e: mov    rdi,r14
    0x2781c51: call   1f79bd0 <lua_pushboolean(lua_State*, int)@plt>
    0x2781c56: mov    rdi,rsp
    0x2781c59: call   1ee22e0 <Types::Vector<GameCore::Cache::Unit::Instance const*, Types::LinearAlloc::Default<1u, 0u> >::size() const@plt>
    0x2781c5e: xor    edx,edx
    0x2781c60: mov    rdi,r14
    0x2781c63: mov    esi,eax
    0x2781c65: call   1e658d0 <lua_createtable(lua_State*, int, int)@plt>
    0x2781c6a: mov    rbp,rsp
    0x2781c6d: mov    rdi,rbp
    0x2781c70: call   1e52870 <Types::Vector<GameCore::Cache::Unit::Instance const*, Types::LinearAlloc::Default<1u, 0u> >::begin()@plt>
    0x2781c75: mov    rbx,rax
    0x2781c78: mov    rdi,rbp
    0x2781c7b: call   1e3b430 <Types::Vector<GameCore::Cache::Unit::Instance const*, Types::LinearAlloc::Default<1u, 0u> >::end()@plt>
    0x2781c80: cmp    rbx,rax
    0x2781c83: je     2781cbe
    0x2781c85: mov    ebp,0x1
    0x2781c8a: mov    r15,rsp
    0x2781c8d: nop    DWORD PTR [rax]
    0x2781c90: mov    rsi,QWORD PTR [rbx]
    0x2781c93: mov    rdi,r14
    0x2781c96: call   1e80e50 <GameCore::Lua::ScopedVirtualInstance<GameCore::Cache::Lua::IUnit, GameCore::Cache::Unit::Instance>::Push(lua_State*, GameCore::Cache::Unit::Instance*)@plt>
    0x2781c9b: mov    esi,0xfffffffe
    0x2781ca0: mov    rdi,r14
    0x2781ca3: mov    edx,ebp
    0x2781ca5: call   1e68e70 <lua_rawseti(lua_State*, int, int)@plt>
    0x2781caa: add    ebp,0x1
    0x2781cad: add    rbx,0x8
    0x2781cb1: mov    rdi,r15
    0x2781cb4: call   1e3b430 <Types::Vector<GameCore::Cache::Unit::Instance const*, Types::LinearAlloc::Default<1u, 0u> >::end()@plt>
    0x2781cb9: cmp    rbx,rax
    0x2781cbc: jne    2781c90
    0x2781cbe: mov    rdi,rsp
    0x2781cc1: call   1e0a780 <Types::Vector<GameCore::Cache::Unit::Instance const*, Types::LinearAlloc::Default<1u, 0u> >::~Vector()@plt>
    0x2781cc6: lea    rdi,[rsp+0x20]
    0x2781ccb: call   1f312c0 <Types::Vector<GameCore::Player::ComponentID, Types::LinearAlloc::Default<1u, 0u> >::~Vector()@plt>
    0x2781cd0: mov    eax,0x2
    0x2781cd5: add    rsp,0x38
    0x2781cd9: pop    rbx
    0x2781cda: pop    r12
    0x2781cdc: pop    r13
    0x2781cde: pop    r14
    0x2781ce0: pop    r15
    0x2781ce2: pop    rbp
    0x2781ce3: ret
    0x2781ce4: mov    rbx,rax
    0x2781ce7: jmp    2781cfc
    0x2781ce9: jmp    2781cf1
    0x2781ceb: jmp    2781cf1
    0x2781ced: jmp    2781cf1
    0x2781cef: jmp    2781cf1
    0x2781cf1: mov    rbx,rax
    0x2781cf4: mov    rdi,rsp
    0x2781cf7: call   1e0a780 <Types::Vector<GameCore::Cache::Unit::Instance const*, Types::LinearAlloc::Default<1u, 0u> >::~Vector()@plt>
    0x2781cfc: lea    rdi,[rsp+0x20]
    0x2781d01: call   1f312c0 <Types::Vector<GameCore::Player::ComponentID, Types::LinearAlloc::Default<1u, 0u> >::~Vector()@plt>
    0x2781d06: mov    rdi,rbx
    0x2781d09: call   1f76d40 <_Unwind_Resume@plt>
    */
    xp2::unimplemented(0x2781b60);
}

// XP2 pending 0x2781d10
int32_t IDistrict::lGetReligionHealRate(lua_State * L) {
    /* XP2 assembly
    0x2781d10: push   rbx
    0x2781d11: mov    rbx,rdi
    0x2781d14: mov    esi,0x1
    0x2781d19: mov    edx,0x1
    0x2781d1e: call   1fa9600 <GameCore::Lua::ScopedVirtualInstance<GameCore::Cache::Lua::IDistrict, GameCore::Cache::District::Instance>::GetInstance(lua_State*, int, bool)@plt>
    0x2781d23: mov    rcx,QWORD PTR [rip+0x138dd4e]        # 3b0fa78 <GameCore::YIELD_FAITH-0xf7e7c>
    0x2781d2a: mov    esi,DWORD PTR [rcx]
    0x2781d2c: mov    rdi,rax
    0x2781d2f: call   1e8ead0 <GameCore::Cache::District::Instance::GetYieldIncludingBuildings(GameCore::YieldTypes) const@plt>
    0x2781d34: mov    rdi,rbx
    0x2781d37: mov    esi,eax
    0x2781d39: call   1f7e260 <lua_pushinteger(lua_State*, int)@plt>
    0x2781d3e: mov    eax,0x1
    0x2781d43: pop    rbx
    0x2781d44: ret
    */
    xp2::unimplemented(0x2781d10);
}

// Linux XP2 RVA 0x2781d50
IDistrict::IDistrict() = default;

// XP2 pending 0x2781d70
int32_t IDistrict::lGetX(lua_State * L) {
    /* XP2 assembly
    0x2781d70: mov    rsi,QWORD PTR [rip+0x138c431]        # 3b0e1a8 <GameCore::Cache::District::Instance::GetX() const+0x138c1b8>
    0x2781d77: xor    edx,edx
    0x2781d79: jmp    1f95600 <int GameCore::Lua::MethodWrapper<GameCore::Cache::Lua::IDistrict, GameCore::Cache::District::Instance>::BasicLuaMethod<int>(lua_State*, int (GameCore::Cache::District::Instance::*)() const)@plt>
    */
    xp2::unimplemented(0x2781d70);
}

// XP2 pending 0x2781d80
int32_t IDistrict::lGetY(lua_State * L) {
    /* XP2 assembly
    0x2781d80: mov    rsi,QWORD PTR [rip+0x139b761]        # 3b1d4e8 <GameCore::Cache::District::Instance::GetY() const+0x139b4e8>
    0x2781d87: xor    edx,edx
    0x2781d89: jmp    1f95600 <int GameCore::Lua::MethodWrapper<GameCore::Cache::Lua::IDistrict, GameCore::Cache::District::Instance>::BasicLuaMethod<int>(lua_State*, int (GameCore::Cache::District::Instance::*)() const)@plt>
    */
    xp2::unimplemented(0x2781d80);
}

// XP2 pending 0x2781d90
int32_t IDistrict::lGetID(lua_State * L) {
    /* XP2 assembly
    0x2781d90: mov    rsi,QWORD PTR [rip+0x1387971]        # 3b09708 <GameCore::Cache::District::Instance::GetID() const+0x13ee3a8>
    0x2781d97: xor    edx,edx
    0x2781d99: jmp    1f45220 <int GameCore::Lua::MethodWrapper<GameCore::Cache::Lua::IDistrict, GameCore::Cache::District::Instance>::BasicLuaMethod<unsigned int>(lua_State*, unsigned int (GameCore::Cache::District::Instance::*)() const)@plt>
    */
    xp2::unimplemented(0x2781d90);
}

// XP2 pending 0x2781da0
int32_t IDistrict::lIsComplete(lua_State * L) {
    /* XP2 assembly
    0x2781da0: mov    rsi,QWORD PTR [rip+0x1384569]        # 3b06310 <GameCore::Cache::District::Instance::IsComplete() const+0x13f0640>
    0x2781da7: xor    edx,edx
    0x2781da9: jmp    1f11200 <int GameCore::Lua::MethodWrapper<GameCore::Cache::Lua::IDistrict, GameCore::Cache::District::Instance>::BasicLuaMethod<bool>(lua_State*, bool (GameCore::Cache::District::Instance::*)() const)@plt>
    */
    xp2::unimplemented(0x2781da0);
}

// XP2 pending 0x2781db0
int32_t IDistrict::lIsPillaged(lua_State * L) {
    /* XP2 assembly
    0x2781db0: mov    rsi,QWORD PTR [rip+0x1398e91]        # 3b1ac48 <GameCore::Cache::District::Instance::IsPillaged() const+0x1404f68>
    0x2781db7: xor    edx,edx
    0x2781db9: jmp    1f11200 <int GameCore::Lua::MethodWrapper<GameCore::Cache::Lua::IDistrict, GameCore::Cache::District::Instance>::BasicLuaMethod<bool>(lua_State*, bool (GameCore::Cache::District::Instance::*)() const)@plt>
    */
    xp2::unimplemented(0x2781db0);
}

// XP2 pending 0x2781dc0
int32_t IDistrict::lGetOwner(lua_State * L) {
    /* XP2 assembly
    0x2781dc0: mov    rsi,QWORD PTR [rip+0x138a659]        # 3b0c420 <GameCore::Cache::District::Instance::GetOwner() const+0x13e4110>
    0x2781dc7: xor    edx,edx
    0x2781dc9: jmp    1f49e10 <int GameCore::Lua::MethodWrapper<GameCore::Cache::Lua::IDistrict, GameCore::Cache::District::Instance>::BasicLuaMethod<GameCore::PlayerTypes>(lua_State*, GameCore::PlayerTypes (GameCore::Cache::District::Instance::*)() const)@plt>
    */
    xp2::unimplemented(0x2781dc0);
}

// XP2 pending 0x2781dd0
int32_t IDistrict::lGetType(lua_State * L) {
    /* XP2 assembly
    0x2781dd0: mov    rsi,QWORD PTR [rip+0x1385fa1]        # 3b07d78 <GameCore::Cache::District::Instance::GetType() const+0x13f20b8>
    0x2781dd7: xor    edx,edx
    0x2781dd9: jmp    1f83290 <int GameCore::Lua::MethodWrapper<GameCore::Cache::Lua::IDistrict, GameCore::Cache::District::Instance>::BasicLuaMethod<GameCore::DistrictTypes>(lua_State*, GameCore::DistrictTypes (GameCore::Cache::District::Instance::*)() const)@plt>
    */
    xp2::unimplemented(0x2781dd0);
}

// XP2 pending 0x2781de0
int32_t IDistrict::lGetDamage(lua_State * L) {
    /* XP2 assembly
    0x2781de0: mov    rsi,QWORD PTR [rip+0x13909d1]        # 3b127b8 <GameCore::Cache::District::Instance::GetDamage(GameCore::DefenseTypes) const+0x13ea498>
    0x2781de7: xor    edx,edx
    0x2781de9: jmp    1f1dc40 <int GameCore::Lua::MethodWrapper<GameCore::Cache::Lua::IDistrict, GameCore::Cache::District::Instance>::BasicLuaMethod<int, GameCore::DefenseTypes>(lua_State*, int (GameCore::Cache::District::Instance::*)(GameCore::DefenseTypes) const)@plt>
    */
    xp2::unimplemented(0x2781de0);
}

// XP2 pending 0x2781df0
int32_t IDistrict::lGetMaxDamage(lua_State * L) {
    /* XP2 assembly
    0x2781df0: mov    rsi,QWORD PTR [rip+0x13961a9]        # 3b17fa0 <GameCore::Cache::District::Instance::GetMaxDamage(GameCore::DefenseTypes) const+0x13efc60>
    0x2781df7: xor    edx,edx
    0x2781df9: jmp    1f1dc40 <int GameCore::Lua::MethodWrapper<GameCore::Cache::Lua::IDistrict, GameCore::Cache::District::Instance>::BasicLuaMethod<int, GameCore::DefenseTypes>(lua_State*, int (GameCore::Cache::District::Instance::*)(GameCore::DefenseTypes) const)@plt>
    */
    xp2::unimplemented(0x2781df0);
}

// XP2 pending 0x2781e00
int32_t IDistrict::lGetBaseDefenseStrength(lua_State * L) {
    /* XP2 assembly
    0x2781e00: mov    rsi,QWORD PTR [rip+0x139bd41]        # 3b1db48 <GameCore::Cache::District::Instance::GetBaseDefenseStrength() const+0x13f57c8>
    0x2781e07: xor    edx,edx
    0x2781e09: jmp    1f6aae0 <int GameCore::Lua::MethodWrapper<GameCore::Cache::Lua::IDistrict, GameCore::Cache::District::Instance>::BasicLuaMethod<FixedPointT<8u> >(lua_State*, FixedPointT<8u> (GameCore::Cache::District::Instance::*)() const)@plt>
    */
    xp2::unimplemented(0x2781e00);
}

// XP2 pending 0x2781e10
int32_t IDistrict::lGetDefenseStrength(lua_State * L) {
    /* XP2 assembly
    0x2781e10: mov    rsi,QWORD PTR [rip+0x1386521]        # 3b08338 <GameCore::Cache::District::Instance::GetDefenseStrength() const+0x13dff68>
    0x2781e17: xor    edx,edx
    0x2781e19: jmp    1f6aae0 <int GameCore::Lua::MethodWrapper<GameCore::Cache::Lua::IDistrict, GameCore::Cache::District::Instance>::BasicLuaMethod<FixedPointT<8u> >(lua_State*, FixedPointT<8u> (GameCore::Cache::District::Instance::*)() const)@plt>
    */
    xp2::unimplemented(0x2781e10);
}

// XP2 pending 0x2781e20
int32_t IDistrict::lGetAttackStrength(lua_State * L) {
    /* XP2 assembly
    0x2781e20: mov    rsi,QWORD PTR [rip+0x13997f9]        # 3b1b620 <GameCore::Cache::District::Instance::GetAttackStrength() const+0x13f3200>
    0x2781e27: xor    edx,edx
    0x2781e29: jmp    1f6aae0 <int GameCore::Lua::MethodWrapper<GameCore::Cache::Lua::IDistrict, GameCore::Cache::District::Instance>::BasicLuaMethod<FixedPointT<8u> >(lua_State*, FixedPointT<8u> (GameCore::Cache::District::Instance::*)() const)@plt>
    */
    xp2::unimplemented(0x2781e20);
}

// XP2 pending 0x2781e30
int32_t IDistrict::lCanAttack(lua_State * L) {
    /* XP2 assembly
    0x2781e30: mov    rsi,QWORD PTR [rip+0x139aea9]        # 3b1cce0 <GameCore::Cache::District::Instance::CanAttack() const+0x13f4870>
    0x2781e37: xor    edx,edx
    0x2781e39: jmp    1f11200 <int GameCore::Lua::MethodWrapper<GameCore::Cache::Lua::IDistrict, GameCore::Cache::District::Instance>::BasicLuaMethod<bool>(lua_State*, bool (GameCore::Cache::District::Instance::*)() const)@plt>
    */
    xp2::unimplemented(0x2781e30);
}

// XP2 pending 0x2781e40
int32_t IDistrict::lGetYield(lua_State * L) {
    /* XP2 assembly
    0x2781e40: mov    rsi,QWORD PTR [rip+0x1392ad9]        # 3b14920 <GameCore::Cache::District::Instance::GetYield(GameCore::YieldTypes) const+0x13ec470>
    0x2781e47: xor    edx,edx
    0x2781e49: jmp    1f55750 <int GameCore::Lua::MethodWrapper<GameCore::Cache::Lua::IDistrict, GameCore::Cache::District::Instance>::BasicLuaMethod<FixedPointT<8u>, GameCore::YieldTypes>(lua_State*, FixedPointT<8u> (GameCore::Cache::District::Instance::*)(GameCore::YieldTypes) const)@plt>
    */
    xp2::unimplemented(0x2781e40);
}

// XP2 pending 0x2781e50
int32_t IDistrict::lGetAdjacencyYield(lua_State * L) {
    /* XP2 assembly
    0x2781e50: mov    rsi,QWORD PTR [rip+0x1389c49]        # 3b0baa0 <GameCore::Cache::District::Instance::GetAdjacencyYield(GameCore::YieldTypes) const+0x13e3590>
    0x2781e57: xor    edx,edx
    0x2781e59: jmp    1f55750 <int GameCore::Lua::MethodWrapper<GameCore::Cache::Lua::IDistrict, GameCore::Cache::District::Instance>::BasicLuaMethod<FixedPointT<8u>, GameCore::YieldTypes>(lua_State*, FixedPointT<8u> (GameCore::Cache::District::Instance::*)(GameCore::YieldTypes) const)@plt>
    */
    xp2::unimplemented(0x2781e50);
}

// XP2 pending 0x2781e60
int32_t IDistrict::lGetAirUnitCount(lua_State * L) {
    /* XP2 assembly
    0x2781e60: mov    rsi,QWORD PTR [rip+0x139bb41]        # 3b1d9a8 <GameCore::Cache::District::Instance::GetAirUnitCount() const+0x13f5398>
    0x2781e67: xor    edx,edx
    0x2781e69: jmp    1f95600 <int GameCore::Lua::MethodWrapper<GameCore::Cache::Lua::IDistrict, GameCore::Cache::District::Instance>::BasicLuaMethod<int>(lua_State*, int (GameCore::Cache::District::Instance::*)() const)@plt>
    */
    xp2::unimplemented(0x2781e60);
}

// XP2 pending 0x2781e70
int32_t IDistrict::lGetAirSlots(lua_State * L) {
    /* XP2 assembly
    0x2781e70: mov    rsi,QWORD PTR [rip+0x13971b1]        # 3b19028 <GameCore::Cache::District::Instance::GetAirSlots() const+0x13f0918>
    0x2781e77: xor    edx,edx
    0x2781e79: jmp    1f95600 <int GameCore::Lua::MethodWrapper<GameCore::Cache::Lua::IDistrict, GameCore::Cache::District::Instance>::BasicLuaMethod<int>(lua_State*, int (GameCore::Cache::District::Instance::*)() const)@plt>
    */
    xp2::unimplemented(0x2781e70);
}

// XP2 pending 0x2781e80
int32_t IDistrict::lGetExtraRegionalRange(lua_State * L) {
    /* XP2 assembly
    0x2781e80: mov    rsi,QWORD PTR [rip+0x1385d91]        # 3b07c18 <GameCore::Cache::District::Instance::GetExtraRegionalRange() const+0x1389038>
    0x2781e87: xor    edx,edx
    0x2781e89: jmp    1f95600 <int GameCore::Lua::MethodWrapper<GameCore::Cache::Lua::IDistrict, GameCore::Cache::District::Instance>::BasicLuaMethod<int>(lua_State*, int (GameCore::Cache::District::Instance::*)() const)@plt>
    */
    xp2::unimplemented(0x2781e80);
}

// XP2 pending 0x2781e90
int32_t IDistrict::lGetExtraRegionalEntertainment(lua_State * L) {
    /* XP2 assembly
    0x2781e90: mov    rsi,QWORD PTR [rip+0x139f881]        # 3b21718 <GameCore::Cache::District::Instance::GetExtraRegionalEntertainment() const+0x139f448>
    0x2781e97: xor    edx,edx
    0x2781e99: jmp    1f95600 <int GameCore::Lua::MethodWrapper<GameCore::Cache::Lua::IDistrict, GameCore::Cache::District::Instance>::BasicLuaMethod<int>(lua_State*, int (GameCore::Cache::District::Instance::*)() const)@plt>
    */
    xp2::unimplemented(0x2781e90);
}

// XP2 pending 0x2781ea0
int32_t IDistrict::lIsUnderSiege(lua_State * L) {
    /* XP2 assembly
    0x2781ea0: mov    rsi,QWORD PTR [rip+0x13971f1]        # 3b19098 <GameCore::Cache::District::Instance::IsUnderSiege() const+0x1396db8>
    0x2781ea7: xor    edx,edx
    0x2781ea9: jmp    1f11200 <int GameCore::Lua::MethodWrapper<GameCore::Cache::Lua::IDistrict, GameCore::Cache::District::Instance>::BasicLuaMethod<bool>(lua_State*, bool (GameCore::Cache::District::Instance::*)() const)@plt>
    */
    xp2::unimplemented(0x2781ea0);
}

// Linux XP2 RVA 0x277abd0
const char* IDistrict::GetTypeName() { return "CacheDistrict"; }

// Linux XP2 RVA 0x2781610
void IDistrict::HandleMissingInstance(lua_State* L) { DefaultHandleMissingInstance(L); }

} // namespace GameCore::Cache::Lua
