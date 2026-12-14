
#if 0 // XP2 scaffold
// GameCore::Cache::Player::Resources
// XP2 pending 0x27e7be0
GameCore::Cache::Player::Resources::Resources(GameCore::Cache::Player::Instance * pkPlayer) {
    /* XP2 assembly
    0x27e7be0: mov    QWORD PTR [rdi],rsi
    0x27e7be3: add    rdi,0x8
    0x27e7be7: jmp    1e24a20 <GameCore::Cache::Player::Resources::Values::Values()@plt>
    */
    throw "TODO: reconstruct 0x27e7be0";
}
// XP2 pending 0x27e7bf0
GameCore::Cache::Player::Resources::~Resources() {
    /* XP2 assembly
    0x27e7bf0: add    rdi,0x8
    0x27e7bf4: jmp    1e4bf50 <GameCore::Cache::Player::Resources::Values::~Values()@plt>
    */
    throw "TODO: reconstruct 0x27e7bf0";
}
// XP2 pending 0x27e7c00
void GameCore::Cache::Player::Resources::Initialize(const GameCore::Player::Resources * pkResources, bool bInitailizeChildObjects) {
    /* XP2 assembly
    0x27e7c00: xor    ecx,ecx
    0x27e7c02: jmp    1f32a80 <GameCore::Cache::Player::Resources::Update(GameCore::Player::Resources const*, bool, bool)@plt>
    */
    throw "TODO: reconstruct 0x27e7c00";
}
// XP2 pending 0x27e7c40
void GameCore::Cache::Player::Resources::Uninitialize() {
    /* XP2 assembly
    0x27e7c40: push   rbx
    0x27e7c41: mov    rbx,rdi
    0x27e7c44: lea    rdi,[rbx+0x8]
    0x27e7c48: call   1e730f0 <Types::Vector<int, Types::LinearAlloc::Default<1u, 0u> >::clear()@plt>
    0x27e7c4d: lea    rdi,[rbx+0x20]
    0x27e7c51: call   1e730f0 <Types::Vector<int, Types::LinearAlloc::Default<1u, 0u> >::clear()@plt>
    0x27e7c56: lea    rdi,[rbx+0x38]
    0x27e7c5a: call   1e09de0 <Types::Vector<GameCore::Player::CityResource, Types::LinearAlloc::Default<1u, 0u> >::clear()@plt>
    0x27e7c5f: lea    rdi,[rbx+0x50]
    0x27e7c63: call   1e730f0 <Types::Vector<int, Types::LinearAlloc::Default<1u, 0u> >::clear()@plt>
    0x27e7c68: lea    rdi,[rbx+0x68]
    0x27e7c6c: call   1e730f0 <Types::Vector<int, Types::LinearAlloc::Default<1u, 0u> >::clear()@plt>
    0x27e7c71: mov    rdi,rbx
    0x27e7c74: sub    rdi,0xffffffffffffff80
    0x27e7c78: call   1e730f0 <Types::Vector<int, Types::LinearAlloc::Default<1u, 0u> >::clear()@plt>
    0x27e7c7d: lea    rdi,[rbx+0x98]
    0x27e7c84: call   1e730f0 <Types::Vector<int, Types::LinearAlloc::Default<1u, 0u> >::clear()@plt>
    0x27e7c89: lea    rdi,[rbx+0xb0]
    0x27e7c90: call   1e730f0 <Types::Vector<int, Types::LinearAlloc::Default<1u, 0u> >::clear()@plt>
    0x27e7c95: lea    rdi,[rbx+0xc8]
    0x27e7c9c: call   1e730f0 <Types::Vector<int, Types::LinearAlloc::Default<1u, 0u> >::clear()@plt>
    0x27e7ca1: add    rbx,0xe0
    0x27e7ca8: mov    rdi,rbx
    0x27e7cab: pop    rbx
    0x27e7cac: jmp    1e730f0 <Types::Vector<int, Types::LinearAlloc::Default<1u, 0u> >::clear()@plt>
    */
    throw "TODO: reconstruct 0x27e7c40";
}
// XP2 pending 0x27e7c10
void GameCore::Cache::Player::Resources::Update(const GameCore::Player::Resources * pkResources, bool bUpdateChildObjects, bool bSyncCheck) {
    /* XP2 assembly
    0x27e7c10: push   r14
    0x27e7c12: push   rbx
    0x27e7c13: push   rax
    0x27e7c14: mov    r14,rsi
    0x27e7c17: mov    rbx,rdi
    0x27e7c1a: test   ecx,ecx
    0x27e7c1c: je     27e7c26
    0x27e7c1e: mov    rdi,r14
    0x27e7c21: call   1e8dff0 <GameCore::Cache::Player::Resources::Check(GameCore::Player::Resources const*, GameCore::Cache::Player::Resources::Values const&)@plt>
    0x27e7c26: add    rbx,0x8
    0x27e7c2a: xor    edx,edx
    0x27e7c2c: mov    rdi,r14
    0x27e7c2f: mov    rsi,rbx
    0x27e7c32: add    rsp,0x8
    0x27e7c36: pop    rbx
    0x27e7c37: pop    r14
    0x27e7c39: jmp    1e87460 <GameCore::Cache::Player::Resources::Fill(GameCore::Player::Resources const*, GameCore::Cache::Player::Resources::Values&, bool)@plt>
    */
    throw "TODO: reconstruct 0x27e7c10";
}
// XP2 pending 0x27e7e00
void GameCore::Cache::Player::Resources::Update(const GameCore::Cache::PlayerResources::EventStream::Entry & kEventData, bool bUpdateChildObjects) {
    /* XP2 assembly
    0x27e7e00: push   r14
    0x27e7e02: push   rbx
    0x27e7e03: push   rax
    0x27e7e04: mov    r14,rsi
    0x27e7e07: mov    rbx,rdi
    0x27e7e0a: lea    rsi,[r14+0x8]
    0x27e7e0e: lea    rdi,[rbx+0x8]
    0x27e7e12: call   1f01850 <Types::Vector<int, Types::LinearAlloc::Default<1u, 0u> >::operator=(Types::Vector<int, Types::LinearAlloc::Default<1u, 0u> > const&)@plt>
    0x27e7e17: lea    rsi,[r14+0x20]
    0x27e7e1b: lea    rdi,[rbx+0x20]
    0x27e7e1f: call   1f01850 <Types::Vector<int, Types::LinearAlloc::Default<1u, 0u> >::operator=(Types::Vector<int, Types::LinearAlloc::Default<1u, 0u> > const&)@plt>
    0x27e7e24: lea    rsi,[r14+0x38]
    0x27e7e28: lea    rdi,[rbx+0x38]
    0x27e7e2c: call   1f44940 <Types::Vector<GameCore::Player::CityResource, Types::LinearAlloc::Default<1u, 0u> >::operator=(Types::Vector<GameCore::Player::CityResource, Types::LinearAlloc::Default<1u, 0u> > const&)@plt>
    0x27e7e31: lea    rsi,[r14+0x50]
    0x27e7e35: lea    rdi,[rbx+0x50]
    0x27e7e39: call   1f01850 <Types::Vector<int, Types::LinearAlloc::Default<1u, 0u> >::operator=(Types::Vector<int, Types::LinearAlloc::Default<1u, 0u> > const&)@plt>
    0x27e7e3e: lea    rsi,[r14+0x68]
    0x27e7e42: lea    rdi,[rbx+0x68]
    0x27e7e46: call   1f01850 <Types::Vector<int, Types::LinearAlloc::Default<1u, 0u> >::operator=(Types::Vector<int, Types::LinearAlloc::Default<1u, 0u> > const&)@plt>
    0x27e7e4b: mov    rsi,r14
    0x27e7e4e: sub    rsi,0xffffffffffffff80
    0x27e7e52: mov    rdi,rbx
    0x27e7e55: sub    rdi,0xffffffffffffff80
    0x27e7e59: call   1f01850 <Types::Vector<int, Types::LinearAlloc::Default<1u, 0u> >::operator=(Types::Vector<int, Types::LinearAlloc::Default<1u, 0u> > const&)@plt>
    0x27e7e5e: lea    rsi,[r14+0x98]
    0x27e7e65: lea    rdi,[rbx+0x98]
    0x27e7e6c: call   1f01850 <Types::Vector<int, Types::LinearAlloc::Default<1u, 0u> >::operator=(Types::Vector<int, Types::LinearAlloc::Default<1u, 0u> > const&)@plt>
    0x27e7e71: lea    rsi,[r14+0xb0]
    0x27e7e78: lea    rdi,[rbx+0xb0]
    0x27e7e7f: call   1f01850 <Types::Vector<int, Types::LinearAlloc::Default<1u, 0u> >::operator=(Types::Vector<int, Types::LinearAlloc::Default<1u, 0u> > const&)@plt>
    0x27e7e84: lea    rsi,[r14+0xc8]
    0x27e7e8b: lea    rdi,[rbx+0xc8]
    0x27e7e92: call   1f01850 <Types::Vector<int, Types::LinearAlloc::Default<1u, 0u> >::operator=(Types::Vector<int, Types::LinearAlloc::Default<1u, 0u> > const&)@plt>
    0x27e7e97: add    r14,0xe0
    0x27e7e9e: add    rbx,0xe0
    0x27e7ea5: mov    rdi,rbx
    0x27e7ea8: mov    rsi,r14
    0x27e7eab: add    rsp,0x8
    0x27e7eaf: pop    rbx
    0x27e7eb0: pop    r14
    0x27e7eb2: jmp    1f01850 <Types::Vector<int, Types::LinearAlloc::Default<1u, 0u> >::operator=(Types::Vector<int, Types::LinearAlloc::Default<1u, 0u> > const&)@plt>
    */
    throw "TODO: reconstruct 0x27e7e00";
}
// XP2 pending 0x27e7ec0
int GameCore::Cache::Player::Resources::GetResourceAmount(GameCore::ResourceTypes resource) const {
    /* XP2 assembly
    0x27e7ec0: push   rbx
    0x27e7ec1: mov    rbx,rdi
    0x27e7ec4: mov    edi,esi
    0x27e7ec6: call   1e2a5b0 <GameCore::Types::GetIndex(GameCore::ResourceTypes)@plt>
    0x27e7ecb: add    rbx,0x8
    0x27e7ecf: movsxd rsi,eax
    0x27e7ed2: mov    rdi,rbx
    0x27e7ed5: call   1e75420 <Types::Vector<int, Types::LinearAlloc::Default<1u, 0u> >::operator[](unsigned long) const@plt>
    0x27e7eda: mov    eax,DWORD PTR [rax]
    0x27e7edc: pop    rbx
    0x27e7edd: ret
    */
    throw "TODO: reconstruct 0x27e7ec0";
}
// XP2 pending 0x27e7ee0
bool GameCore::Cache::Player::Resources::HasResource(GameCore::ResourceTypes resource) const {
    /* XP2 assembly
    0x27e7ee0: push   rax
    0x27e7ee1: call   1ed1110 <GameCore::Cache::Player::Resources::GetResourceAmount(GameCore::ResourceTypes) const@plt>
    0x27e7ee6: test   eax,eax
    0x27e7ee8: setg   al
    0x27e7eeb: pop    rcx
    0x27e7eec: ret
    */
    throw "TODO: reconstruct 0x27e7ee0";
}
// XP2 pending 0x27e8020
int GameCore::Cache::Player::Resources::GetExportedResourceAmount(GameCore::ResourceTypes resource) const {
    /* XP2 assembly
    0x27e8020: push   rbx
    0x27e8021: mov    rbx,rdi
    0x27e8024: mov    edi,esi
    0x27e8026: call   1e2a5b0 <GameCore::Types::GetIndex(GameCore::ResourceTypes)@plt>
    0x27e802b: add    rbx,0x20
    0x27e802f: movsxd rsi,eax
    0x27e8032: mov    rdi,rbx
    0x27e8035: call   1e75420 <Types::Vector<int, Types::LinearAlloc::Default<1u, 0u> >::operator[](unsigned long) const@plt>
    0x27e803a: mov    eax,DWORD PTR [rax]
    0x27e803c: pop    rbx
    0x27e803d: ret
    */
    throw "TODO: reconstruct 0x27e8020";
}
// XP2 pending 0x27e8040
bool GameCore::Cache::Player::Resources::HasExportedResource(GameCore::ResourceTypes resource) const {
    /* XP2 assembly
    0x27e8040: push   rax
    0x27e8041: call   1f43000 <GameCore::Cache::Player::Resources::GetExportedResourceAmount(GameCore::ResourceTypes) const@plt>
    0x27e8046: test   eax,eax
    0x27e8048: setg   al
    0x27e804b: pop    rcx
    0x27e804c: ret
    */
    throw "TODO: reconstruct 0x27e8040";
}
// XP2 pending 0x27e7ef0
int GameCore::Cache::Player::Resources::GetReservedResourceAmount(GameCore::ResourceTypes resource) const {
    /* XP2 assembly
    0x27e7ef0: push   rbx
    0x27e7ef1: mov    rbx,rdi
    0x27e7ef4: mov    edi,esi
    0x27e7ef6: call   1e2a5b0 <GameCore::Types::GetIndex(GameCore::ResourceTypes)@plt>
    0x27e7efb: add    rbx,0x50
    0x27e7eff: movsxd rsi,eax
    0x27e7f02: mov    rdi,rbx
    0x27e7f05: call   1e75420 <Types::Vector<int, Types::LinearAlloc::Default<1u, 0u> >::operator[](unsigned long) const@plt>
    0x27e7f0a: mov    eax,DWORD PTR [rax]
    0x27e7f0c: pop    rbx
    0x27e7f0d: ret
    */
    throw "TODO: reconstruct 0x27e7ef0";
}
// XP2 pending 0x27e7f10
int GameCore::Cache::Player::Resources::GetResourceAccumulationPerTurn(GameCore::ResourceTypes resource) const {
    /* XP2 assembly
    0x27e7f10: push   rbx
    0x27e7f11: mov    rbx,rdi
    0x27e7f14: mov    edi,esi
    0x27e7f16: call   1e2a5b0 <GameCore::Types::GetIndex(GameCore::ResourceTypes)@plt>
    0x27e7f1b: add    rbx,0x68
    0x27e7f1f: movsxd rsi,eax
    0x27e7f22: mov    rdi,rbx
    0x27e7f25: call   1e75420 <Types::Vector<int, Types::LinearAlloc::Default<1u, 0u> >::operator[](unsigned long) const@plt>
    0x27e7f2a: mov    eax,DWORD PTR [rax]
    0x27e7f2c: pop    rbx
    0x27e7f2d: ret
    */
    throw "TODO: reconstruct 0x27e7f10";
}
// XP2 pending 0x27e7f30
int GameCore::Cache::Player::Resources::GetResourceImportPerTurn(GameCore::ResourceTypes resource) const {
    /* XP2 assembly
    0x27e7f30: push   rbx
    0x27e7f31: mov    rbx,rdi
    0x27e7f34: mov    edi,esi
    0x27e7f36: call   1e2a5b0 <GameCore::Types::GetIndex(GameCore::ResourceTypes)@plt>
    0x27e7f3b: sub    rbx,0xffffffffffffff80
    0x27e7f3f: movsxd rsi,eax
    0x27e7f42: mov    rdi,rbx
    0x27e7f45: call   1e75420 <Types::Vector<int, Types::LinearAlloc::Default<1u, 0u> >::operator[](unsigned long) const@plt>
    0x27e7f4a: mov    eax,DWORD PTR [rax]
    0x27e7f4c: pop    rbx
    0x27e7f4d: ret
    */
    throw "TODO: reconstruct 0x27e7f30";
}
// XP2 pending 0x27e7f50
int GameCore::Cache::Player::Resources::GetBonusResourcePerTurn(GameCore::ResourceTypes resource) const {
    /* XP2 assembly
    0x27e7f50: push   rbx
    0x27e7f51: mov    rbx,rdi
    0x27e7f54: mov    edi,esi
    0x27e7f56: call   1e2a5b0 <GameCore::Types::GetIndex(GameCore::ResourceTypes)@plt>
    0x27e7f5b: add    rbx,0x98
    0x27e7f62: movsxd rsi,eax
    0x27e7f65: mov    rdi,rbx
    0x27e7f68: call   1e75420 <Types::Vector<int, Types::LinearAlloc::Default<1u, 0u> >::operator[](unsigned long) const@plt>
    0x27e7f6d: mov    eax,DWORD PTR [rax]
    0x27e7f6f: pop    rbx
    0x27e7f70: ret
    */
    throw "TODO: reconstruct 0x27e7f50";
}
// XP2 pending 0x27e7f80
int GameCore::Cache::Player::Resources::GetUnitResourceDemandPerTurn(GameCore::ResourceTypes resource) const {
    /* XP2 assembly
    0x27e7f80: push   rbx
    0x27e7f81: mov    rbx,rdi
    0x27e7f84: mov    edi,esi
    0x27e7f86: call   1e2a5b0 <GameCore::Types::GetIndex(GameCore::ResourceTypes)@plt>
    0x27e7f8b: add    rbx,0xb0
    0x27e7f92: movsxd rsi,eax
    0x27e7f95: mov    rdi,rbx
    0x27e7f98: call   1e75420 <Types::Vector<int, Types::LinearAlloc::Default<1u, 0u> >::operator[](unsigned long) const@plt>
    0x27e7f9d: mov    eax,DWORD PTR [rax]
    0x27e7f9f: pop    rbx
    0x27e7fa0: ret
    */
    throw "TODO: reconstruct 0x27e7f80";
}
// XP2 pending 0x27e7fb0
int GameCore::Cache::Player::Resources::GetPowerResourceDemandPerTurn(GameCore::ResourceTypes resource) const {
    /* XP2 assembly
    0x27e7fb0: push   rbp
    0x27e7fb1: push   rbx
    0x27e7fb2: push   rax
    0x27e7fb3: mov    ebp,esi
    0x27e7fb5: mov    rbx,rdi
    0x27e7fb8: mov    rdi,QWORD PTR [rbx]
    0x27e7fbb: call   1e4f0b0 <GameCore::Cache::Player::Instance::GetID() const@plt>
    0x27e7fc0: mov    edi,ebp
    0x27e7fc2: call   1e2a5b0 <GameCore::Types::GetIndex(GameCore::ResourceTypes)@plt>
    0x27e7fc7: add    rbx,0xc8
    0x27e7fce: movsxd rsi,eax
    0x27e7fd1: mov    rdi,rbx
    0x27e7fd4: call   1e75420 <Types::Vector<int, Types::LinearAlloc::Default<1u, 0u> >::operator[](unsigned long) const@plt>
    0x27e7fd9: mov    eax,DWORD PTR [rax]
    0x27e7fdb: add    rsp,0x8
    0x27e7fdf: pop    rbx
    0x27e7fe0: pop    rbp
    0x27e7fe1: ret
    */
    throw "TODO: reconstruct 0x27e7fb0";
}
// XP2 pending 0x27e7ff0
int GameCore::Cache::Player::Resources::GetResourceStockpileCap(GameCore::ResourceTypes eResource) const {
    /* XP2 assembly
    0x27e7ff0: push   rbx
    0x27e7ff1: mov    rbx,rdi
    0x27e7ff4: mov    edi,esi
    0x27e7ff6: call   1e2a5b0 <GameCore::Types::GetIndex(GameCore::ResourceTypes)@plt>
    0x27e7ffb: add    rbx,0xe0
    0x27e8002: movsxd rsi,eax
    0x27e8005: mov    rdi,rbx
    0x27e8008: call   1e75420 <Types::Vector<int, Types::LinearAlloc::Default<1u, 0u> >::operator[](unsigned long) const@plt>
    0x27e800d: mov    eax,DWORD PTR [rax]
    0x27e800f: pop    rbx
    0x27e8010: ret
    */
    throw "TODO: reconstruct 0x27e7ff0";
}
// XP2 pending 0x27e8050
void GameCore::Cache::Player::Resources::GetResourceAllocationCities(GameCore::ResourceTypes resource, Types::Vector<unsigned int, Types::LinearAlloc::Default<1, 0> > & cityIDs) const {
    /* XP2 assembly
    0x27e8050: push   rbp
    0x27e8051: push   r15
    0x27e8053: push   r14
    0x27e8055: push   rbx
    0x27e8056: push   rax
    0x27e8057: mov    r14,rdx
    0x27e805a: mov    r15d,esi
    0x27e805d: mov    rbp,rdi
    0x27e8060: mov    rdi,r14
    0x27e8063: call   1f19490 <Types::Vector<unsigned int, Types::LinearAlloc::Default<1u, 0u> >::clear()@plt>
    0x27e8068: add    rbp,0x38
    0x27e806c: mov    rdi,rbp
    0x27e806f: call   1eba5c0 <Types::Vector<GameCore::Player::CityResource, Types::LinearAlloc::Default<1u, 0u> >::begin() const@plt>
    0x27e8074: mov    rbx,rax
    0x27e8077: mov    rdi,rbp
    0x27e807a: call   1e6d990 <Types::Vector<GameCore::Player::CityResource, Types::LinearAlloc::Default<1u, 0u> >::end() const@plt>
    0x27e807f: mov    rbp,rax
    0x27e8082: cmp    rbx,rbp
    0x27e8085: je     27e80aa
    0x27e8087: nop    WORD PTR [rax+rax*1+0x0]
    0x27e8090: cmp    DWORD PTR [rbx+0x4],r15d
    0x27e8094: jne    27e80a1
    0x27e8096: mov    rdi,r14
    0x27e8099: mov    rsi,rbx
    0x27e809c: call   1edbc90 <Types::Vector<unsigned int, Types::LinearAlloc::Default<1u, 0u> >::push_back(unsigned int const&)@plt>
    0x27e80a1: add    rbx,0x8
    0x27e80a5: cmp    rbp,rbx
    0x27e80a8: jne    27e8090
    0x27e80aa: add    rsp,0x8
    0x27e80ae: pop    rbx
    0x27e80af: pop    r14
    0x27e80b1: pop    r15
    0x27e80b3: pop    rbp
    0x27e80b4: ret
    */
    throw "TODO: reconstruct 0x27e8050";
}
// XP2 pending 0x27e80c0
void GameCore::Cache::Player::Resources::GetCityResourceAllocations(uint cityID, Types::Vector<GameCore::ResourceTypes, Types::LinearAlloc::Default<1, 0> > & resources) const {
    /* XP2 assembly
    0x27e80c0: push   rbp
    0x27e80c1: push   r15
    0x27e80c3: push   r14
    0x27e80c5: push   rbx
    0x27e80c6: push   rax
    0x27e80c7: mov    r14,rdx
    0x27e80ca: mov    r15d,esi
    0x27e80cd: mov    rbp,rdi
    0x27e80d0: mov    rdi,r14
    0x27e80d3: call   1e95510 <Types::Vector<GameCore::ResourceTypes, Types::LinearAlloc::Default<1u, 0u> >::clear()@plt>
    0x27e80d8: add    rbp,0x38
    0x27e80dc: mov    rdi,rbp
    0x27e80df: call   1eba5c0 <Types::Vector<GameCore::Player::CityResource, Types::LinearAlloc::Default<1u, 0u> >::begin() const@plt>
    0x27e80e4: mov    rbx,rax
    0x27e80e7: mov    rdi,rbp
    0x27e80ea: call   1e6d990 <Types::Vector<GameCore::Player::CityResource, Types::LinearAlloc::Default<1u, 0u> >::end() const@plt>
    0x27e80ef: mov    rbp,rax
    0x27e80f2: cmp    rbx,rbp
    0x27e80f5: je     27e811b
    0x27e80f7: sub    rbp,rbx
    0x27e80fa: add    rbx,0x4
    0x27e80fe: xchg   ax,ax
    0x27e8100: cmp    DWORD PTR [rbx-0x4],r15d
    0x27e8104: jne    27e8111
    0x27e8106: mov    rdi,r14
    0x27e8109: mov    rsi,rbx
    0x27e810c: call   1e76110 <Types::Vector<GameCore::ResourceTypes, Types::LinearAlloc::Default<1u, 0u> >::push_back(GameCore::ResourceTypes const&)@plt>
    0x27e8111: add    rbx,0x8
    0x27e8115: add    rbp,0xfffffffffffffff8
    0x27e8119: jne    27e8100
    0x27e811b: add    rsp,0x8
    0x27e811f: pop    rbx
    0x27e8120: pop    r14
    0x27e8122: pop    r15
    0x27e8124: pop    rbp
    0x27e8125: ret
    */
    throw "TODO: reconstruct 0x27e80c0";
}
// XP2 pending 0x27e8130
bool GameCore::Cache::Player::Resources::IsResourceVisible(GameCore::ResourceTypes resource) const {
    /* XP2 assembly
    0x27e8130: push   rbx
    0x27e8131: mov    ebx,esi
    0x27e8133: mov    rdi,QWORD PTR [rdi]
    0x27e8136: call   1e4f0b0 <GameCore::Cache::Player::Instance::GetID() const@plt>
    0x27e813b: mov    edi,eax
    0x27e813d: call   1f84f90 <GameCore::Context::Globals::GetPlayer(GameCore::PlayerTypes)@plt>
    0x27e8142: mov    rdi,rax
    0x27e8145: call   1f32e70 <GameCore::Player::Instance::GetResources() const@plt>
    0x27e814a: mov    rdi,rax
    0x27e814d: mov    esi,ebx
    0x27e814f: pop    rbx
    0x27e8150: jmp    1e305a0 <GameCore::Player::Resources::IsResourceVisible(GameCore::ResourceTypes) const@plt>
    */
    throw "TODO: reconstruct 0x27e8130";
}
// XP2 pending 0x27e8160
bool GameCore::Cache::Player::Resources::IsResourceBanned(GameCore::ResourceTypes resource) const {
    /* XP2 assembly
    0x27e8160: push   rbx
    0x27e8161: mov    ebx,esi
    0x27e8163: mov    rdi,QWORD PTR [rdi]
    0x27e8166: call   1e4f0b0 <GameCore::Cache::Player::Instance::GetID() const@plt>
    0x27e816b: mov    edi,eax
    0x27e816d: call   1f84f90 <GameCore::Context::Globals::GetPlayer(GameCore::PlayerTypes)@plt>
    0x27e8172: mov    rdi,rax
    0x27e8175: call   1f32e70 <GameCore::Player::Instance::GetResources() const@plt>
    0x27e817a: mov    rdi,rax
    0x27e817d: mov    esi,ebx
    0x27e817f: call   1f90680 <GameCore::Player::Resources::IsBannedResource(GameCore::ResourceTypes) const@plt>
    0x27e8184: test   eax,eax
    0x27e8186: setne  al
    0x27e8189: pop    rbx
    0x27e818a: ret
    */
    throw "TODO: reconstruct 0x27e8160";
}
// XP2 pending 0x27e8190
bool GameCore::Cache::Player::Resources::IsResourceExtractableAt(const GameCore::Cache::Map::Plot::Instance * plot) const {
    /* XP2 assembly
    0x27e8190: push   rbp
    0x27e8191: push   r15
    0x27e8193: push   r14
    0x27e8195: push   r12
    0x27e8197: push   rbx
    0x27e8198: mov    rbx,rsi
    0x27e819b: mov    r14,rdi
    0x27e819e: call   1e77230 <GameCore::Context::Globals::GetMap()@plt>
    0x27e81a3: mov    r15,rax
    0x27e81a6: mov    rax,QWORD PTR [r15]
    0x27e81a9: mov    r12,QWORD PTR [rax+0x68]
    0x27e81ad: mov    rdi,rbx
    0x27e81b0: call   1fb8a58 <GameCore::Map::Plot::Instance::GetX() const@plt>
    0x27e81b5: mov    ebp,eax
    0x27e81b7: mov    rdi,rbx
    0x27e81ba: call   1fb8910 <GameCore::Map::Plot::Instance::GetY() const@plt>
    0x27e81bf: mov    rdi,r15
    0x27e81c2: mov    esi,ebp
    0x27e81c4: mov    edx,eax
    0x27e81c6: call   r12
    0x27e81c9: mov    rbx,rax
    0x27e81cc: mov    rdi,QWORD PTR [r14]
    0x27e81cf: call   1e4f0b0 <GameCore::Cache::Player::Instance::GetID() const@plt>
    0x27e81d4: mov    edi,eax
    0x27e81d6: call   1f84f90 <GameCore::Context::Globals::GetPlayer(GameCore::PlayerTypes)@plt>
    0x27e81db: mov    rdi,rax
    0x27e81de: call   1f32e70 <GameCore::Player::Instance::GetResources() const@plt>
    0x27e81e3: mov    rdi,rax
    0x27e81e6: mov    rsi,rbx
    0x27e81e9: pop    rbx
    0x27e81ea: pop    r12
    0x27e81ec: pop    r14
    0x27e81ee: pop    r15
    0x27e81f0: pop    rbp
    0x27e81f1: jmp    1e71570 <GameCore::Player::Resources::IsResourceExtractableAt(GameCore::Map::Plot::Instance const*) const@plt>
    */
    throw "TODO: reconstruct 0x27e8190";
}
// XP2 pending 0x27e8200
void GameCore::Cache::Player::Resources::GetResourcesExtractedByCity(uint cityID, GameCore::Player::ResourceSourceArray & kList) {
    /* XP2 assembly
    0x27e8200: push   rbp
    0x27e8201: push   rbx
    0x27e8202: push   rax
    0x27e8203: mov    rbx,rdx
    0x27e8206: mov    ebp,esi
    0x27e8208: mov    rdi,QWORD PTR [rdi]
    0x27e820b: call   1e4f0b0 <GameCore::Cache::Player::Instance::GetID() const@plt>
    0x27e8210: mov    edi,eax
    0x27e8212: call   1f84f90 <GameCore::Context::Globals::GetPlayer(GameCore::PlayerTypes)@plt>
    0x27e8217: mov    rdi,rax
    0x27e821a: call   1f32e70 <GameCore::Player::Instance::GetResources() const@plt>
    0x27e821f: mov    rdi,rax
    0x27e8222: mov    esi,ebp
    0x27e8224: mov    rdx,rbx
    0x27e8227: add    rsp,0x8
    0x27e822b: pop    rbx
    0x27e822c: pop    rbp
    0x27e822d: jmp    1f0d6e0 <GameCore::Player::Resources::GetResourcesExtractedByCity(unsigned int, Types::Vector<GameCore::Player::ResourceSource, Types::LinearAlloc::Default<1u, 0u> >&) const@plt>
    */
    throw "TODO: reconstruct 0x27e8200";
}
// XP2 pending 0x27e8240
void GameCore::Cache::Player::Resources::GetResourcesExtractedByCity(uint cityID, GameCore::Player::ResourceSourceSummaryArray & kList) {
    /* XP2 assembly
    0x27e8240: push   rbp
    0x27e8241: push   rbx
    0x27e8242: push   rax
    0x27e8243: mov    rbx,rdx
    0x27e8246: mov    ebp,esi
    0x27e8248: mov    rdi,QWORD PTR [rdi]
    0x27e824b: call   1e4f0b0 <GameCore::Cache::Player::Instance::GetID() const@plt>
    0x27e8250: mov    edi,eax
    0x27e8252: call   1f84f90 <GameCore::Context::Globals::GetPlayer(GameCore::PlayerTypes)@plt>
    0x27e8257: mov    rdi,rax
    0x27e825a: call   1f32e70 <GameCore::Player::Instance::GetResources() const@plt>
    0x27e825f: mov    rdi,rax
    0x27e8262: mov    esi,ebp
    0x27e8264: mov    rdx,rbx
    0x27e8267: add    rsp,0x8
    0x27e826b: pop    rbx
    0x27e826c: pop    rbp
    0x27e826d: jmp    1e3f970 <GameCore::Player::Resources::GetResourcesExtractedByCity(unsigned int, Types::Vector<GameCore::Player::ResourceSourceSummary, Types::LinearAlloc::Default<1u, 0u> >&) const@plt>
    */
    throw "TODO: reconstruct 0x27e8240";
}
// XP2 pending 0x27e7d20
void GameCore::Cache::Player::Resources::Fill(const GameCore::Player::Resources * pkResources, GameCore::Cache::Player::Resources::Values & kValues, bool bUpdateChildObjects) {
    /* XP2 assembly
    0x27e7d20: push   r15
    0x27e7d22: push   r14
    0x27e7d24: push   r12
    0x27e7d26: push   rbx
    0x27e7d27: push   rax
    0x27e7d28: mov    rbx,rsi
    0x27e7d2b: mov    r14,rdi
    0x27e7d2e: call   1f0b540 <GameCore::Player::Resources::GetAvailableResourceAmounts(Types::Vector<int, Types::LinearAlloc::Default<1u, 0u> >&) const@plt>
    0x27e7d33: lea    rsi,[rbx+0x18]
    0x27e7d37: mov    rdi,r14
    0x27e7d3a: call   1eb3fb0 <GameCore::Player::Resources::GetExportedResourceAmounts(Types::Vector<int, Types::LinearAlloc::Default<1u, 0u> >&) const@plt>
    0x27e7d3f: mov    rdi,r14
    0x27e7d42: call   1f9f400 <GameCore::Player::Resources::GetCityResourceAllocation() const@plt>
    0x27e7d47: mov    rdi,rax
    0x27e7d4a: call   1e5e760 <Types::Vector<GameCore::Player::CityResource, Types::LinearAlloc::Default<1u, 0u> >::size() const@plt>
    0x27e7d4f: lea    r15,[rbx+0x30]
    0x27e7d53: mov    r12d,eax
    0x27e7d56: mov    rdi,r15
    0x27e7d59: mov    rsi,r12
    0x27e7d5c: call   1e6c910 <Types::Vector<GameCore::Player::CityResource, Types::LinearAlloc::Default<1u, 0u> >::resize(unsigned long)@plt>
    0x27e7d61: mov    rdi,r15
    0x27e7d64: call   1ec8bf0 <Types::Vector<GameCore::Player::CityResource, Types::LinearAlloc::Default<1u, 0u> >::data()@plt>
    0x27e7d69: mov    r15,rax
    0x27e7d6c: mov    rdi,r14
    0x27e7d6f: call   1f9f400 <GameCore::Player::Resources::GetCityResourceAllocation() const@plt>
    0x27e7d74: mov    rdi,rax
    0x27e7d77: call   1ef7b40 <Types::Vector<GameCore::Player::CityResource, Types::LinearAlloc::Default<1u, 0u> >::data() const@plt>
    0x27e7d7c: shl    r12,0x3
    0x27e7d80: mov    rdi,r15
    0x27e7d83: mov    rsi,rax
    0x27e7d86: mov    rdx,r12
    0x27e7d89: call   1e25e30 <memcpy@plt>
    0x27e7d8e: lea    rsi,[rbx+0x48]
    0x27e7d92: mov    rdi,r14
    0x27e7d95: call   1eb1c80 <GameCore::Player::Resources::GetReservedResourceAmounts(Types::Vector<int, Types::LinearAlloc::Default<1u, 0u> >&) const@plt>
    0x27e7d9a: lea    rsi,[rbx+0x60]
    0x27e7d9e: mov    rdi,r14
    0x27e7da1: call   1f99110 <GameCore::Player::Resources::GetAccumulatedResourcesPerTurn(Types::Vector<int, Types::LinearAlloc::Default<1u, 0u> >&) const@plt>
    0x27e7da6: lea    rsi,[rbx+0x78]
    0x27e7daa: mov    rdi,r14
    0x27e7dad: call   1f352c0 <GameCore::Player::Resources::GetCityStateResourcesPerTurn(Types::Vector<int, Types::LinearAlloc::Default<1u, 0u> >&) const@plt>
    0x27e7db2: lea    rsi,[rbx+0x90]
    0x27e7db9: mov    rdi,r14
    0x27e7dbc: call   1eb6990 <GameCore::Player::Resources::GetBonusResourcesPerTurn(Types::Vector<int, Types::LinearAlloc::Default<1u, 0u> >&) const@plt>
    0x27e7dc1: lea    rsi,[rbx+0xa8]
    0x27e7dc8: mov    rdi,r14
    0x27e7dcb: call   1f4cf70 <GameCore::Player::Resources::GetUnitResourceDemandsPerTurn(Types::Vector<int, Types::LinearAlloc::Default<1u, 0u> >&) const@plt>
    0x27e7dd0: lea    rsi,[rbx+0xc0]
    0x27e7dd7: mov    rdi,r14
    0x27e7dda: call   1ecff80 <GameCore::Player::Resources::GetPowerResourceDemandsPerTurn(Types::Vector<int, Types::LinearAlloc::Default<1u, 0u> >&) const@plt>
    0x27e7ddf: add    rbx,0xd8
    0x27e7de6: mov    rdi,r14
    0x27e7de9: mov    rsi,rbx
    0x27e7dec: add    rsp,0x8
    0x27e7df0: pop    rbx
    0x27e7df1: pop    r12
    0x27e7df3: pop    r14
    0x27e7df5: pop    r15
    0x27e7df7: jmp    1e64d60 <GameCore::Player::Resources::GetResourceStockpileCaps(Types::Vector<int, Types::LinearAlloc::Default<1u, 0u> >&) const@plt>
    */
    throw "TODO: reconstruct 0x27e7d20";
}
// XP2 pending 0x27e7cc0
void GameCore::Cache::Player::Resources::Check(const GameCore::Player::Resources * pkResources, const GameCore::Cache::Player::Resources::Values & kValues) {
    /* XP2 assembly
    0x27e7cc0: push   r14
    0x27e7cc2: push   rbx
    0x27e7cc3: sub    rsp,0xf8
    0x27e7cca: mov    rbx,rdi
    0x27e7ccd: lea    r14,[rsp+0x8]
    0x27e7cd2: mov    rdi,r14
    0x27e7cd5: call   1e24a20 <GameCore::Cache::Player::Resources::Values::Values()@plt>
    0x27e7cda: xor    edx,edx
    0x27e7cdc: mov    rdi,rbx
    0x27e7cdf: mov    rsi,r14
    0x27e7ce2: call   1e87460 <GameCore::Cache::Player::Resources::Fill(GameCore::Player::Resources const*, GameCore::Cache::Player::Resources::Values&, bool)@plt>
    0x27e7ce7: lea    rdi,[rsp+0x8]
    0x27e7cec: call   1e4bf50 <GameCore::Cache::Player::Resources::Values::~Values()@plt>
    0x27e7cf1: add    rsp,0xf8
    0x27e7cf8: pop    rbx
    0x27e7cf9: pop    r14
    0x27e7cfb: ret
    0x27e7cfc: mov    rbx,rax
    0x27e7cff: lea    rdi,[rsp+0x8]
    0x27e7d04: call   1e4bf50 <GameCore::Cache::Player::Resources::Values::~Values()@plt>
    0x27e7d09: mov    rdi,rbx
    0x27e7d0c: call   1f76d40 <_Unwind_Resume@plt>
    */
    throw "TODO: reconstruct 0x27e7cc0";
}
#endif // XP2 scaffold

#if 0 // XP2 scaffold
// GameCore::Cache::Player::Resources::Values
// XP2 pending 0x27e8280
GameCore::Cache::Player::Resources::Values::Values() {
    /* XP2 assembly
    0x27e8280: push   rbp
    0x27e8281: push   r15
    0x27e8283: push   r14
    0x27e8285: push   r13
    0x27e8287: push   r12
    0x27e8289: push   rbx
    0x27e828a: sub    rsp,0x28
    0x27e828e: mov    r13,rdi
    0x27e8291: call   1eba1b0 <Types::Vector<int, Types::LinearAlloc::Default<1u, 0u> >::Vector()@plt>
    0x27e8296: lea    r14,[r13+0x18]
    0x27e829a: mov    rdi,r14
    0x27e829d: call   1eba1b0 <Types::Vector<int, Types::LinearAlloc::Default<1u, 0u> >::Vector()@plt>
    0x27e82a2: lea    rbp,[r13+0x30]
    0x27e82a6: mov    rdi,rbp
    0x27e82a9: mov    QWORD PTR [rsp+0x20],r14
    0x27e82ae: call   1f5a030 <Types::Vector<GameCore::Player::CityResource, Types::LinearAlloc::Default<1u, 0u> >::Vector()@plt>
    0x27e82b3: lea    r15,[r13+0x48]
    0x27e82b7: mov    rdi,r15
    0x27e82ba: mov    QWORD PTR [rsp+0x18],rbp
    0x27e82bf: call   1eba1b0 <Types::Vector<int, Types::LinearAlloc::Default<1u, 0u> >::Vector()@plt>
    0x27e82c4: lea    rbx,[r13+0x60]
    0x27e82c8: mov    rdi,rbx
    0x27e82cb: mov    QWORD PTR [rsp+0x10],r15
    0x27e82d0: call   1eba1b0 <Types::Vector<int, Types::LinearAlloc::Default<1u, 0u> >::Vector()@plt>
    0x27e82d5: lea    rbp,[r13+0x78]
    0x27e82d9: mov    rdi,rbp
    0x27e82dc: mov    QWORD PTR [rsp+0x8],rbx
    0x27e82e1: call   1eba1b0 <Types::Vector<int, Types::LinearAlloc::Default<1u, 0u> >::Vector()@plt>
    0x27e82e6: lea    r14,[r13+0x90]
    0x27e82ed: mov    rdi,r14
    0x27e82f0: call   1eba1b0 <Types::Vector<int, Types::LinearAlloc::Default<1u, 0u> >::Vector()@plt>
    0x27e82f5: lea    r15,[r13+0xa8]
    0x27e82fc: mov    rdi,r15
    0x27e82ff: call   1eba1b0 <Types::Vector<int, Types::LinearAlloc::Default<1u, 0u> >::Vector()@plt>
    0x27e8304: lea    r12,[r13+0xc0]
    0x27e830b: mov    rdi,r12
    0x27e830e: call   1eba1b0 <Types::Vector<int, Types::LinearAlloc::Default<1u, 0u> >::Vector()@plt>
    0x27e8313: lea    rdi,[r13+0xd8]
    0x27e831a: call   1eba1b0 <Types::Vector<int, Types::LinearAlloc::Default<1u, 0u> >::Vector()@plt>
    0x27e831f: add    rsp,0x28
    0x27e8323: pop    rbx
    0x27e8324: pop    r12
    0x27e8326: pop    r13
    0x27e8328: pop    r14
    0x27e832a: pop    r15
    0x27e832c: pop    rbp
    0x27e832d: ret
    0x27e832e: mov    rbx,rax
    0x27e8331: mov    rdi,r12
    0x27e8334: call   1e34430 <Types::Vector<int, Types::LinearAlloc::Default<1u, 0u> >::~Vector()@plt>
    0x27e8339: jmp    27e833e
    0x27e833b: mov    rbx,rax
    0x27e833e: mov    rdi,r15
    0x27e8341: call   1e34430 <Types::Vector<int, Types::LinearAlloc::Default<1u, 0u> >::~Vector()@plt>
    0x27e8346: jmp    27e834b
    0x27e8348: mov    rbx,rax
    0x27e834b: mov    rdi,r14
    0x27e834e: call   1e34430 <Types::Vector<int, Types::LinearAlloc::Default<1u, 0u> >::~Vector()@plt>
    0x27e8353: jmp    27e8358
    0x27e8355: mov    rbx,rax
    0x27e8358: mov    rdi,rbp
    0x27e835b: call   1e34430 <Types::Vector<int, Types::LinearAlloc::Default<1u, 0u> >::~Vector()@plt>
    0x27e8360: jmp    27e8365
    0x27e8362: mov    rbx,rax
    0x27e8365: mov    rdi,QWORD PTR [rsp+0x8]
    0x27e836a: call   1e34430 <Types::Vector<int, Types::LinearAlloc::Default<1u, 0u> >::~Vector()@plt>
    0x27e836f: mov    rdi,QWORD PTR [rsp+0x10]
    0x27e8374: call   1e34430 <Types::Vector<int, Types::LinearAlloc::Default<1u, 0u> >::~Vector()@plt>
    0x27e8379: mov    rdi,QWORD PTR [rsp+0x18]
    0x27e837e: call   1e3fec0 <Types::Vector<GameCore::Player::CityResource, Types::LinearAlloc::Default<1u, 0u> >::~Vector()@plt>
    0x27e8383: mov    rdi,QWORD PTR [rsp+0x20]
    0x27e8388: call   1e34430 <Types::Vector<int, Types::LinearAlloc::Default<1u, 0u> >::~Vector()@plt>
    0x27e838d: mov    rdi,r13
    0x27e8390: call   1e34430 <Types::Vector<int, Types::LinearAlloc::Default<1u, 0u> >::~Vector()@plt>
    0x27e8395: mov    rdi,rbx
    0x27e8398: call   1f76d40 <_Unwind_Resume@plt>
    0x27e839d: mov    rbx,rax
    0x27e83a0: jmp    27e836f
    0x27e83a2: mov    rbx,rax
    0x27e83a5: jmp    27e8379
    0x27e83a7: mov    rbx,rax
    0x27e83aa: jmp    27e8383
    0x27e83ac: mov    rbx,rax
    0x27e83af: jmp    27e838d
    */
    throw "TODO: reconstruct 0x27e8280";
}
// XP2 pending 0x27e83c0
GameCore::Cache::Player::Resources::Values::~Values() {
    /* XP2 assembly
    0x27e83c0: push   rbx
    0x27e83c1: mov    rbx,rdi
    0x27e83c4: lea    rdi,[rbx+0xd8]
    0x27e83cb: call   1e34430 <Types::Vector<int, Types::LinearAlloc::Default<1u, 0u> >::~Vector()@plt>
    0x27e83d0: lea    rdi,[rbx+0xc0]
    0x27e83d7: call   1e34430 <Types::Vector<int, Types::LinearAlloc::Default<1u, 0u> >::~Vector()@plt>
    0x27e83dc: lea    rdi,[rbx+0xa8]
    0x27e83e3: call   1e34430 <Types::Vector<int, Types::LinearAlloc::Default<1u, 0u> >::~Vector()@plt>
    0x27e83e8: lea    rdi,[rbx+0x90]
    0x27e83ef: call   1e34430 <Types::Vector<int, Types::LinearAlloc::Default<1u, 0u> >::~Vector()@plt>
    0x27e83f4: lea    rdi,[rbx+0x78]
    0x27e83f8: call   1e34430 <Types::Vector<int, Types::LinearAlloc::Default<1u, 0u> >::~Vector()@plt>
    0x27e83fd: lea    rdi,[rbx+0x60]
    0x27e8401: call   1e34430 <Types::Vector<int, Types::LinearAlloc::Default<1u, 0u> >::~Vector()@plt>
    0x27e8406: lea    rdi,[rbx+0x48]
    0x27e840a: call   1e34430 <Types::Vector<int, Types::LinearAlloc::Default<1u, 0u> >::~Vector()@plt>
    0x27e840f: lea    rdi,[rbx+0x30]
    0x27e8413: call   1e3fec0 <Types::Vector<GameCore::Player::CityResource, Types::LinearAlloc::Default<1u, 0u> >::~Vector()@plt>
    0x27e8418: lea    rdi,[rbx+0x18]
    0x27e841c: call   1e34430 <Types::Vector<int, Types::LinearAlloc::Default<1u, 0u> >::~Vector()@plt>
    0x27e8421: mov    rdi,rbx
    0x27e8424: pop    rbx
    0x27e8425: jmp    1e34430 <Types::Vector<int, Types::LinearAlloc::Default<1u, 0u> >::~Vector()@plt>
    */
    throw "TODO: reconstruct 0x27e83c0";
}
#endif // XP2 scaffold
