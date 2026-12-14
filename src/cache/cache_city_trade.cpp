
#if 0 // XP2 scaffold
// GameCore::Cache::City::Trade
// XP2 pending 0x271b250
GameCore::Cache::City::Trade::~Trade() {
    /* XP2 assembly
    0x271b250: add    rdi,0x8
    0x271b254: jmp    1e09c00 <GameCore::Cache::City::Trade::Values::~Values()@plt>
    */
    throw "TODO: reconstruct 0x271b250";
}
// XP2 pending 0x2720c30
GameCore::Cache::City::Trade::Trade(GameCore::Cache::City::Instance * pkParent) {
    /* XP2 assembly
    0x2720c30: mov    QWORD PTR [rdi],rsi
    0x2720c33: add    rdi,0x8
    0x2720c37: jmp    1f6fd10 <GameCore::Cache::City::Trade::Values::Values()@plt>
    */
    throw "TODO: reconstruct 0x2720c30";
}
// XP2 pending 0x2720c40
void GameCore::Cache::City::Trade::Initialize(const GameCore::City::Trade * pkCityTrade, bool bInitailizeChildObjects) {
    /* XP2 assembly
    0x2720c40: push   r14
    0x2720c42: push   rbx
    0x2720c43: push   rax
    0x2720c44: mov    r14,rsi
    0x2720c47: mov    rbx,rdi
    0x2720c4a: add    rbx,0x8
    0x2720c4e: mov    BYTE PTR [rsp+0x7],0x0
    0x2720c53: lea    rsi,[rsp+0x7]
    0x2720c58: mov    rdi,rbx
    0x2720c5b: call   1ece060 <Types::StaticArray<bool, 64ul>::fill(bool const&)@plt>
    0x2720c60: mov    rdi,r14
    0x2720c63: mov    rsi,rbx
    0x2720c66: call   1e4db00 <GameCore::Cache::City::Trade::Fill(GameCore::City::Trade const*, GameCore::Cache::City::Trade::Values&)@plt>
    0x2720c6b: add    rsp,0x8
    0x2720c6f: pop    rbx
    0x2720c70: pop    r14
    0x2720c72: ret
    */
    throw "TODO: reconstruct 0x2720c40";
}
// XP2 pending 0x2720de0
void GameCore::Cache::City::Trade::Update(const GameCore::City::Trade * pkCityTrade, bool bUpdateChildObjects, bool bSyncCheck) {
    /* XP2 assembly
    0x2720de0: push   r14
    0x2720de2: push   rbx
    0x2720de3: push   rax
    0x2720de4: mov    r14,rsi
    0x2720de7: mov    rbx,rdi
    0x2720dea: test   ecx,ecx
    0x2720dec: je     2720df6
    0x2720dee: mov    rdi,r14
    0x2720df1: call   1ed5580 <GameCore::Cache::City::Trade::Check(GameCore::City::Trade const*, GameCore::Cache::City::Trade::Values const&)@plt>
    0x2720df6: add    rbx,0x8
    0x2720dfa: mov    rdi,r14
    0x2720dfd: mov    rsi,rbx
    0x2720e00: add    rsp,0x8
    0x2720e04: pop    rbx
    0x2720e05: pop    r14
    0x2720e07: jmp    1e4db00 <GameCore::Cache::City::Trade::Fill(GameCore::City::Trade const*, GameCore::Cache::City::Trade::Values&)@plt>
    */
    throw "TODO: reconstruct 0x2720de0";
}
// XP2 pending 0x2720e60
void GameCore::Cache::City::Trade::Update(const GameCore::Cache::City::EventStream::Entry & kEventData) {
    /* XP2 assembly
    0x2720e60: push   rax
    0x2720e61: cmp    DWORD PTR [rsi+0x1d8],0x3
    0x2720e68: jne    2720e7a
    0x2720e6a: add    rsi,0x1e0
    0x2720e71: add    rdi,0x8
    0x2720e75: call   1f9f0d0 <GameCore::Cache::City::Trade::Values::operator=(GameCore::Cache::City::Trade::Values const&)@plt>
    0x2720e7a: pop    rax
    0x2720e7b: ret
    */
    throw "TODO: reconstruct 0x2720e60";
}
// XP2 pending 0x2720fb0
GameCore::Cache::City::Instance * GameCore::Cache::City::Trade::GetCity() const {
    /* XP2 assembly
    0x2720fb0: mov    rax,QWORD PTR [rdi]
    0x2720fb3: ret
    */
    throw "TODO: reconstruct 0x2720fb0";
}
// XP2 pending 0x2720fc0
bool GameCore::Cache::City::Trade::HasActiveTradingPost(GameCore::PlayerTypes ePlayer) const {
    /* XP2 assembly
    0x2720fc0: push   rax
    0x2720fc1: add    rdi,0x8
    0x2720fc5: movsxd rsi,esi
    0x2720fc8: call   1fb47b0 <Types::StaticArray<bool, 64ul>::operator[](unsigned long) const@plt>
    0x2720fcd: mov    al,BYTE PTR [rax]
    0x2720fcf: pop    rcx
    0x2720fd0: ret
    */
    throw "TODO: reconstruct 0x2720fc0";
}
// XP2 pending 0x2720fe0
bool GameCore::Cache::City::Trade::HasInactiveTradingPost(GameCore::PlayerTypes ePlayer) const {
    /* XP2 assembly
    0x2720fe0: push   rax
    0x2720fe1: add    rdi,0x48
    0x2720fe5: movsxd rsi,esi
    0x2720fe8: call   1fb47b0 <Types::StaticArray<bool, 64ul>::operator[](unsigned long) const@plt>
    0x2720fed: mov    al,BYTE PTR [rax]
    0x2720fef: pop    rcx
    0x2720ff0: ret
    */
    throw "TODO: reconstruct 0x2720fe0";
}
// XP2 pending 0x2721000
void GameCore::Cache::City::Trade::GetOutgoingRoutes(GameCore::Cache::City::Trade::RoutesVector & kRoutes) const {
    /* XP2 assembly
    0x2721000: lea    rax,[rdi+0x88]
    0x2721007: mov    rdi,rsi
    0x272100a: mov    rsi,rax
    0x272100d: jmp    1ea84f0 <eastl::vector<GameCore::CityTrade::Reflection::CityRouteInfo1, eastl::allocator>::operator=(eastl::vector<GameCore::CityTrade::Reflection::CityRouteInfo1, eastl::allocator> const&)@plt>
    */
    throw "TODO: reconstruct 0x2721000";
}
// XP2 pending 0x2721020
void GameCore::Cache::City::Trade::GetIncomingRoutes(GameCore::Cache::City::Trade::RoutesVector & kRoutes) const {
    /* XP2 assembly
    0x2721020: lea    rax,[rdi+0xa8]
    0x2721027: mov    rdi,rsi
    0x272102a: mov    rsi,rax
    0x272102d: jmp    1ea84f0 <eastl::vector<GameCore::CityTrade::Reflection::CityRouteInfo1, eastl::allocator>::operator=(eastl::vector<GameCore::CityTrade::Reflection::CityRouteInfo1, eastl::allocator> const&)@plt>
    */
    throw "TODO: reconstruct 0x2721020";
}
// XP2 pending 0x2720c80
void GameCore::Cache::City::Trade::Fill(const GameCore::City::Trade * pkCityTrade, GameCore::Cache::City::Trade::Values & kValues) {
    /* XP2 assembly
    0x2720c80: push   rbp
    0x2720c81: push   r15
    0x2720c83: push   r14
    0x2720c85: push   r13
    0x2720c87: push   r12
    0x2720c89: push   rbx
    0x2720c8a: sub    rsp,0x48
    0x2720c8e: mov    QWORD PTR [rsp+0x8],rsi
    0x2720c93: mov    r15,rdi
    0x2720c96: call   1e81590 <GameCore::Player::Manager::GetInstance()@plt>
    0x2720c9b: mov    rdi,rax
    0x2720c9e: call   1e8f900 <GameCore::Player::Manager::GetWasEverAliveIDs() const@plt>
    0x2720ca3: mov    r12,rax
    0x2720ca6: mov    rdi,r12
    0x2720ca9: call   1e93750 <eastl::vector<GameCore::PlayerTypes, eastl::fixed_vector_allocator<4ul, 65ul, 4ul, 0ul, true, eastl::allocator> >::begin() const@plt>
    0x2720cae: mov    rbx,rax
    0x2720cb1: mov    rdi,r12
    0x2720cb4: call   1e53530 <eastl::vector<GameCore::PlayerTypes, eastl::fixed_vector_allocator<4ul, 65ul, 4ul, 0ul, true, eastl::allocator> >::end() const@plt>
    0x2720cb9: mov    r12,rax
    0x2720cbc: cmp    rbx,r12
    0x2720cbf: je     2720d16
    0x2720cc1: mov    rax,QWORD PTR [rsp+0x8]
    0x2720cc6: lea    r13,[rax+0x40]
    0x2720cca: nop    WORD PTR [rax+rax*1+0x0]
    0x2720cd0: mov    ebp,DWORD PTR [rbx]
    0x2720cd2: mov    rdi,r15
    0x2720cd5: mov    esi,ebp
    0x2720cd7: call   1eeb5e0 <GameCore::City::Trade::HasActiveTradingPost(GameCore::PlayerTypes) const@plt>
    0x2720cdc: mov    r14d,eax
    0x2720cdf: movsxd rbp,ebp
    0x2720ce2: mov    rdi,QWORD PTR [rsp+0x8]
    0x2720ce7: mov    rsi,rbp
    0x2720cea: call   1f5d0b0 <Types::StaticArray<bool, 64ul>::operator[](unsigned long)@plt>
    0x2720cef: mov    BYTE PTR [rax],r14b
    0x2720cf2: mov    rdi,r15
    0x2720cf5: mov    esi,ebp
    0x2720cf7: call   1e9a430 <GameCore::City::Trade::HasInactiveTradingPost(GameCore::PlayerTypes) const@plt>
    0x2720cfc: mov    r14d,eax
    0x2720cff: mov    rdi,r13
    0x2720d02: mov    rsi,rbp
    0x2720d05: call   1f5d0b0 <Types::StaticArray<bool, 64ul>::operator[](unsigned long)@plt>
    0x2720d0a: mov    BYTE PTR [rax],r14b
    0x2720d0d: add    rbx,0x4
    0x2720d11: cmp    r12,rbx
    0x2720d14: jne    2720cd0
    0x2720d16: mov    rbp,QWORD PTR [rsp+0x8]
    0x2720d1b: mov    rbx,rbp
    0x2720d1e: sub    rbx,0xffffffffffffff80
    0x2720d22: mov    rdi,rbx
    0x2720d25: call   1f6e450 <eastl::vector<GameCore::CityTrade::Reflection::CityRouteInfo1, eastl::allocator>::clear()@plt>
    0x2720d2a: mov    rdi,r15
    0x2720d2d: call   1e877e0 <GameCore::City::Trade::CountOutgoingRoutes() const@plt>
    0x2720d32: mov    rdi,rbx
    0x2720d35: mov    esi,eax
    0x2720d37: call   1e25840 <eastl::vector<GameCore::CityTrade::Reflection::CityRouteInfo1, eastl::allocator>::reserve(unsigned int)@plt>
    0x2720d3c: lea    rbx,[rsp+0x10]
    0x2720d41: mov    rdi,rbx
    0x2720d44: mov    rsi,rbp
    0x2720d47: call   2720e80 <std::__1::function<void (GameCore::Trade::Route const&)>::function<GameCore::Cache::City::Trade::Fill(GameCore::City::Trade const*, GameCore::Cache::City::Trade::Values&)::$_0, void>(GameCore::Cache::City::Trade::Fill(GameCore::City::Trade const*, GameCore::Cache::City::Trade::Values&)::$_0)>
    0x2720d4c: mov    rdi,r15
    0x2720d4f: mov    rsi,rbx
    0x2720d52: call   1f04520 <GameCore::City::Trade::IterateOutgoingRoutes(std::__1::function<void (GameCore::Trade::Route const&)> const&) const@plt>
    0x2720d57: lea    rdi,[rsp+0x10]
    0x2720d5c: call   1ecd360 <std::__1::function<void (GameCore::Trade::Route const&)>::~function()@plt>
    0x2720d61: mov    rbp,QWORD PTR [rsp+0x8]
    0x2720d66: lea    rbx,[rbp+0xa0]
    0x2720d6d: mov    rdi,rbx
    0x2720d70: call   1f6e450 <eastl::vector<GameCore::CityTrade::Reflection::CityRouteInfo1, eastl::allocator>::clear()@plt>
    0x2720d75: mov    rdi,r15
    0x2720d78: call   1ee0860 <GameCore::City::Trade::CountIncomingRoutes() const@plt>
    0x2720d7d: mov    rdi,rbx
    0x2720d80: mov    esi,eax
    0x2720d82: call   1e25840 <eastl::vector<GameCore::CityTrade::Reflection::CityRouteInfo1, eastl::allocator>::reserve(unsigned int)@plt>
    0x2720d87: lea    rbx,[rsp+0x10]
    0x2720d8c: mov    rdi,rbx
    0x2720d8f: mov    rsi,rbp
    0x2720d92: call   2720ea0 <std::__1::function<void (GameCore::Trade::Route const&)>::function<GameCore::Cache::City::Trade::Fill(GameCore::City::Trade const*, GameCore::Cache::City::Trade::Values&)::$_1, void>(GameCore::Cache::City::Trade::Fill(GameCore::City::Trade const*, GameCore::Cache::City::Trade::Values&)::$_1)>
    0x2720d97: mov    rdi,r15
    0x2720d9a: mov    rsi,rbx
    0x2720d9d: call   1f39ee0 <GameCore::City::Trade::IterateIncomingRoutes(std::__1::function<void (GameCore::Trade::Route const&)> const&) const@plt>
    0x2720da2: lea    rdi,[rsp+0x10]
    0x2720da7: call   1ecd360 <std::__1::function<void (GameCore::Trade::Route const&)>::~function()@plt>
    0x2720dac: add    rsp,0x48
    0x2720db0: pop    rbx
    0x2720db1: pop    r12
    0x2720db3: pop    r13
    0x2720db5: pop    r14
    0x2720db7: pop    r15
    0x2720db9: pop    rbp
    0x2720dba: ret
    0x2720dbb: jmp    2720dbd
    0x2720dbd: mov    rbx,rax
    0x2720dc0: lea    rdi,[rsp+0x10]
    0x2720dc5: call   1ecd360 <std::__1::function<void (GameCore::Trade::Route const&)>::~function()@plt>
    0x2720dca: mov    rdi,rbx
    0x2720dcd: call   1f76d40 <_Unwind_Resume@plt>
    */
    throw "TODO: reconstruct 0x2720c80";
}
// XP2 pending 0x2720e10
void GameCore::Cache::City::Trade::Check(const GameCore::City::Trade * pkCityTrade, const GameCore::Cache::City::Trade::Values & kValues) {
    /* XP2 assembly
    0x2720e10: push   r14
    0x2720e12: push   rbx
    0x2720e13: sub    rsp,0xc8
    0x2720e1a: mov    rbx,rdi
    0x2720e1d: lea    r14,[rsp+0x8]
    0x2720e22: mov    rdi,r14
    0x2720e25: call   1f6fd10 <GameCore::Cache::City::Trade::Values::Values()@plt>
    0x2720e2a: mov    rdi,rbx
    0x2720e2d: mov    rsi,r14
    0x2720e30: call   1e4db00 <GameCore::Cache::City::Trade::Fill(GameCore::City::Trade const*, GameCore::Cache::City::Trade::Values&)@plt>
    0x2720e35: lea    rdi,[rsp+0x8]
    0x2720e3a: call   1e09c00 <GameCore::Cache::City::Trade::Values::~Values()@plt>
    0x2720e3f: add    rsp,0xc8
    0x2720e46: pop    rbx
    0x2720e47: pop    r14
    0x2720e49: ret
    0x2720e4a: mov    rbx,rax
    0x2720e4d: lea    rdi,[rsp+0x8]
    0x2720e52: call   1e09c00 <GameCore::Cache::City::Trade::Values::~Values()@plt>
    0x2720e57: mov    rdi,rbx
    0x2720e5a: call   1f76d40 <_Unwind_Resume@plt>
    */
    throw "TODO: reconstruct 0x2720e10";
}
// XP2 pending 0x2720ec0
void GameCore::Cache::City::Trade::Fill(const GameCore::Trade::Route * pkRoute, GameCore::CityTrade::Reflection::CityRouteInfo1 & kValues) {
    /* XP2 assembly
    0x2720ec0: push   rbp
    0x2720ec1: push   r15
    0x2720ec3: push   r14
    0x2720ec5: push   r13
    0x2720ec7: push   r12
    0x2720ec9: push   rbx
    0x2720eca: push   rax
    0x2720ecb: mov    r14,rsi
    0x2720ece: mov    r13,rdi
    0x2720ed1: mov    rbx,rsp
    0x2720ed4: mov    rdi,rbx
    0x2720ed7: mov    rsi,r13
    0x2720eda: call   1e41190 <GameCore::Trade::Route::GetOriginCity() const@plt>
    0x2720edf: mov    rdi,r14
    0x2720ee2: mov    rsi,rbx
    0x2720ee5: call   1fb0d70 <GameCore::Player::CityID::operator=(GameCore::Player::CityID&&)@plt>
    0x2720eea: mov    rbx,rsp
    0x2720eed: mov    rdi,rbx
    0x2720ef0: mov    rsi,r13
    0x2720ef3: call   1ec1800 <GameCore::Trade::Route::GetDestinationCity() const@plt>
    0x2720ef8: lea    rdi,[r14+0x8]
    0x2720efc: mov    rsi,rbx
    0x2720eff: call   1fb0d70 <GameCore::Player::CityID::operator=(GameCore::Player::CityID&&)@plt>
    0x2720f04: lea    rsi,[r13+0x8]
    0x2720f08: lea    rdi,[r14+0x10]
    0x2720f0c: call   1ee1df0 <GameCore::Player::UnitID::operator=(GameCore::Player::UnitID const&)@plt>
    0x2720f11: call   1f5ee30 <GameCore::Definitions::GetYieldDefinitions()@plt>
    0x2720f16: mov    rdi,rax
    0x2720f19: call   1f28460 <GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::Yield>::GetCount() const@plt>
    0x2720f1e: mov    r12d,eax
    0x2720f21: lea    r15,[r14+0x18]
    0x2720f25: mov    rdi,r15
    0x2720f28: mov    esi,r12d
    0x2720f2b: call   1fa2410 <eastl::vector<FixedPointT<8u>, eastl::allocator>::resize(unsigned int)@plt>
    0x2720f30: add    r14,0x38
    0x2720f34: mov    rdi,r14
    0x2720f37: mov    esi,r12d
    0x2720f3a: call   1fa2410 <eastl::vector<FixedPointT<8u>, eastl::allocator>::resize(unsigned int)@plt>
    0x2720f3f: test   r12d,r12d
    0x2720f42: je     2720f9c
    0x2720f44: xor    ebp,ebp
    0x2720f46: mov    rbx,rsp
    0x2720f49: nop    DWORD PTR [rax+0x0]
    0x2720f50: mov    rdi,rbx
    0x2720f53: mov    rsi,r13
    0x2720f56: mov    edx,ebp
    0x2720f58: call   1f6c3b0 <GameCore::Trade::Route::GetOriginYieldAmount(GameCore::YieldTypes) const@plt>
    0x2720f5d: mov    rdi,r15
    0x2720f60: mov    esi,ebp
    0x2720f62: call   1ef5f30 <eastl::vector<FixedPointT<8u>, eastl::allocator>::operator[](unsigned int)@plt>
    0x2720f67: mov    rdi,rax
    0x2720f6a: mov    rsi,rbx
    0x2720f6d: call   1e2efc0 <FixedPointT<8u>::operator=(FixedPointT<8u> const&)@plt>
    0x2720f72: mov    rdi,rbx
    0x2720f75: mov    rsi,r13
    0x2720f78: mov    edx,ebp
    0x2720f7a: call   1e61cd0 <GameCore::Trade::Route::GetDestinationYieldAmount(GameCore::YieldTypes) const@plt>
    0x2720f7f: mov    rdi,r14
    0x2720f82: mov    esi,ebp
    0x2720f84: call   1ef5f30 <eastl::vector<FixedPointT<8u>, eastl::allocator>::operator[](unsigned int)@plt>
    0x2720f89: mov    rdi,rax
    0x2720f8c: mov    rsi,rbx
    0x2720f8f: call   1e2efc0 <FixedPointT<8u>::operator=(FixedPointT<8u> const&)@plt>
    0x2720f94: add    ebp,0x1
    0x2720f97: cmp    r12d,ebp
    0x2720f9a: jne    2720f50
    0x2720f9c: add    rsp,0x8
    0x2720fa0: pop    rbx
    0x2720fa1: pop    r12
    0x2720fa3: pop    r13
    0x2720fa5: pop    r14
    0x2720fa7: pop    r15
    0x2720fa9: pop    rbp
    0x2720faa: ret
    */
    throw "TODO: reconstruct 0x2720ec0";
}
#endif // XP2 scaffold

#if 0 // XP2 scaffold
// GameCore::Cache::City::Trade::Values
// XP2 pending 0x2718500
GameCore::Cache::City::Trade::Values::~Values() {
    /* XP2 assembly
    0x2718500: push   rbx
    0x2718501: mov    rbx,rdi
    0x2718504: lea    rdi,[rbx+0xa0]
    0x271850b: call   1f80190 <eastl::vector<GameCore::CityTrade::Reflection::CityRouteInfo1, eastl::allocator>::~vector()@plt>
    0x2718510: sub    rbx,0xffffffffffffff80
    0x2718514: mov    rdi,rbx
    0x2718517: pop    rbx
    0x2718518: jmp    1f80190 <eastl::vector<GameCore::CityTrade::Reflection::CityRouteInfo1, eastl::allocator>::~vector()@plt>
    */
    throw "TODO: reconstruct 0x2718500";
}
// XP2 pending 0x2721250
GameCore::Cache::City::Trade::Values & GameCore::Cache::City::Trade::Values::operator=(const GameCore::Cache::City::Trade::Values &) {
    /* XP2 assembly
    0x2721250: push   r14
    0x2721252: push   rbx
    0x2721253: push   rax
    0x2721254: mov    rbx,rsi
    0x2721257: mov    r14,rdi
    0x272125a: movups xmm0,XMMWORD PTR [rbx+0x70]
    0x272125e: movups XMMWORD PTR [r14+0x70],xmm0
    0x2721263: movups xmm0,XMMWORD PTR [rbx+0x60]
    0x2721267: movups XMMWORD PTR [r14+0x60],xmm0
    0x272126c: movups xmm0,XMMWORD PTR [rbx+0x50]
    0x2721270: movups XMMWORD PTR [r14+0x50],xmm0
    0x2721275: movups xmm0,XMMWORD PTR [rbx+0x40]
    0x2721279: movups XMMWORD PTR [r14+0x40],xmm0
    0x272127e: movups xmm0,XMMWORD PTR [rbx]
    0x2721281: movups xmm1,XMMWORD PTR [rbx+0x10]
    0x2721285: movups xmm2,XMMWORD PTR [rbx+0x20]
    0x2721289: movups xmm3,XMMWORD PTR [rbx+0x30]
    0x272128d: movups XMMWORD PTR [r14+0x30],xmm3
    0x2721292: movups XMMWORD PTR [r14+0x20],xmm2
    0x2721297: movups XMMWORD PTR [r14+0x10],xmm1
    0x272129c: movups XMMWORD PTR [r14],xmm0
    0x27212a0: sub    rdi,0xffffffffffffff80
    0x27212a4: sub    rsi,0xffffffffffffff80
    0x27212a8: call   1ea84f0 <eastl::vector<GameCore::CityTrade::Reflection::CityRouteInfo1, eastl::allocator>::operator=(eastl::vector<GameCore::CityTrade::Reflection::CityRouteInfo1, eastl::allocator> const&)@plt>
    0x27212ad: lea    rdi,[r14+0xa0]
    0x27212b4: add    rbx,0xa0
    0x27212bb: mov    rsi,rbx
    0x27212be: call   1ea84f0 <eastl::vector<GameCore::CityTrade::Reflection::CityRouteInfo1, eastl::allocator>::operator=(eastl::vector<GameCore::CityTrade::Reflection::CityRouteInfo1, eastl::allocator> const&)@plt>
    0x27212c3: mov    rax,r14
    0x27212c6: add    rsp,0x8
    0x27212ca: pop    rbx
    0x27212cb: pop    r14
    0x27212cd: ret
    */
    throw "TODO: reconstruct 0x2721250";
}
// XP2 pending 0x2720bc0
GameCore::Cache::City::Trade::Values::Values() {
    /* XP2 assembly
    0x2720bc0: push   r14
    0x2720bc2: push   rbx
    0x2720bc3: push   rax
    0x2720bc4: mov    rbx,rdi
    0x2720bc7: mov    r14,rbx
    0x2720bca: sub    r14,0xffffffffffffff80
    0x2720bce: mov    rdi,r14
    0x2720bd1: call   1f18be0 <eastl::vector<GameCore::CityTrade::Reflection::CityRouteInfo1, eastl::allocator>::vector()@plt>
    0x2720bd6: lea    rdi,[rbx+0xa0]
    0x2720bdd: call   1f18be0 <eastl::vector<GameCore::CityTrade::Reflection::CityRouteInfo1, eastl::allocator>::vector()@plt>
    0x2720be2: mov    BYTE PTR [rsp+0x7],0x0
    0x2720be7: lea    rsi,[rsp+0x7]
    0x2720bec: mov    rdi,rbx
    0x2720bef: call   1ece060 <Types::StaticArray<bool, 64ul>::fill(bool const&)@plt>
    0x2720bf4: add    rbx,0x40
    0x2720bf8: mov    BYTE PTR [rsp+0x6],0x0
    0x2720bfd: lea    rsi,[rsp+0x6]
    0x2720c02: mov    rdi,rbx
    0x2720c05: call   1ece060 <Types::StaticArray<bool, 64ul>::fill(bool const&)@plt>
    0x2720c0a: add    rsp,0x8
    0x2720c0e: pop    rbx
    0x2720c0f: pop    r14
    0x2720c11: ret
    0x2720c12: mov    rbx,rax
    0x2720c15: mov    rdi,r14
    0x2720c18: call   1f80190 <eastl::vector<GameCore::CityTrade::Reflection::CityRouteInfo1, eastl::allocator>::~vector()@plt>
    0x2720c1d: mov    rdi,rbx
    0x2720c20: call   1f76d40 <_Unwind_Resume@plt>
    */
    throw "TODO: reconstruct 0x2720bc0";
}
#endif // XP2 scaffold
