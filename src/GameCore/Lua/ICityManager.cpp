#include "GameCore/Lua/ICityManager.hpp"
#include "GameCore/City/Instance.hpp"
#include "GameCore/City/Founding.hpp"
#include "GameCore/Lua/ICity.hpp"
#include "GameCore/Lua/IDistrict.hpp"
#include "GameCore/Lua/ScriptMap.hpp"
#include "GameCore/Lua/Utility/Functions.hpp"
#include "GameCore/City/Districts.hpp"
#include "GameEffects/Effects/Growth.hpp"

namespace GameCore::Lua {

namespace {
GameCore::Player::ComponentID componentArgument(lua_State* L) {
    const int count = lua_gettop(L);
    GameCore::Player::ComponentID key{};
    if (count > 0 && !::Lua::Details::Get(L, &key, 1) && count == 2) {
        key.SetPlayer(PlayerTypes(lua_tointeger(L, 1)));
        key.SetID(unsigned(lua_tointeger(L, 2)));
    }
    return key;
}
} // namespace

// Linux XP2 RVA 0x2ca57e0
void ICityManager::Register(lua_State* L) {
    if (!ms_pkInitializer) ms_pkInitializer = std::make_shared<ICityManager>();
    RegisterMethods(L);
}

// XP2 pending 0x2ca5850
GameCore::City::Manager * ICityManager::GetInstance(lua_State *, int) {
    /* XP2 assembly
    0x2ca5850: xor    eax,eax
    0x2ca5852: ret
    */
    xp2::unimplemented(0x2ca5850);
}

// Linux XP2 RVA 0x2ca5860
void ICityManager::RegisterMembers(lua_State* L) {
    RegisterMethod(L, lGetCity, "GetCity");
    RegisterMethod(L, lGetCityAt, "GetCityAt");
    RegisterMethod(L, lDestroyCity, "DestroyCity");
    RegisterMethod(L, lTransferCity, "TransferCity");
    RegisterMethod(L, lTransferCityToFreeCities, "TransferCityToFreeCities");
    RegisterMethod(L, lSetAsCapital, "SetAsCapital");
    RegisterMethod(L, lSetAsOriginalCapital, "SetAsOriginalCapital");
    RegisterMethod(L, lGetDistrict, "GetDistrict");
    RegisterMethod(L, lGetDistrictAt, "GetDistrictAt");
    RegisterMethod(L, lDestroyDistrict, "DestroyDistrict");
}

// Linux XP2 RVA 0x2ca5950
int32_t ICityManager::lGetCity(lua_State* L) {
    const auto key = componentArgument(L);
    if (!key.IsValid()) return 0;
    auto* result = Simulation::GrowthEffects::EditCity(ScriptMapBindings::Get(L).map.world.build, key);
    if (!result) return 0;
    ICity::Push(L, result);
    return 1;
}

// Linux XP2 RVA 0x2ca5a00
int32_t ICityManager::lGetCityAt(lua_State* L) {
    auto location = Simulation::PlotCoord::Default();
    if (!Utility::GetPlotLocation(L, &location, 1, 0, nullptr)) return 0;
    auto* result = GameCore::City::CManager{ScriptMapBindings::Get(L).map.world}.EditCityAt(location);
    if (!result) return 0;
    ICity::Push(L, result);
    return 1;
}

// XP2 pending 0x2ca5a60
int32_t ICityManager::lDestroyCity(lua_State * L) {
    /* XP2 assembly
    0x2ca5a60: push   rbp
    0x2ca5a61: push   r14
    0x2ca5a63: push   rbx
    0x2ca5a64: sub    rsp,0x10
    0x2ca5a68: mov    rbx,rdi
    0x2ca5a6b: call   1f12de0 <lua_gettop(lua_State*)@plt>
    0x2ca5a70: mov    ebp,eax
    0x2ca5a72: test   ebp,ebp
    0x2ca5a74: jle    2ca5b17
    0x2ca5a7a: mov    esi,0x1
    0x2ca5a7f: xor    edx,edx
    0x2ca5a81: mov    rdi,rbx
    0x2ca5a84: call   1fb5130 <GameCore::Lua::ScopedVirtualInstance<GameCore::Lua::ICity, GameCore::City::Instance>::GetInstance(lua_State*, int, bool)@plt>
    0x2ca5a89: test   rax,rax
    0x2ca5a8c: je     2ca5a9d
    0x2ca5a8e: mov    esi,0x1
    0x2ca5a93: mov    rdi,rax
    0x2ca5a96: call   1e26060 <GameCore::City::Manager::Destroy(GameCore::City::Instance*, bool)@plt>
    0x2ca5a9b: jmp    2ca5b17
    0x2ca5a9d: lea    r14,[rsp+0x8]
    0x2ca5aa2: mov    rdi,r14
    0x2ca5aa5: call   1ec5980 <GameCore::Player::ComponentID::ComponentID()@plt>
    0x2ca5aaa: mov    edx,0x1
    0x2ca5aaf: mov    rdi,rbx
    0x2ca5ab2: mov    rsi,r14
    0x2ca5ab5: call   1e137c0 <Lua::Details::Get(lua_State*, GameCore::Player::ComponentID*, int)@plt>
    0x2ca5aba: cmp    ebp,0x2
    0x2ca5abd: jne    2ca5af6
    0x2ca5abf: test   al,al
    0x2ca5ac1: jne    2ca5af6
    0x2ca5ac3: mov    esi,0x1
    0x2ca5ac8: mov    rdi,rbx
    0x2ca5acb: call   1edda40 <lua_tointeger(lua_State*, int)@plt>
    0x2ca5ad0: lea    rbp,[rsp+0x8]
    0x2ca5ad5: mov    rdi,rbp
    0x2ca5ad8: mov    esi,eax
    0x2ca5ada: call   1e080d0 <GameCore::Player::ComponentID::SetPlayer(GameCore::PlayerTypes)@plt>
    0x2ca5adf: mov    esi,0x2
    0x2ca5ae4: mov    rdi,rbx
    0x2ca5ae7: call   1edda40 <lua_tointeger(lua_State*, int)@plt>
    0x2ca5aec: mov    rdi,rbp
    0x2ca5aef: mov    esi,eax
    0x2ca5af1: call   1f44d40 <GameCore::Player::ComponentID::SetID(unsigned int)@plt>
    0x2ca5af6: lea    rdi,[rsp+0x8]
    0x2ca5afb: call   1ec25c0 <GameCore::Player::ComponentID::IsValid() const@plt>
    0x2ca5b00: test   al,al
    0x2ca5b02: je     2ca5b17
    0x2ca5b04: lea    rdi,[rsp+0x8]
    0x2ca5b09: call   1f70cd0 <GameCore::City::CManager::EditCity(GameCore::Player::ComponentID const&)@plt>
    0x2ca5b0e: test   rax,rax
    0x2ca5b11: jne    2ca5a8e
    0x2ca5b17: xor    eax,eax
    0x2ca5b19: add    rsp,0x10
    0x2ca5b1d: pop    rbx
    0x2ca5b1e: pop    r14
    0x2ca5b20: pop    rbp
    0x2ca5b21: ret
    */
    xp2::unimplemented(0x2ca5a60);
}

// XP2 pending 0x2ca5b30
int32_t ICityManager::lTransferCity(lua_State * L) {
    /* XP2 assembly
    0x2ca5b30: push   rbp
    0x2ca5b31: push   r14
    0x2ca5b33: push   rbx
    0x2ca5b34: mov    rbx,rdi
    0x2ca5b37: mov    esi,0x1
    0x2ca5b3c: xor    edx,edx
    0x2ca5b3e: call   1fb5130 <GameCore::Lua::ScopedVirtualInstance<GameCore::Lua::ICity, GameCore::City::Instance>::GetInstance(lua_State*, int, bool)@plt>
    0x2ca5b43: mov    r14,rax
    0x2ca5b46: test   r14,r14
    0x2ca5b49: je     2ca5b8e
    0x2ca5b4b: mov    esi,0x2
    0x2ca5b50: mov    rdi,rbx
    0x2ca5b53: call   1edda40 <lua_tointeger(lua_State*, int)@plt>
    0x2ca5b58: mov    ebp,eax
    0x2ca5b5a: cmp    ebp,0xffffffff
    0x2ca5b5d: je     2ca5b8e
    0x2ca5b5f: mov    esi,0x3
    0x2ca5b64: mov    rdi,rbx
    0x2ca5b67: call   1f263c0 <lua_isnil(lua_State*, int)@plt>
    0x2ca5b6c: mov    edx,0x9368ee51
    0x2ca5b71: test   eax,eax
    0x2ca5b73: jne    2ca5b84
    0x2ca5b75: mov    esi,0x3
    0x2ca5b7a: mov    rdi,rbx
    0x2ca5b7d: call   1edda40 <lua_tointeger(lua_State*, int)@plt>
    0x2ca5b82: mov    edx,eax
    0x2ca5b84: mov    rdi,r14
    0x2ca5b87: mov    esi,ebp
    0x2ca5b89: call   1f34cf0 <GameCore::City::Manager::Transfer(GameCore::City::Instance*, GameCore::PlayerTypes, GameCore::CityTransferTypes)@plt>
    0x2ca5b8e: xor    eax,eax
    0x2ca5b90: pop    rbx
    0x2ca5b91: pop    r14
    0x2ca5b93: pop    rbp
    0x2ca5b94: ret
    */
    xp2::unimplemented(0x2ca5b30);
}

// XP2 pending 0x2ca5ba0
int32_t ICityManager::lTransferCityToFreeCities(lua_State * L) {
    /* XP2 assembly
    0x2ca5ba0: push   r15
    0x2ca5ba2: push   r14
    0x2ca5ba4: push   rbx
    0x2ca5ba5: mov    esi,0x1
    0x2ca5baa: xor    edx,edx
    0x2ca5bac: call   1fb5130 <GameCore::Lua::ScopedVirtualInstance<GameCore::Lua::ICity, GameCore::City::Instance>::GetInstance(lua_State*, int, bool)@plt>
    0x2ca5bb1: mov    r14,rax
    0x2ca5bb4: test   r14,r14
    0x2ca5bb7: je     2ca5bf6
    0x2ca5bb9: call   1e81590 <GameCore::Player::Manager::GetInstance()@plt>
    0x2ca5bbe: mov    rdi,rax
    0x2ca5bc1: call   1f32450 <GameCore::Player::Manager::GetAliveFreeCityIDs() const@plt>
    0x2ca5bc6: mov    rbx,rax
    0x2ca5bc9: mov    rdi,rbx
    0x2ca5bcc: call   1e93750 <eastl::vector<GameCore::PlayerTypes, eastl::fixed_vector_allocator<4ul, 65ul, 4ul, 0ul, true, eastl::allocator> >::begin() const@plt>
    0x2ca5bd1: mov    r15,rax
    0x2ca5bd4: mov    rdi,rbx
    0x2ca5bd7: call   1e53530 <eastl::vector<GameCore::PlayerTypes, eastl::fixed_vector_allocator<4ul, 65ul, 4ul, 0ul, true, eastl::allocator> >::end() const@plt>
    0x2ca5bdc: cmp    r15,rax
    0x2ca5bdf: je     2ca5bf6
    0x2ca5be1: mov    esi,DWORD PTR [r15]
    0x2ca5be4: cmp    esi,0xffffffff
    0x2ca5be7: je     2ca5bf6
    0x2ca5be9: mov    edx,0xd3fb88ac
    0x2ca5bee: mov    rdi,r14
    0x2ca5bf1: call   1f34cf0 <GameCore::City::Manager::Transfer(GameCore::City::Instance*, GameCore::PlayerTypes, GameCore::CityTransferTypes)@plt>
    0x2ca5bf6: xor    eax,eax
    0x2ca5bf8: pop    rbx
    0x2ca5bf9: pop    r14
    0x2ca5bfb: pop    r15
    0x2ca5bfd: ret
    */
    xp2::unimplemented(0x2ca5ba0);
}

// Linux XP2 RVA 0x2ca5c00
int32_t ICityManager::lSetAsCapital(lua_State* L) {
    if (auto* city = ICity::GetInstance(L, 1, false))
        ScriptMapBindings::Get(L).map.world.build.game.SetAsCapital(*city, true);
    return 0;
}

// Linux XP2 RVA 0x2ca5c30
int32_t ICityManager::lSetAsOriginalCapital(lua_State* L) {
    if (auto* city = ICity::GetInstance(L, 1, false))
        ScriptMapBindings::Get(L).map.world.build.game.SetAsOriginalCapital(*city, true);
    return 0;
}

// Linux XP2 RVA 0x2ca5c60
int32_t ICityManager::lGetDistrict(lua_State* L) {
    const auto key = componentArgument(L);
    if (!key.IsValid()) return 0;
    auto* districts = ScriptMapBindings::Get(L).districts;
    if (!districts) return luaL_error(L, "Missing district manager.");
    auto* result = districts->EditDistrict(key);
    if (!result) return 0;
    IDistrict::Push(L, result);
    return 1;
}

// Linux XP2 RVA 0x2ca5d10
int32_t ICityManager::lGetDistrictAt(lua_State* L) {
    auto location = Simulation::PlotCoord::Default();
    if (!Utility::GetPlotLocation(L, &location, 1, 0, nullptr)) return 0;
    auto* districts = ScriptMapBindings::Get(L).districts;
    if (!districts) return luaL_error(L, "Missing district manager.");
    auto* result = districts->EditDistrictAt(location);
    if (!result) return 0;
    IDistrict::Push(L, result);
    return 1;
}

// XP2 pending 0x2ca5d70
int32_t ICityManager::lDestroyDistrict(lua_State * L) {
    /* XP2 assembly
    0x2ca5d70: push   rbp
    0x2ca5d71: push   r14
    0x2ca5d73: push   rbx
    0x2ca5d74: sub    rsp,0x10
    0x2ca5d78: mov    rbx,rdi
    0x2ca5d7b: call   1f12de0 <lua_gettop(lua_State*)@plt>
    0x2ca5d80: mov    ebp,eax
    0x2ca5d82: test   ebp,ebp
    0x2ca5d84: jle    2ca5e27
    0x2ca5d8a: mov    esi,0x1
    0x2ca5d8f: xor    edx,edx
    0x2ca5d91: mov    rdi,rbx
    0x2ca5d94: call   1e71be0 <GameCore::Lua::ScopedInstance<GameCore::Lua::IDistrict, GameCore::District::Instance>::GetInstance(lua_State*, int, bool)@plt>
    0x2ca5d99: test   rax,rax
    0x2ca5d9c: je     2ca5dad
    0x2ca5d9e: mov    esi,0x1
    0x2ca5da3: mov    rdi,rax
    0x2ca5da6: call   1f92ec0 <GameCore::City::Manager::Destroy(GameCore::District::Instance*, bool)@plt>
    0x2ca5dab: jmp    2ca5e27
    0x2ca5dad: lea    r14,[rsp+0x8]
    0x2ca5db2: mov    rdi,r14
    0x2ca5db5: call   1ec5980 <GameCore::Player::ComponentID::ComponentID()@plt>
    0x2ca5dba: mov    edx,0x1
    0x2ca5dbf: mov    rdi,rbx
    0x2ca5dc2: mov    rsi,r14
    0x2ca5dc5: call   1e137c0 <Lua::Details::Get(lua_State*, GameCore::Player::ComponentID*, int)@plt>
    0x2ca5dca: cmp    ebp,0x2
    0x2ca5dcd: jne    2ca5e06
    0x2ca5dcf: test   al,al
    0x2ca5dd1: jne    2ca5e06
    0x2ca5dd3: mov    esi,0x1
    0x2ca5dd8: mov    rdi,rbx
    0x2ca5ddb: call   1edda40 <lua_tointeger(lua_State*, int)@plt>
    0x2ca5de0: lea    rbp,[rsp+0x8]
    0x2ca5de5: mov    rdi,rbp
    0x2ca5de8: mov    esi,eax
    0x2ca5dea: call   1e080d0 <GameCore::Player::ComponentID::SetPlayer(GameCore::PlayerTypes)@plt>
    0x2ca5def: mov    esi,0x2
    0x2ca5df4: mov    rdi,rbx
    0x2ca5df7: call   1edda40 <lua_tointeger(lua_State*, int)@plt>
    0x2ca5dfc: mov    rdi,rbp
    0x2ca5dff: mov    esi,eax
    0x2ca5e01: call   1f44d40 <GameCore::Player::ComponentID::SetID(unsigned int)@plt>
    0x2ca5e06: lea    rdi,[rsp+0x8]
    0x2ca5e0b: call   1ec25c0 <GameCore::Player::ComponentID::IsValid() const@plt>
    0x2ca5e10: test   al,al
    0x2ca5e12: je     2ca5e27
    0x2ca5e14: lea    rdi,[rsp+0x8]
    0x2ca5e19: call   1e5fb60 <GameCore::City::CManager::EditDistrict(GameCore::Player::ComponentID const&)@plt>
    0x2ca5e1e: test   rax,rax
    0x2ca5e21: jne    2ca5d9e
    0x2ca5e27: xor    eax,eax
    0x2ca5e29: add    rsp,0x10
    0x2ca5e2d: pop    rbx
    0x2ca5e2e: pop    r14
    0x2ca5e30: pop    rbp
    0x2ca5e31: ret
    */
    xp2::unimplemented(0x2ca5d70);
}

// Linux XP2 RVA 0x2ca5e40
ICityManager::ICityManager() = default;

// Linux XP2 RVA 0x2ca5f50
const char* ICityManager::GetInstanceName() { return "CityManager"; }

} // namespace GameCore::Lua
