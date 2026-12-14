
#if 0 // XP2 scaffold
// GameCore::Lua::ICities
// XP2 pending 0x2ce94e0
const char * GameCore::Lua::ICities::GetInstanceName() {
    /* XP2 assembly
    0x2ce94e0: lea    rax,[rip+0x14aa59]        # 2e33f40 <typeinfo name for std::__1::__function::__base<int (int, GameCore::Definition::Project const* const&)>+0x160>
    0x2ce94e7: ret
    */
    throw "TODO: reconstruct 0x2ce94e0";
}
// XP2 pending 0x2ca0cb0
GameCore::Map::CityContainer * GameCore::Lua::ICities::GetInstance(lua_State *, int) {
    /* XP2 assembly
    0x2ca0cb0: push   rax
    0x2ca0cb1: call   1e77230 <GameCore::Context::Globals::GetMap()@plt>
    0x2ca0cb6: mov    rcx,QWORD PTR [rax]
    0x2ca0cb9: mov    rdi,rax
    0x2ca0cbc: call   QWORD PTR [rcx+0xd0]
    0x2ca0cc2: pop    rcx
    0x2ca0cc3: ret
    */
    throw "TODO: reconstruct 0x2ca0cb0";
}
// XP2 pending 0x2ca0cd0
void GameCore::Lua::ICities::RegisterMembers(lua_State * L) {
    /* XP2 assembly
    0x2ca0cd0: push   rbx
    0x2ca0cd1: mov    rbx,rdi
    0x2ca0cd4: mov    rsi,QWORD PTR [rip+0xe7a185]        # 3b1ae60 <GameCore::Lua::ICities::lIsCityInPlot(lua_State*)+0xe7a120>
    0x2ca0cdb: lea    rdx,[rip+0x2da3d2]        # 2f7b0b4 <typeinfo name for std::__1::__function::__base<void (GameCore::Unit::Instance const*, GameCore::Unit::Instance const*, GameCore::PlotCoord)>+0x2e4>
    0x2ca0ce2: call   1f74e30 <GameCore::Lua::StaticInstance<GameCore::Lua::ICities, GameCore::Map::CityContainer>::RegisterMethod(lua_State*, int (*)(lua_State*), char const*)@plt>
    0x2ca0ce7: mov    rsi,QWORD PTR [rip+0xe75c32]        # 3b16920 <GameCore::Lua::ICities::lGetCityInPlot(lua_State*)+0xe75b60>
    0x2ca0cee: lea    rdx,[rip+0x268f4e]        # 2f09c43 <typeinfo name for GameCore::Lua::MethodWrapper<GameCore::Cache::Lua::IBarbarians, GameCore::Cache::Barbarian::Manager>+0xf3>
    0x2ca0cf5: mov    rdi,rbx
    0x2ca0cf8: call   1f74e30 <GameCore::Lua::StaticInstance<GameCore::Lua::ICities, GameCore::Map::CityContainer>::RegisterMethod(lua_State*, int (*)(lua_State*), char const*)@plt>
    0x2ca0cfd: mov    rsi,QWORD PTR [rip+0xe80514]        # 3b21218 <GameCore::Lua::ICities::lGetPlotPurchaseCity(lua_State*)+0xe803c8>
    0x2ca0d04: lea    rdx,[rip+0x268f46]        # 2f09c51 <typeinfo name for GameCore::Lua::MethodWrapper<GameCore::Cache::Lua::IBarbarians, GameCore::Cache::Barbarian::Manager>+0x101>
    0x2ca0d0b: mov    rdi,rbx
    0x2ca0d0e: call   1f74e30 <GameCore::Lua::StaticInstance<GameCore::Lua::ICities, GameCore::Map::CityContainer>::RegisterMethod(lua_State*, int (*)(lua_State*), char const*)@plt>
    0x2ca0d13: mov    rsi,QWORD PTR [rip+0xe6560e]        # 3b06328 <GameCore::Lua::ICities::lGetPlotWorkingCity(lua_State*)+0xe65448>
    0x2ca0d1a: lea    rdx,[rip+0x268f44]        # 2f09c65 <typeinfo name for GameCore::Lua::MethodWrapper<GameCore::Cache::Lua::IBarbarians, GameCore::Cache::Barbarian::Manager>+0x115>
    0x2ca0d21: mov    rdi,rbx
    0x2ca0d24: call   1f74e30 <GameCore::Lua::StaticInstance<GameCore::Lua::ICities, GameCore::Map::CityContainer>::RegisterMethod(lua_State*, int (*)(lua_State*), char const*)@plt>
    0x2ca0d29: mov    rsi,QWORD PTR [rip+0xe717a8]        # 3b124d8 <GameCore::Lua::ICities::lDestroyCity(lua_State*)+0xe71568>
    0x2ca0d30: lea    rdx,[rip+0x2da38a]        # 2f7b0c1 <typeinfo name for std::__1::__function::__base<void (GameCore::Unit::Instance const*, GameCore::Unit::Instance const*, GameCore::PlotCoord)>+0x2f1>
    0x2ca0d37: mov    rdi,rbx
    0x2ca0d3a: pop    rbx
    0x2ca0d3b: jmp    1f74e30 <GameCore::Lua::StaticInstance<GameCore::Lua::ICities, GameCore::Map::CityContainer>::RegisterMethod(lua_State*, int (*)(lua_State*), char const*)@plt>
    */
    throw "TODO: reconstruct 0x2ca0cd0";
}
// XP2 pending 0x2ca0d40
int32 GameCore::Lua::ICities::lIsCityInPlot(lua_State * L) {
    /* XP2 assembly
    0x2ca0d40: push   r14
    0x2ca0d42: push   rbx
    0x2ca0d43: sub    rsp,0x18
    0x2ca0d47: mov    r14,rdi
    0x2ca0d4a: lea    rbx,[rsp+0x8]
    0x2ca0d4f: mov    rdi,rbx
    0x2ca0d52: call   1f09a00 <GameCore::PlotCoord::PlotCoord()@plt>
    0x2ca0d57: mov    edx,0x1
    0x2ca0d5c: xor    ecx,ecx
    0x2ca0d5e: xor    r8d,r8d
    0x2ca0d61: mov    rdi,r14
    0x2ca0d64: mov    rsi,rbx
    0x2ca0d67: call   1e51eb0 <GameCore::Lua::Utility::GetPlotLocation(lua_State*, GameCore::PlotCoord*, int, int, int*)@plt>
    0x2ca0d6c: test   al,al
    0x2ca0d6e: je     2ca0da3
    0x2ca0d70: call   1e77230 <GameCore::Context::Globals::GetMap()@plt>
    0x2ca0d75: mov    rcx,QWORD PTR [rax]
    0x2ca0d78: mov    rdi,rax
    0x2ca0d7b: call   QWORD PTR [rcx+0xd0]
    0x2ca0d81: lea    rbx,[rsp+0x10]
    0x2ca0d86: lea    rdx,[rsp+0x8]
    0x2ca0d8b: mov    rdi,rbx
    0x2ca0d8e: mov    rsi,rax
    0x2ca0d91: call   1e1a5f0 <GameCore::Map::CityContainer::GetCity(GameCore::PlotCoord const&) const@plt>
    0x2ca0d96: mov    rdi,rbx
    0x2ca0d99: call   1ec25c0 <GameCore::Player::ComponentID::IsValid() const@plt>
    0x2ca0d9e: movzx  esi,al
    0x2ca0da1: jmp    2ca0da5
    0x2ca0da3: xor    esi,esi
    0x2ca0da5: mov    rdi,r14
    0x2ca0da8: call   1f79bd0 <lua_pushboolean(lua_State*, int)@plt>
    0x2ca0dad: mov    eax,0x1
    0x2ca0db2: add    rsp,0x18
    0x2ca0db6: pop    rbx
    0x2ca0db7: pop    r14
    0x2ca0db9: ret
    */
    throw "TODO: reconstruct 0x2ca0d40";
}
// XP2 pending 0x2ca0dc0
int32 GameCore::Lua::ICities::lGetCityInPlot(lua_State * L) {
    /* XP2 assembly
    0x2ca0dc0: push   r15
    0x2ca0dc2: push   r14
    0x2ca0dc4: push   rbx
    0x2ca0dc5: sub    rsp,0x10
    0x2ca0dc9: mov    r14,rdi
    0x2ca0dcc: lea    r15,[rsp+0x8]
    0x2ca0dd1: mov    rdi,r15
    0x2ca0dd4: call   1f09a00 <GameCore::PlotCoord::PlotCoord()@plt>
    0x2ca0dd9: xor    ebx,ebx
    0x2ca0ddb: mov    edx,0x1
    0x2ca0de0: xor    ecx,ecx
    0x2ca0de2: xor    r8d,r8d
    0x2ca0de5: mov    rdi,r14
    0x2ca0de8: mov    rsi,r15
    0x2ca0deb: call   1e51eb0 <GameCore::Lua::Utility::GetPlotLocation(lua_State*, GameCore::PlotCoord*, int, int, int*)@plt>
    0x2ca0df0: test   al,al
    0x2ca0df2: je     2ca0e33
    0x2ca0df4: call   1e77230 <GameCore::Context::Globals::GetMap()@plt>
    0x2ca0df9: mov    rcx,QWORD PTR [rax]
    0x2ca0dfc: mov    rdi,rax
    0x2ca0dff: call   QWORD PTR [rcx+0xd0]
    0x2ca0e05: mov    rbx,rsp
    0x2ca0e08: lea    rdx,[rsp+0x8]
    0x2ca0e0d: mov    rdi,rbx
    0x2ca0e10: mov    rsi,rax
    0x2ca0e13: call   1e1a5f0 <GameCore::Map::CityContainer::GetCity(GameCore::PlotCoord const&) const@plt>
    0x2ca0e18: mov    rdi,rbx
    0x2ca0e1b: call   1ec25c0 <GameCore::Player::ComponentID::IsValid() const@plt>
    0x2ca0e20: test   al,al
    0x2ca0e22: je     2ca0e31
    0x2ca0e24: mov    rdi,rsp
    0x2ca0e27: call   1f70cd0 <GameCore::City::CManager::EditCity(GameCore::Player::ComponentID const&)@plt>
    0x2ca0e2c: mov    rbx,rax
    0x2ca0e2f: jmp    2ca0e33
    0x2ca0e31: xor    ebx,ebx
    0x2ca0e33: mov    rdi,r14
    0x2ca0e36: mov    rsi,rbx
    0x2ca0e39: call   1e74570 <GameCore::Lua::ScopedVirtualInstance<GameCore::Lua::ICity, GameCore::City::Instance>::Push(lua_State*, GameCore::City::Instance*)@plt>
    0x2ca0e3e: mov    eax,0x1
    0x2ca0e43: add    rsp,0x10
    0x2ca0e47: pop    rbx
    0x2ca0e48: pop    r14
    0x2ca0e4a: pop    r15
    0x2ca0e4c: ret
    */
    throw "TODO: reconstruct 0x2ca0dc0";
}
// XP2 pending 0x2ca0e50
int32 GameCore::Lua::ICities::lGetPlotPurchaseCity(lua_State * L) {
    /* XP2 assembly
    0x2ca0e50: push   r14
    0x2ca0e52: push   rbx
    0x2ca0e53: sub    rsp,0x18
    0x2ca0e57: mov    r14,rdi
    0x2ca0e5a: xor    ebx,ebx
    0x2ca0e5c: lea    rsi,[rsp+0x8]
    0x2ca0e61: mov    edx,0x1
    0x2ca0e66: xor    ecx,ecx
    0x2ca0e68: xor    r8d,r8d
    0x2ca0e6b: call   1e25cf0 <GameCore::Lua::Utility::GetPlotInstance(lua_State*, GameCore::Map::Plot::Instance const**, int, int, int*)@plt>
    0x2ca0e70: test   al,al
    0x2ca0e72: je     2ca0ec5
    0x2ca0e74: mov    rdi,QWORD PTR [rsp+0x8]
    0x2ca0e79: mov    rax,QWORD PTR [rdi]
    0x2ca0e7c: call   QWORD PTR [rax+0x38]
    0x2ca0e7f: lea    rbx,[rsp+0x10]
    0x2ca0e84: mov    rdi,rbx
    0x2ca0e87: mov    rsi,rax
    0x2ca0e8a: call   1edf4d0 <GameCore::Map::Plot::CityAttributes::GetOwningCity() const@plt>
    0x2ca0e8f: mov    rdi,rbx
    0x2ca0e92: call   1ec25c0 <GameCore::Player::ComponentID::IsValid() const@plt>
    0x2ca0e97: test   al,al
    0x2ca0e99: je     2ca0ec3
    0x2ca0e9b: mov    rdi,QWORD PTR [rsp+0x8]
    0x2ca0ea0: mov    rax,QWORD PTR [rdi]
    0x2ca0ea3: call   QWORD PTR [rax+0x38]
    0x2ca0ea6: lea    rbx,[rsp+0x10]
    0x2ca0eab: mov    rdi,rbx
    0x2ca0eae: mov    rsi,rax
    0x2ca0eb1: call   1edf4d0 <GameCore::Map::Plot::CityAttributes::GetOwningCity() const@plt>
    0x2ca0eb6: mov    rdi,rbx
    0x2ca0eb9: call   1f70cd0 <GameCore::City::CManager::EditCity(GameCore::Player::ComponentID const&)@plt>
    0x2ca0ebe: mov    rbx,rax
    0x2ca0ec1: jmp    2ca0ec5
    0x2ca0ec3: xor    ebx,ebx
    0x2ca0ec5: mov    rdi,r14
    0x2ca0ec8: mov    rsi,rbx
    0x2ca0ecb: call   1e74570 <GameCore::Lua::ScopedVirtualInstance<GameCore::Lua::ICity, GameCore::City::Instance>::Push(lua_State*, GameCore::City::Instance*)@plt>
    0x2ca0ed0: mov    eax,0x1
    0x2ca0ed5: add    rsp,0x18
    0x2ca0ed9: pop    rbx
    0x2ca0eda: pop    r14
    0x2ca0edc: ret
    */
    throw "TODO: reconstruct 0x2ca0e50";
}
// XP2 pending 0x2ca0ee0
int32 GameCore::Lua::ICities::lGetPlotWorkingCity(lua_State * L) {
    /* XP2 assembly
    0x2ca0ee0: push   r14
    0x2ca0ee2: push   rbx
    0x2ca0ee3: sub    rsp,0x18
    0x2ca0ee7: mov    r14,rdi
    0x2ca0eea: xor    ebx,ebx
    0x2ca0eec: lea    rsi,[rsp+0x8]
    0x2ca0ef1: mov    edx,0x1
    0x2ca0ef6: xor    ecx,ecx
    0x2ca0ef8: xor    r8d,r8d
    0x2ca0efb: call   1e25cf0 <GameCore::Lua::Utility::GetPlotInstance(lua_State*, GameCore::Map::Plot::Instance const**, int, int, int*)@plt>
    0x2ca0f00: test   al,al
    0x2ca0f02: je     2ca0f55
    0x2ca0f04: mov    rdi,QWORD PTR [rsp+0x8]
    0x2ca0f09: mov    rax,QWORD PTR [rdi]
    0x2ca0f0c: call   QWORD PTR [rax+0x38]
    0x2ca0f0f: lea    rbx,[rsp+0x10]
    0x2ca0f14: mov    rdi,rbx
    0x2ca0f17: mov    rsi,rax
    0x2ca0f1a: call   1f2e3f0 <GameCore::Map::Plot::CityAttributes::GetWorkingCity() const@plt>
    0x2ca0f1f: mov    rdi,rbx
    0x2ca0f22: call   1ec25c0 <GameCore::Player::ComponentID::IsValid() const@plt>
    0x2ca0f27: test   al,al
    0x2ca0f29: je     2ca0f53
    0x2ca0f2b: mov    rdi,QWORD PTR [rsp+0x8]
    0x2ca0f30: mov    rax,QWORD PTR [rdi]
    0x2ca0f33: call   QWORD PTR [rax+0x38]
    0x2ca0f36: lea    rbx,[rsp+0x10]
    0x2ca0f3b: mov    rdi,rbx
    0x2ca0f3e: mov    rsi,rax
    0x2ca0f41: call   1f2e3f0 <GameCore::Map::Plot::CityAttributes::GetWorkingCity() const@plt>
    0x2ca0f46: mov    rdi,rbx
    0x2ca0f49: call   1f70cd0 <GameCore::City::CManager::EditCity(GameCore::Player::ComponentID const&)@plt>
    0x2ca0f4e: mov    rbx,rax
    0x2ca0f51: jmp    2ca0f55
    0x2ca0f53: xor    ebx,ebx
    0x2ca0f55: mov    rdi,r14
    0x2ca0f58: mov    rsi,rbx
    0x2ca0f5b: call   1e74570 <GameCore::Lua::ScopedVirtualInstance<GameCore::Lua::ICity, GameCore::City::Instance>::Push(lua_State*, GameCore::City::Instance*)@plt>
    0x2ca0f60: mov    eax,0x1
    0x2ca0f65: add    rsp,0x18
    0x2ca0f69: pop    rbx
    0x2ca0f6a: pop    r14
    0x2ca0f6c: ret
    */
    throw "TODO: reconstruct 0x2ca0ee0";
}
// XP2 pending 0x2ca0f70
int32 GameCore::Lua::ICities::lDestroyCity(lua_State * L) {
    /* XP2 assembly
    0x2ca0f70: push   rbx
    0x2ca0f71: sub    rsp,0x10
    0x2ca0f75: mov    rbx,rdi
    0x2ca0f78: call   1f12de0 <lua_gettop(lua_State*)@plt>
    0x2ca0f7d: cmp    eax,0x1
    0x2ca0f80: jne    2ca0fb2
    0x2ca0f82: call   1ee6c70 <GameCore::Lua::ICity::GetTypeName()@plt>
    0x2ca0f87: mov    esi,0x1
    0x2ca0f8c: mov    rdi,rbx
    0x2ca0f8f: mov    rdx,rax
    0x2ca0f92: call   1eba530 <GameCore::Lua::CheckScopedInstanceType(lua_State*, int, char const*)@plt>
    0x2ca0f97: test   al,al
    0x2ca0f99: je     2ca0fb2
    0x2ca0f9b: mov    esi,0x1
    0x2ca0fa0: mov    edx,0x1
    0x2ca0fa5: mov    rdi,rbx
    0x2ca0fa8: call   1fb5130 <GameCore::Lua::ScopedVirtualInstance<GameCore::Lua::ICity, GameCore::City::Instance>::GetInstance(lua_State*, int, bool)@plt>
    0x2ca0fad: test   rax,rax
    0x2ca0fb0: jne    2ca1018
    0x2ca0fb2: mov    rsi,rsp
    0x2ca0fb5: mov    edx,0x1
    0x2ca0fba: xor    ecx,ecx
    0x2ca0fbc: xor    r8d,r8d
    0x2ca0fbf: mov    rdi,rbx
    0x2ca0fc2: call   1e25cf0 <GameCore::Lua::Utility::GetPlotInstance(lua_State*, GameCore::Map::Plot::Instance const**, int, int, int*)@plt>
    0x2ca0fc7: test   al,al
    0x2ca0fc9: je     2ca1025
    0x2ca0fcb: mov    rdi,QWORD PTR [rsp]
    0x2ca0fcf: mov    rax,QWORD PTR [rdi]
    0x2ca0fd2: call   QWORD PTR [rax+0x38]
    0x2ca0fd5: lea    rbx,[rsp+0x8]
    0x2ca0fda: mov    rdi,rbx
    0x2ca0fdd: mov    rsi,rax
    0x2ca0fe0: call   1f2e3f0 <GameCore::Map::Plot::CityAttributes::GetWorkingCity() const@plt>
    0x2ca0fe5: mov    rdi,rbx
    0x2ca0fe8: call   1ec25c0 <GameCore::Player::ComponentID::IsValid() const@plt>
    0x2ca0fed: test   al,al
    0x2ca0fef: je     2ca1025
    0x2ca0ff1: mov    rdi,QWORD PTR [rsp]
    0x2ca0ff5: mov    rax,QWORD PTR [rdi]
    0x2ca0ff8: call   QWORD PTR [rax+0x38]
    0x2ca0ffb: lea    rbx,[rsp+0x8]
    0x2ca1000: mov    rdi,rbx
    0x2ca1003: mov    rsi,rax
    0x2ca1006: call   1f2e3f0 <GameCore::Map::Plot::CityAttributes::GetWorkingCity() const@plt>
    0x2ca100b: mov    rdi,rbx
    0x2ca100e: call   1f70cd0 <GameCore::City::CManager::EditCity(GameCore::Player::ComponentID const&)@plt>
    0x2ca1013: test   rax,rax
    0x2ca1016: je     2ca1025
    0x2ca1018: mov    esi,0x1
    0x2ca101d: mov    rdi,rax
    0x2ca1020: call   1e26060 <GameCore::City::Manager::Destroy(GameCore::City::Instance*, bool)@plt>
    0x2ca1025: xor    eax,eax
    0x2ca1027: add    rsp,0x10
    0x2ca102b: pop    rbx
    0x2ca102c: ret
    */
    throw "TODO: reconstruct 0x2ca0f70";
}
#endif // XP2 scaffold
