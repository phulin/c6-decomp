#include "GameCore/Cache/Player/Resources.hpp"
#include "GameCore/Cache/PlayerResources/EventStream/Entry.hpp"

namespace GameCore::Cache::Player {

// Linux XP2 RVA 0x27e7be0
Resources::Resources(GameCore::Cache::Player::Instance* pkPlayer)
    : m_pkPlayer(pkPlayer) {}

// Linux XP2 RVA 0x27e7bf0
Resources::~Resources() = default;

// XP2 pending 0x27e7c00
void Resources::Initialize(const GameCore::Player::Resources * pkResources, bool bInitailizeChildObjects) {
    /* XP2 assembly
    0x27e7c00: xor    ecx,ecx
    0x27e7c02: jmp    1f32a80 <GameCore::Cache::Player::Resources::Update(GameCore::Player::Resources const*, bool, bool)@plt>
    */
    xp2::unimplemented(0x27e7c00);
}

// XP2 pending 0x27e7c10
void Resources::Update(const GameCore::Player::Resources * pkResources, bool bUpdateChildObjects, bool bSyncCheck) {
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
    xp2::unimplemented(0x27e7c10);
}

// XP2 pending 0x27e7c40
void Resources::Uninitialize() {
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
    xp2::unimplemented(0x27e7c40);
}

// XP2 pending 0x27e7cc0
void Resources::Check(const GameCore::Player::Resources * pkResources, const Resources::Values & kValues) {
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
    xp2::unimplemented(0x27e7cc0);
}

// XP2 pending 0x27e7d20
void Resources::Fill(const GameCore::Player::Resources * pkResources, Resources::Values & kValues, bool bUpdateChildObjects) {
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
    xp2::unimplemented(0x27e7d20);
}

// Linux XP2 RVA 0x27e7e00
void Resources::Update(const GameCore::Cache::PlayerResources::EventStream::Entry& kEventData, bool) {
    m_kValues = kEventData.m_kValues;
}

// XP2 pending 0x27e7ec0
int Resources::GetResourceAmount(GameCore::ResourceTypes resource) const {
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
    xp2::unimplemented(0x27e7ec0);
}

// XP2 pending 0x27e7ee0
bool Resources::HasResource(GameCore::ResourceTypes resource) const {
    /* XP2 assembly
    0x27e7ee0: push   rax
    0x27e7ee1: call   1ed1110 <GameCore::Cache::Player::Resources::GetResourceAmount(GameCore::ResourceTypes) const@plt>
    0x27e7ee6: test   eax,eax
    0x27e7ee8: setg   al
    0x27e7eeb: pop    rcx
    0x27e7eec: ret
    */
    xp2::unimplemented(0x27e7ee0);
}

// XP2 pending 0x27e7ef0
int Resources::GetReservedResourceAmount(GameCore::ResourceTypes resource) const {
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
    xp2::unimplemented(0x27e7ef0);
}

// XP2 pending 0x27e7f10
int Resources::GetResourceAccumulationPerTurn(GameCore::ResourceTypes resource) const {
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
    xp2::unimplemented(0x27e7f10);
}

// XP2 pending 0x27e7f30
int Resources::GetResourceImportPerTurn(GameCore::ResourceTypes resource) const {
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
    xp2::unimplemented(0x27e7f30);
}

// XP2 pending 0x27e7f50
int Resources::GetBonusResourcePerTurn(GameCore::ResourceTypes resource) const {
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
    xp2::unimplemented(0x27e7f50);
}

// XP2 pending 0x27e7f80
int Resources::GetUnitResourceDemandPerTurn(GameCore::ResourceTypes resource) const {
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
    xp2::unimplemented(0x27e7f80);
}

// XP2 pending 0x27e7fb0
int Resources::GetPowerResourceDemandPerTurn(GameCore::ResourceTypes resource) const {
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
    xp2::unimplemented(0x27e7fb0);
}

// XP2 pending 0x27e7ff0
int Resources::GetResourceStockpileCap(GameCore::ResourceTypes eResource) const {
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
    xp2::unimplemented(0x27e7ff0);
}

// XP2 pending 0x27e8020
int Resources::GetExportedResourceAmount(GameCore::ResourceTypes resource) const {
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
    xp2::unimplemented(0x27e8020);
}

// XP2 pending 0x27e8040
bool Resources::HasExportedResource(GameCore::ResourceTypes resource) const {
    /* XP2 assembly
    0x27e8040: push   rax
    0x27e8041: call   1f43000 <GameCore::Cache::Player::Resources::GetExportedResourceAmount(GameCore::ResourceTypes) const@plt>
    0x27e8046: test   eax,eax
    0x27e8048: setg   al
    0x27e804b: pop    rcx
    0x27e804c: ret
    */
    xp2::unimplemented(0x27e8040);
}

// Linux XP2 RVA 0x27e8050
void Resources::GetResourceAllocationCities(GameCore::ResourceTypes resource, ::Types::Vector<unsigned int, ::Types::LinearAlloc::Default<1, 0>>& cityIDs) const {
    cityIDs.clear();
    const auto& allocations = m_kValues.m_aCityResourceAllocation;
    for (unsigned int i = 0; i < allocations.size(); ++i) {
        const auto& allocation = allocations[i];
        if (allocation.m_eResource == resource) cityIDs.push_back(allocation.m_cityID);
    }
}

// Linux XP2 RVA 0x27e80c0
void Resources::GetCityResourceAllocations(unsigned int cityID, ::Types::Vector<GameCore::ResourceTypes, ::Types::LinearAlloc::Default<1, 0>>& resources) const {
    resources.clear();
    const auto& allocations = m_kValues.m_aCityResourceAllocation;
    for (unsigned int i = 0; i < allocations.size(); ++i) {
        const auto& allocation = allocations[i];
        if (allocation.m_cityID == cityID) resources.push_back(allocation.m_eResource);
    }
}

// XP2 pending 0x27e8130
bool Resources::IsResourceVisible(GameCore::ResourceTypes resource) const {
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
    xp2::unimplemented(0x27e8130);
}

// XP2 pending 0x27e8160
bool Resources::IsResourceBanned(GameCore::ResourceTypes resource) const {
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
    xp2::unimplemented(0x27e8160);
}

// XP2 pending 0x27e8190
bool Resources::IsResourceExtractableAt(const GameCore::Cache::Map::Plot::Instance * plot) const {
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
    xp2::unimplemented(0x27e8190);
}

// XP2 pending 0x27e8200
void Resources::GetResourcesExtractedByCity(unsigned int cityID, GameCore::Player::ResourceSourceArray & kList) {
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
    xp2::unimplemented(0x27e8200);
}

// XP2 pending 0x27e8240
void Resources::GetResourcesExtractedByCity(unsigned int cityID, GameCore::Player::ResourceSourceSummaryArray & kList) {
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
    xp2::unimplemented(0x27e8240);
}

// Linux XP2 RVA 0x27e8280
Resources::Values::Values() = default;

// Linux XP2 RVA 0x27e83c0
Resources::Values::~Values() = default;

} // namespace GameCore::Cache::Player
