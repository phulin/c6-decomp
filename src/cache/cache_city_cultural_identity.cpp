
#if 0 // XP2 scaffold
// GameCore::Cache::City::CulturalIdentity
// XP2 pending 0x271b240
GameCore::Cache::City::CulturalIdentity::~CulturalIdentity() {
    /* XP2 assembly
    0x271b240: add    rdi,0x8
    0x271b244: jmp    1e342c0 <GameCore::Cache::City::CulturalIdentity::Values::~Values()@plt>
    */
    throw "TODO: reconstruct 0x271b240";
}
// XP2 pending 0x27121b0
GameCore::Cache::City::CulturalIdentity::CulturalIdentity(GameCore::Cache::City::Instance * pkParent) {
    /* XP2 assembly
    0x27121b0: mov    QWORD PTR [rdi],rsi
    0x27121b3: add    rdi,0x8
    0x27121b7: jmp    1e32d00 <GameCore::Cache::City::CulturalIdentity::Values::Values()@plt>
    */
    throw "TODO: reconstruct 0x27121b0";
}
// XP2 pending 0x27121c0
void GameCore::Cache::City::CulturalIdentity::Initialize(const GameCore::City::CulturalIdentity * pkCulturalIdentity, bool bInitailizeChildObjects) {
    /* XP2 assembly
    0x27121c0: lea    rax,[rdi+0x8]
    0x27121c4: mov    rdi,rsi
    0x27121c7: mov    rsi,rax
    0x27121ca: jmp    1faf6d0 <GameCore::Cache::City::CulturalIdentity::Fill(GameCore::City::CulturalIdentity const*, GameCore::Cache::City::CulturalIdentity::Values&)@plt>
    */
    throw "TODO: reconstruct 0x27121c0";
}
// XP2 pending 0x2712940
void GameCore::Cache::City::CulturalIdentity::Update(const GameCore::City::CulturalIdentity * pkCulturalIdentity, bool bUpdateChildObjects, bool bSyncCheck) {
    /* XP2 assembly
    0x2712940: push   r14
    0x2712942: push   rbx
    0x2712943: push   rax
    0x2712944: mov    r14,rsi
    0x2712947: mov    rbx,rdi
    0x271294a: test   ecx,ecx
    0x271294c: je     2712956
    0x271294e: mov    rdi,r14
    0x2712951: call   1ee6900 <GameCore::Cache::City::CulturalIdentity::Check(GameCore::City::CulturalIdentity const*, GameCore::Cache::City::CulturalIdentity::Values const&)@plt>
    0x2712956: add    rbx,0x8
    0x271295a: mov    rdi,r14
    0x271295d: mov    rsi,rbx
    0x2712960: add    rsp,0x8
    0x2712964: pop    rbx
    0x2712965: pop    r14
    0x2712967: jmp    1faf6d0 <GameCore::Cache::City::CulturalIdentity::Fill(GameCore::City::CulturalIdentity const*, GameCore::Cache::City::CulturalIdentity::Values&)@plt>
    */
    throw "TODO: reconstruct 0x2712940";
}
// XP2 pending 0x27129c0
void GameCore::Cache::City::CulturalIdentity::Update(const GameCore::Cache::City::EventStream::Entry & kEventData) {
    /* XP2 assembly
    0x27129c0: push   rax
    0x27129c1: cmp    DWORD PTR [rsi+0x2a0],0x3
    0x27129c8: jne    27129da
    0x27129ca: add    rsi,0x2a8
    0x27129d1: add    rdi,0x8
    0x27129d5: call   1e5d080 <GameCore::Cache::City::CulturalIdentity::Values::operator=(GameCore::Cache::City::CulturalIdentity::Values const&)@plt>
    0x27129da: pop    rax
    0x27129db: ret
    */
    throw "TODO: reconstruct 0x27129c0";
}
// XP2 pending 0x27129e0
GameCore::Cache::City::Instance * GameCore::Cache::City::CulturalIdentity::GetCity() const {
    /* XP2 assembly
    0x27129e0: mov    rax,QWORD PTR [rdi]
    0x27129e3: ret
    */
    throw "TODO: reconstruct 0x27129e0";
}
// XP2 pending 0x27798f0
GameCore::FixedPoint GameCore::Cache::City::CulturalIdentity::GetLoyalty() const {
    /* XP2 assembly
    0x27798f0: push   rbx
    0x27798f1: mov    rbx,rdi
    0x27798f4: add    rsi,0x8
    0x27798f8: call   1e43290 <FixedPointT<8u>::FixedPointT(FixedPointT<8u> const&)@plt>
    0x27798fd: mov    rax,rbx
    0x2779900: pop    rbx
    0x2779901: ret
    */
    throw "TODO: reconstruct 0x27798f0";
}
// XP2 pending 0x2779850
GameCore::FixedPoint GameCore::Cache::City::CulturalIdentity::GetMaxLoyalty() const {
    /* XP2 assembly
    0x2779850: push   rbx
    0x2779851: mov    rbx,rdi
    0x2779854: add    rsi,0xc
    0x2779858: call   1e43290 <FixedPointT<8u>::FixedPointT(FixedPointT<8u> const&)@plt>
    0x277985d: mov    rax,rbx
    0x2779860: pop    rbx
    0x2779861: ret
    */
    throw "TODO: reconstruct 0x2779850";
}
// XP2 pending 0x2779930
GameCore::FixedPoint GameCore::Cache::City::CulturalIdentity::GetLoyaltyPerTurn() const {
    /* XP2 assembly
    0x2779930: push   rbx
    0x2779931: mov    rbx,rdi
    0x2779934: add    rsi,0x10
    0x2779938: call   1e43290 <FixedPointT<8u>::FixedPointT(FixedPointT<8u> const&)@plt>
    0x277993d: mov    rax,rbx
    0x2779940: pop    rbx
    0x2779941: ret
    */
    throw "TODO: reconstruct 0x2779930";
}
// XP2 pending 0x2779570
GameCore::FixedPoint GameCore::Cache::City::CulturalIdentity::GetLoyaltyPerTurnFromIdentityPressureRatio() const {
    /* XP2 assembly
    0x2779570: push   rbx
    0x2779571: mov    rbx,rdi
    0x2779574: add    rsi,0x14
    0x2779578: call   1e43290 <FixedPointT<8u>::FixedPointT(FixedPointT<8u> const&)@plt>
    0x277957d: mov    rax,rbx
    0x2779580: pop    rbx
    0x2779581: ret
    */
    throw "TODO: reconstruct 0x2779570";
}
// XP2 pending 0x27795b0
GameCore::FixedPoint GameCore::Cache::City::CulturalIdentity::GetIdentityPerTurnFromOwnership() const {
    /* XP2 assembly
    0x27795b0: push   rbx
    0x27795b1: mov    rbx,rdi
    0x27795b4: add    rsi,0x98
    0x27795bb: call   1e43290 <FixedPointT<8u>::FixedPointT(FixedPointT<8u> const&)@plt>
    0x27795c0: mov    rax,rbx
    0x27795c3: pop    rbx
    0x27795c4: ret
    */
    throw "TODO: reconstruct 0x27795b0";
}
// XP2 pending 0x27795f0
GameCore::FixedPoint GameCore::Cache::City::CulturalIdentity::GetIdentityPerTurnFromMartialLaw() const {
    /* XP2 assembly
    0x27795f0: push   rbx
    0x27795f1: mov    rbx,rdi
    0x27795f4: add    rsi,0x9c
    0x27795fb: call   1e43290 <FixedPointT<8u>::FixedPointT(FixedPointT<8u> const&)@plt>
    0x2779600: mov    rax,rbx
    0x2779603: pop    rbx
    0x2779604: ret
    */
    throw "TODO: reconstruct 0x27795f0";
}
// XP2 pending 0x27795d0
GameCore::FixedPoint GameCore::Cache::City::CulturalIdentity::GetIdentityPerTurnFromOccupation() const {
    /* XP2 assembly
    0x27795d0: push   rbx
    0x27795d1: mov    rbx,rdi
    0x27795d4: add    rsi,0xa0
    0x27795db: call   1e43290 <FixedPointT<8u>::FixedPointT(FixedPointT<8u> const&)@plt>
    0x27795e0: mov    rax,rbx
    0x27795e3: pop    rbx
    0x27795e4: ret
    */
    throw "TODO: reconstruct 0x27795d0";
}
// XP2 pending 0x2779650
GameCore::FixedPoint GameCore::Cache::City::CulturalIdentity::GetIdentityPerTurnFromStarvation() const {
    /* XP2 assembly
    0x2779650: push   rbx
    0x2779651: mov    rbx,rdi
    0x2779654: add    rsi,0xa4
    0x277965b: call   1e43290 <FixedPointT<8u>::FixedPointT(FixedPointT<8u> const&)@plt>
    0x2779660: mov    rax,rbx
    0x2779663: pop    rbx
    0x2779664: ret
    */
    throw "TODO: reconstruct 0x2779650";
}
// XP2 pending 0x2779670
GameCore::FixedPoint GameCore::Cache::City::CulturalIdentity::GetIdentityPerTurnFromTradeRoutes() const {
    /* XP2 assembly
    0x2779670: push   rbx
    0x2779671: mov    rbx,rdi
    0x2779674: add    rsi,0xa8
    0x277967b: call   1e43290 <FixedPointT<8u>::FixedPointT(FixedPointT<8u> const&)@plt>
    0x2779680: mov    rax,rbx
    0x2779683: pop    rbx
    0x2779684: ret
    */
    throw "TODO: reconstruct 0x2779670";
}
// XP2 pending 0x2779590
GameCore::FixedPoint GameCore::Cache::City::CulturalIdentity::GetIdentityPerTurnFromGovernor() const {
    /* XP2 assembly
    0x2779590: push   rbx
    0x2779591: mov    rbx,rdi
    0x2779594: add    rsi,0xac
    0x277959b: call   1e43290 <FixedPointT<8u>::FixedPointT(FixedPointT<8u> const&)@plt>
    0x27795a0: mov    rax,rbx
    0x27795a3: pop    rbx
    0x27795a4: ret
    */
    throw "TODO: reconstruct 0x2779590";
}
// XP2 pending 0x2779610
GameCore::FixedPoint GameCore::Cache::City::CulturalIdentity::GetIdentityPerTurnFromHappiness() const {
    /* XP2 assembly
    0x2779610: push   rbx
    0x2779611: mov    rbx,rdi
    0x2779614: add    rsi,0xb0
    0x277961b: call   1e43290 <FixedPointT<8u>::FixedPointT(FixedPointT<8u> const&)@plt>
    0x2779620: mov    rax,rbx
    0x2779623: pop    rbx
    0x2779624: ret
    */
    throw "TODO: reconstruct 0x2779610";
}
// XP2 pending 0x2779630
GameCore::FixedPoint GameCore::Cache::City::CulturalIdentity::GetIdentityPerTurnFromReligion() const {
    /* XP2 assembly
    0x2779630: push   rbx
    0x2779631: mov    rbx,rdi
    0x2779634: add    rsi,0xb4
    0x277963b: call   1e43290 <FixedPointT<8u>::FixedPointT(FixedPointT<8u> const&)@plt>
    0x2779640: mov    rax,rbx
    0x2779643: pop    rbx
    0x2779644: ret
    */
    throw "TODO: reconstruct 0x2779630";
}
// XP2 pending 0x2779690
GameCore::FixedPoint GameCore::Cache::City::CulturalIdentity::GetIdentityPerTurnFromInfluenceTokens() const {
    /* XP2 assembly
    0x2779690: push   rbx
    0x2779691: mov    rbx,rdi
    0x2779694: add    rsi,0xb8
    0x277969b: call   1e43290 <FixedPointT<8u>::FixedPointT(FixedPointT<8u> const&)@plt>
    0x27796a0: mov    rax,rbx
    0x27796a3: pop    rbx
    0x27796a4: ret
    */
    throw "TODO: reconstruct 0x2779690";
}
// XP2 pending 0x27796b0
GameCore::FixedPoint GameCore::Cache::City::CulturalIdentity::GetIdentityPerTurnFromModifiers() const {
    /* XP2 assembly
    0x27796b0: push   rbx
    0x27796b1: mov    rbx,rdi
    0x27796b4: add    rsi,0xbc
    0x27796bb: call   1e43290 <FixedPointT<8u>::FixedPointT(FixedPointT<8u> const&)@plt>
    0x27796c0: mov    rax,rbx
    0x27796c3: pop    rbx
    0x27796c4: ret
    */
    throw "TODO: reconstruct 0x27796b0";
}
// XP2 pending 0x27796e0
GameCore::FixedPoint GameCore::Cache::City::CulturalIdentity::GetIdentityPerTurnFromOriginalOwnership() const {
    /* XP2 assembly
    0x27796e0: push   rbx
    0x27796e1: mov    rbx,rdi
    0x27796e4: add    rsi,0xc0
    0x27796eb: call   1e43290 <FixedPointT<8u>::FixedPointT(FixedPointT<8u> const&)@plt>
    0x27796f0: mov    rax,rbx
    0x27796f3: pop    rbx
    0x27796f4: ret
    */
    throw "TODO: reconstruct 0x27796e0";
}
// XP2 pending 0x2779700
GameCore::FixedPoint GameCore::Cache::City::CulturalIdentity::GetIdentityPerTurnFromOwnershipBeforeOccupation() const {
    /* XP2 assembly
    0x2779700: push   rbx
    0x2779701: mov    rbx,rdi
    0x2779704: add    rsi,0xc4
    0x277970b: call   1e43290 <FixedPointT<8u>::FixedPointT(FixedPointT<8u> const&)@plt>
    0x2779710: mov    rax,rbx
    0x2779713: pop    rbx
    0x2779714: ret
    */
    throw "TODO: reconstruct 0x2779700";
}
// XP2 pending 0x2779720
GameCore::FixedPoint GameCore::Cache::City::CulturalIdentity::GetIdentityPerTurnFromFreeCities() const {
    /* XP2 assembly
    0x2779720: push   rbx
    0x2779721: mov    rbx,rdi
    0x2779724: add    rsi,0xc8
    0x277972b: call   1e43290 <FixedPointT<8u>::FixedPointT(FixedPointT<8u> const&)@plt>
    0x2779730: mov    rax,rbx
    0x2779733: pop    rbx
    0x2779734: ret
    */
    throw "TODO: reconstruct 0x2779720";
}
// XP2 pending 0x2779740
GameCore::FixedPoint GameCore::Cache::City::CulturalIdentity::GetIdentityPerTurnFromCityStates() const {
    /* XP2 assembly
    0x2779740: push   rbx
    0x2779741: mov    rbx,rdi
    0x2779744: add    rsi,0xcc
    0x277974b: call   1e43290 <FixedPointT<8u>::FixedPointT(FixedPointT<8u> const&)@plt>
    0x2779750: mov    rax,rbx
    0x2779753: pop    rbx
    0x2779754: ret
    */
    throw "TODO: reconstruct 0x2779740";
}
// XP2 pending 0x27129f0
GameCore::FixedPoint GameCore::Cache::City::CulturalIdentity::GetIdentityPerTurnFromNearbyOwnedCities() const {
    /* XP2 assembly
    0x27129f0: push   rbx
    0x27129f1: mov    rbx,rdi
    0x27129f4: xor    esi,esi
    0x27129f6: call   1f567e0 <FixedPointT<8u>::FixedPointT(int)@plt>
    0x27129fb: mov    rax,rbx
    0x27129fe: pop    rbx
    0x27129ff: ret
    */
    throw "TODO: reconstruct 0x27129f0";
}
// XP2 pending 0x2712a00
GameCore::FixedPoint GameCore::Cache::City::CulturalIdentity::GetIdentityPerTurnFromNearbyForeignCities() const {
    /* XP2 assembly
    0x2712a00: push   rbx
    0x2712a01: mov    rbx,rdi
    0x2712a04: xor    esi,esi
    0x2712a06: call   1f567e0 <FixedPointT<8u>::FixedPointT(int)@plt>
    0x2712a0b: mov    rax,rbx
    0x2712a0e: pop    rbx
    0x2712a0f: ret
    */
    throw "TODO: reconstruct 0x2712a00";
}
// XP2 pending 0x2712a10
GameCore::FixedPoint GameCore::Cache::City::CulturalIdentity::GetIdentityPerTurnFromNearbyOwnedGovernors() const {
    /* XP2 assembly
    0x2712a10: push   rbp
    0x2712a11: push   r15
    0x2712a13: push   r14
    0x2712a15: push   r12
    0x2712a17: push   rbx
    0x2712a18: mov    r15,rsi
    0x2712a1b: mov    r14,rdi
    0x2712a1e: xor    esi,esi
    0x2712a20: call   1f567e0 <FixedPointT<8u>::FixedPointT(int)@plt>
    0x2712a25: lea    r12,[r15+0x58]
    0x2712a29: mov    rdi,r12
    0x2712a2c: call   1f1b1e0 <eastl::vector<GameCore::CityCulturalIdentity::Reflection::GovernorIdentityPressure, eastl::allocator>::begin() const@plt>
    0x2712a31: mov    rbx,rax
    0x2712a34: mov    rdi,r12
    0x2712a37: call   1e8ef80 <eastl::vector<GameCore::CityCulturalIdentity::Reflection::GovernorIdentityPressure, eastl::allocator>::end() const@plt>
    0x2712a3c: mov    r12,rax
    0x2712a3f: cmp    rbx,r12
    0x2712a42: je     2712a7c
    0x2712a44: sub    r12,rbx
    0x2712a47: add    rbx,0xc
    0x2712a4b: nop    DWORD PTR [rax+rax*1+0x0]
    0x2712a50: mov    ebp,DWORD PTR [rbx-0x4]
    0x2712a53: mov    rdi,r15
    0x2712a56: call   1eff930 <GameCore::Cache::City::CulturalIdentity::GetCity() const@plt>
    0x2712a5b: mov    rdi,rax
    0x2712a5e: call   1fb9558 <GameCore::Cache::City::Instance::GetOwner() const@plt>
    0x2712a63: cmp    ebp,eax
    0x2712a65: jne    2712a72
    0x2712a67: mov    rdi,r14
    0x2712a6a: mov    rsi,rbx
    0x2712a6d: call   1e95d70 <FixedPointT<8u>::operator+=(FixedPointT<8u> const&)@plt>
    0x2712a72: add    rbx,0x10
    0x2712a76: add    r12,0xfffffffffffffff0
    0x2712a7a: jne    2712a50
    0x2712a7c: mov    rax,r14
    0x2712a7f: pop    rbx
    0x2712a80: pop    r12
    0x2712a82: pop    r14
    0x2712a84: pop    r15
    0x2712a86: pop    rbp
    0x2712a87: ret
    */
    throw "TODO: reconstruct 0x2712a10";
}
// XP2 pending 0x2712b90
GameCore::FixedPoint GameCore::Cache::City::CulturalIdentity::GetIdentityPerTurnFromNearbyOwnedGreatWorks() const {
    /* XP2 assembly
    0x2712b90: push   rbp
    0x2712b91: push   r15
    0x2712b93: push   r14
    0x2712b95: push   r12
    0x2712b97: push   rbx
    0x2712b98: mov    r15,rsi
    0x2712b9b: mov    r14,rdi
    0x2712b9e: xor    esi,esi
    0x2712ba0: call   1f567e0 <FixedPointT<8u>::FixedPointT(int)@plt>
    0x2712ba5: lea    r12,[r15+0x78]
    0x2712ba9: mov    rdi,r12
    0x2712bac: call   1e71620 <eastl::vector<GameCore::CityCulturalIdentity::Reflection::GreatWorkIdentityPressure, eastl::allocator>::begin() const@plt>
    0x2712bb1: mov    rbx,rax
    0x2712bb4: mov    rdi,r12
    0x2712bb7: call   1e416b0 <eastl::vector<GameCore::CityCulturalIdentity::Reflection::GreatWorkIdentityPressure, eastl::allocator>::end() const@plt>
    0x2712bbc: mov    r12,rax
    0x2712bbf: cmp    rbx,r12
    0x2712bc2: je     2712bfc
    0x2712bc4: sub    r12,rbx
    0x2712bc7: add    rbx,0xc
    0x2712bcb: nop    DWORD PTR [rax+rax*1+0x0]
    0x2712bd0: mov    ebp,DWORD PTR [rbx-0x4]
    0x2712bd3: mov    rdi,r15
    0x2712bd6: call   1eff930 <GameCore::Cache::City::CulturalIdentity::GetCity() const@plt>
    0x2712bdb: mov    rdi,rax
    0x2712bde: call   1fb9558 <GameCore::Cache::City::Instance::GetOwner() const@plt>
    0x2712be3: cmp    ebp,eax
    0x2712be5: jne    2712bf2
    0x2712be7: mov    rdi,r14
    0x2712bea: mov    rsi,rbx
    0x2712bed: call   1e95d70 <FixedPointT<8u>::operator+=(FixedPointT<8u> const&)@plt>
    0x2712bf2: add    rbx,0x10
    0x2712bf6: add    r12,0xfffffffffffffff0
    0x2712bfa: jne    2712bd0
    0x2712bfc: mov    rax,r14
    0x2712bff: pop    rbx
    0x2712c00: pop    r12
    0x2712c02: pop    r14
    0x2712c04: pop    r15
    0x2712c06: pop    rbp
    0x2712c07: ret
    */
    throw "TODO: reconstruct 0x2712b90";
}
// XP2 pending 0x2712a90
GameCore::FixedPoint GameCore::Cache::City::CulturalIdentity::GetIdentityPerTurnFromNearbyForeignGovernors() const {
    /* XP2 assembly
    0x2712a90: push   rbp
    0x2712a91: push   r15
    0x2712a93: push   r14
    0x2712a95: push   r12
    0x2712a97: push   rbx
    0x2712a98: mov    r15,rsi
    0x2712a9b: mov    r14,rdi
    0x2712a9e: xor    esi,esi
    0x2712aa0: call   1f567e0 <FixedPointT<8u>::FixedPointT(int)@plt>
    0x2712aa5: lea    r12,[r15+0x58]
    0x2712aa9: mov    rdi,r12
    0x2712aac: call   1f1b1e0 <eastl::vector<GameCore::CityCulturalIdentity::Reflection::GovernorIdentityPressure, eastl::allocator>::begin() const@plt>
    0x2712ab1: mov    rbx,rax
    0x2712ab4: mov    rdi,r12
    0x2712ab7: call   1e8ef80 <eastl::vector<GameCore::CityCulturalIdentity::Reflection::GovernorIdentityPressure, eastl::allocator>::end() const@plt>
    0x2712abc: mov    r12,rax
    0x2712abf: cmp    rbx,r12
    0x2712ac2: je     2712afc
    0x2712ac4: sub    r12,rbx
    0x2712ac7: add    rbx,0xc
    0x2712acb: nop    DWORD PTR [rax+rax*1+0x0]
    0x2712ad0: mov    ebp,DWORD PTR [rbx-0x4]
    0x2712ad3: mov    rdi,r15
    0x2712ad6: call   1eff930 <GameCore::Cache::City::CulturalIdentity::GetCity() const@plt>
    0x2712adb: mov    rdi,rax
    0x2712ade: call   1fb9558 <GameCore::Cache::City::Instance::GetOwner() const@plt>
    0x2712ae3: cmp    ebp,eax
    0x2712ae5: je     2712af2
    0x2712ae7: mov    rdi,r14
    0x2712aea: mov    rsi,rbx
    0x2712aed: call   1e95d70 <FixedPointT<8u>::operator+=(FixedPointT<8u> const&)@plt>
    0x2712af2: add    rbx,0x10
    0x2712af6: add    r12,0xfffffffffffffff0
    0x2712afa: jne    2712ad0
    0x2712afc: mov    rax,r14
    0x2712aff: pop    rbx
    0x2712b00: pop    r12
    0x2712b02: pop    r14
    0x2712b04: pop    r15
    0x2712b06: pop    rbp
    0x2712b07: ret
    */
    throw "TODO: reconstruct 0x2712a90";
}
// XP2 pending 0x2712b10
GameCore::FixedPoint GameCore::Cache::City::CulturalIdentity::GetIdentityPerTurnFromNearbyForeignGreatWorks() const {
    /* XP2 assembly
    0x2712b10: push   rbp
    0x2712b11: push   r15
    0x2712b13: push   r14
    0x2712b15: push   r12
    0x2712b17: push   rbx
    0x2712b18: mov    r15,rsi
    0x2712b1b: mov    r14,rdi
    0x2712b1e: xor    esi,esi
    0x2712b20: call   1f567e0 <FixedPointT<8u>::FixedPointT(int)@plt>
    0x2712b25: lea    r12,[r15+0x78]
    0x2712b29: mov    rdi,r12
    0x2712b2c: call   1e71620 <eastl::vector<GameCore::CityCulturalIdentity::Reflection::GreatWorkIdentityPressure, eastl::allocator>::begin() const@plt>
    0x2712b31: mov    rbx,rax
    0x2712b34: mov    rdi,r12
    0x2712b37: call   1e416b0 <eastl::vector<GameCore::CityCulturalIdentity::Reflection::GreatWorkIdentityPressure, eastl::allocator>::end() const@plt>
    0x2712b3c: mov    r12,rax
    0x2712b3f: cmp    rbx,r12
    0x2712b42: je     2712b7c
    0x2712b44: sub    r12,rbx
    0x2712b47: add    rbx,0xc
    0x2712b4b: nop    DWORD PTR [rax+rax*1+0x0]
    0x2712b50: mov    ebp,DWORD PTR [rbx-0x4]
    0x2712b53: mov    rdi,r15
    0x2712b56: call   1eff930 <GameCore::Cache::City::CulturalIdentity::GetCity() const@plt>
    0x2712b5b: mov    rdi,rax
    0x2712b5e: call   1fb9558 <GameCore::Cache::City::Instance::GetOwner() const@plt>
    0x2712b63: cmp    ebp,eax
    0x2712b65: je     2712b72
    0x2712b67: mov    rdi,r14
    0x2712b6a: mov    rsi,rbx
    0x2712b6d: call   1e95d70 <FixedPointT<8u>::operator+=(FixedPointT<8u> const&)@plt>
    0x2712b72: add    rbx,0x10
    0x2712b76: add    r12,0xfffffffffffffff0
    0x2712b7a: jne    2712b50
    0x2712b7c: mov    rax,r14
    0x2712b7f: pop    rbx
    0x2712b80: pop    r12
    0x2712b82: pop    r14
    0x2712b84: pop    r15
    0x2712b86: pop    rbp
    0x2712b87: ret
    */
    throw "TODO: reconstruct 0x2712b10";
}
// XP2 pending 0x2712c10
const GameCore::Cache::City::CulturalIdentity::CityIdentityPressureList & GameCore::Cache::City::CulturalIdentity::GetCityIdentityPressures() const {
    /* XP2 assembly
    0x2712c10: lea    rax,[rdi+0x38]
    0x2712c14: ret
    */
    throw "TODO: reconstruct 0x2712c10";
}
// XP2 pending 0x2712c20
const GameCore::Cache::City::CulturalIdentity::GovernorIdentityPressureList & GameCore::Cache::City::CulturalIdentity::GetGovernorIdentityPressures() const {
    /* XP2 assembly
    0x2712c20: lea    rax,[rdi+0x58]
    0x2712c24: ret
    */
    throw "TODO: reconstruct 0x2712c20";
}
// XP2 pending 0x2712c30
const GameCore::Cache::City::CulturalIdentity::GreatWorkIdentityPressureList & GameCore::Cache::City::CulturalIdentity::GetGreatWorkIdentityPressures() const {
    /* XP2 assembly
    0x2712c30: lea    rax,[rdi+0x78]
    0x2712c34: ret
    */
    throw "TODO: reconstruct 0x2712c30";
}
// XP2 pending 0x2712c40
const GameCore::Cache::City::CulturalIdentity::PlayerIdentityPresenceList & GameCore::Cache::City::CulturalIdentity::GetPlayerIdentitiesInCity() const {
    /* XP2 assembly
    0x2712c40: lea    rax,[rdi+0x18]
    0x2712c44: ret
    */
    throw "TODO: reconstruct 0x2712c40";
}
// XP2 pending 0x27799a0
GameCore::PlayerTypes GameCore::Cache::City::CulturalIdentity::GetPotentialTransferPlayer() const {
    /* XP2 assembly
    0x27799a0: mov    eax,DWORD PTR [rdi+0xd0]
    0x27799a6: ret
    */
    throw "TODO: reconstruct 0x27799a0";
}
// XP2 pending 0x2779510
const GameCore::IdentityConversionOutcome GameCore::Cache::City::CulturalIdentity::GetConversionOutcome() const {
    /* XP2 assembly
    0x2779510: mov    eax,DWORD PTR [rdi+0xd8]
    0x2779516: ret
    */
    throw "TODO: reconstruct 0x2779510";
}
// XP2 pending 0x2779a60
const int GameCore::Cache::City::CulturalIdentity::GetTurnsToConversion() const {
    /* XP2 assembly
    0x2779a60: mov    eax,DWORD PTR [rdi+0xdc]
    0x2779a66: ret
    */
    throw "TODO: reconstruct 0x2779a60";
}
// XP2 pending 0x2779840
bool GameCore::Cache::City::CulturalIdentity::IsAlwaysFullyLoyal() const {
    /* XP2 assembly
    0x2779840: mov    al,BYTE PTR [rdi+0xe0]
    0x2779846: ret
    */
    throw "TODO: reconstruct 0x2779840";
}
// XP2 pending 0x2779b20
GameCore::LoyaltyLevels GameCore::Cache::City::CulturalIdentity::GetLoyaltyLevel() const {
    /* XP2 assembly
    0x2779b20: mov    eax,DWORD PTR [rdi+0xe4]
    0x2779b26: ret
    */
    throw "TODO: reconstruct 0x2779b20";
}
// XP2 pending 0x27121d0
void GameCore::Cache::City::CulturalIdentity::Fill(const GameCore::City::CulturalIdentity * pkCulturalIdentity, GameCore::Cache::City::CulturalIdentity::Values & kValues) {
    /* XP2 assembly
    0x27121d0: push   rbp
    0x27121d1: push   r15
    0x27121d3: push   r14
    0x27121d5: push   r13
    0x27121d7: push   r12
    0x27121d9: push   rbx
    0x27121da: sub    rsp,0xb8
    0x27121e1: mov    rbp,rsi
    0x27121e4: mov    r13,rdi
    0x27121e7: lea    rbx,[rsp+0x40]
    0x27121ec: mov    rdi,rbx
    0x27121ef: mov    rsi,r13
    0x27121f2: call   1ec7fe0 <GameCore::City::CulturalIdentity::GetLoyalty() const@plt>
    0x27121f7: mov    rdi,rbp
    0x27121fa: mov    rsi,rbx
    0x27121fd: call   1e2efc0 <FixedPointT<8u>::operator=(FixedPointT<8u> const&)@plt>
    0x2712202: call   1ebacf0 <GameCore::Context::Globals::GetParameters()@plt>
    0x2712207: mov    rdi,rax
    0x271220a: call   1f40f90 <GameCore::Game::GlobalParameters::LOYALTY_MAXIMUM() const@plt>
    0x271220f: lea    rdi,[rbp+0x4]
    0x2712213: mov    esi,eax
    0x2712215: call   1f3afa0 <FixedPointT<8u>::operator=(int)@plt>
    0x271221a: mov    rdi,r13
    0x271221d: call   1ee1b60 <GameCore::City::CulturalIdentity::IsAlwaysFullyLoyal() const@plt>
    0x2712222: lea    rdi,[rsp+0x40]
    0x2712227: test   al,al
    0x2712229: je     2712234
    0x271222b: xor    esi,esi
    0x271222d: call   1f567e0 <FixedPointT<8u>::FixedPointT(int)@plt>
    0x2712232: jmp    271223c
    0x2712234: mov    rsi,r13
    0x2712237: call   1f21e30 <GameCore::City::CulturalIdentity::CalculateLoyaltyPerTurn() const@plt>
    0x271223c: lea    rdi,[rbp+0x8]
    0x2712240: lea    rsi,[rsp+0x40]
    0x2712245: call   1e2efc0 <FixedPointT<8u>::operator=(FixedPointT<8u> const&)@plt>
    0x271224a: mov    QWORD PTR [rsp+0x18],rbp
    0x271224f: lea    r14,[rbp+0x10]
    0x2712253: mov    rdi,r14
    0x2712256: call   1f8f0f0 <eastl::vector<GameCore::CityCulturalIdentity::Reflection::PlayerIdentityPresence, eastl::allocator>::clear()@plt>
    0x271225b: lea    rbp,[r13+0xe0]
    0x2712262: mov    rdi,rbp
    0x2712265: call   1f0ee70 <eastl::vector<GameCore::City::PlayerIdentityPresence, eastl::allocator>::begin() const@plt>
    0x271226a: mov    rbx,rax
    0x271226d: mov    rdi,rbp
    0x2712270: call   1f00140 <eastl::vector<GameCore::City::PlayerIdentityPresence, eastl::allocator>::end() const@plt>
    0x2712275: cmp    rbx,rax
    0x2712278: je     27122e2
    0x271227a: lea    r12,[rsp+0x40]
    0x271227f: lea    r15,[rsp+0x20]
    0x2712284: data16 data16 cs nop WORD PTR [rax+rax*1+0x0]
    0x2712290: mov    rdi,r12
    0x2712293: call   1e6fb00 <GameCore::CityCulturalIdentity::Reflection::PlayerIdentityPresence::PlayerIdentityPresence()@plt>
    0x2712298: mov    eax,DWORD PTR [rbx]
    0x271229a: mov    DWORD PTR [rsp+0x40],eax
    0x271229e: lea    rsi,[rbx+0x4]
    0x27122a2: lea    rdi,[rsp+0x44]
    0x27122a7: call   1e2efc0 <FixedPointT<8u>::operator=(FixedPointT<8u> const&)@plt>
    0x27122ac: mov    edx,DWORD PTR [rbx]
    0x27122ae: mov    rdi,r15
    0x27122b1: mov    rsi,r13
    0x27122b4: call   1f007e0 <GameCore::City::CulturalIdentity::CalculateIdentityPerTurn(GameCore::PlayerTypes) const@plt>
    0x27122b9: lea    rdi,[rsp+0x48]
    0x27122be: mov    rsi,r15
    0x27122c1: call   1e2efc0 <FixedPointT<8u>::operator=(FixedPointT<8u> const&)@plt>
    0x27122c6: mov    rdi,r14
    0x27122c9: mov    rsi,r12
    0x27122cc: call   1ebe2d0 <eastl::vector<GameCore::CityCulturalIdentity::Reflection::PlayerIdentityPresence, eastl::allocator>::push_back(GameCore::CityCulturalIdentity::Reflection::PlayerIdentityPresence const&)@plt>
    0x27122d1: mov    rdi,rbp
    0x27122d4: call   1f00140 <eastl::vector<GameCore::City::PlayerIdentityPresence, eastl::allocator>::end() const@plt>
    0x27122d9: add    rbx,0xc
    0x27122dd: cmp    rbx,rax
    0x27122e0: jne    2712290
    0x27122e2: mov    r12,QWORD PTR [rsp+0x18]
    0x27122e7: lea    r15,[r12+0x30]
    0x27122ec: mov    rdi,r15
    0x27122ef: call   1f26b70 <eastl::vector<GameCore::CityCulturalIdentity::Reflection::CityIdentityPressure, eastl::allocator>::clear()@plt>
    0x27122f4: lea    rdi,[rsp+0x40]
    0x27122f9: call   1e26f00 <eastl::vector<GameCore::City::CityIdentityPressure, eastl::allocator>::vector()@plt>
    0x27122fe: mov    rdi,r13
    0x2712301: call   1e71d50 <GameCore::City::CulturalIdentity::GetCity() const@plt>
    0x2712306: mov    rdi,rax
    0x2712309: call   1ed4ef0 <GameCore::City::IInstance::GetOwner() const@plt>
    0x271230e: mov    ebx,eax
    0x2712310: mov    rdi,r13
    0x2712313: call   1e71d50 <GameCore::City::CulturalIdentity::GetCity() const@plt>
    0x2712318: mov    rdi,rax
    0x271231b: call   1eb8090 <GameCore::City::IInstance::GetLocation() const@plt>
    0x2712320: lea    rdi,[rsp+0xb0]
    0x2712328: mov    rsi,rax
    0x271232b: call   1fa5850 <GameCore::PlotCoord::PlotCoord(GameCore::PlotCoord const&)@plt>
    0x2712330: mov    rdi,r13
    0x2712333: call   1e71d50 <GameCore::City::CulturalIdentity::GetCity() const@plt>
    0x2712338: mov    rdi,rax
    0x271233b: call   1f26a50 <GameCore::City::Instance::GetLiberator() const@plt>
    0x2712340: mov    DWORD PTR [rsp],0x0
    0x2712347: lea    rdi,[rsp+0x20]
    0x271234c: lea    rdx,[rsp+0xb0]
    0x2712354: lea    r8,[rsp+0x40]
    0x2712359: xor    r9d,r9d
    0x271235c: mov    esi,ebx
    0x271235e: mov    ecx,eax
    0x2712360: call   1fa6dd0 <GameCore::City::CulturalIdentity::GetLoyaltyPerTurnFromIdentityPressureRatio(GameCore::PlayerTypes, GameCore::PlotCoord, GameCore::PlayerTypes, eastl::vector<GameCore::City::CityIdentityPressure, eastl::allocator>*, bool, bool)@plt>
    0x2712365: mov    QWORD PTR [rsp+0x80],r13
    0x271236d: lea    rdi,[r12+0xc]
    0x2712372: lea    rsi,[rsp+0x20]
    0x2712377: call   1e2efc0 <FixedPointT<8u>::operator=(FixedPointT<8u> const&)@plt>
    0x271237c: lea    rbp,[rsp+0x40]
    0x2712381: mov    rdi,rbp
    0x2712384: call   1e43020 <eastl::vector<GameCore::City::CityIdentityPressure, eastl::allocator>::begin()@plt>
    0x2712389: mov    rbx,rax
    0x271238c: mov    rdi,rbp
    0x271238f: call   1e7ae70 <eastl::vector<GameCore::City::CityIdentityPressure, eastl::allocator>::end()@plt>
    0x2712394: mov    r13,rax
    0x2712397: cmp    rbx,r13
    0x271239a: je     271242a
    0x27123a0: lea    r14,[rsp+0x20]
    0x27123a5: lea    rbp,[rsp+0x60]
    0x27123aa: nop    WORD PTR [rax+rax*1+0x0]
    0x27123b0: mov    rdi,r14
    0x27123b3: call   1e99dd0 <GameCore::CityCulturalIdentity::Reflection::CityIdentityPressure::CityIdentityPressure()@plt>
    0x27123b8: mov    rdi,r14
    0x27123bb: mov    rsi,rbx
    0x27123be: call   1f62e60 <GameCore::Player::CityID::operator=(GameCore::Player::CityID const&)@plt>
    0x27123c3: mov    rdi,rbp
    0x27123c6: mov    rsi,rbx
    0x27123c9: call   1f2d2f0 <GameCore::City::CityIdentityPressure::GetIdentityPressureTotal() const@plt>
    0x27123ce: lea    rdi,[rsp+0x28]
    0x27123d3: mov    rsi,rbp
    0x27123d6: call   1e2efc0 <FixedPointT<8u>::operator=(FixedPointT<8u> const&)@plt>
    0x27123db: lea    rsi,[rbx+0x8]
    0x27123df: lea    rdi,[rsp+0x2c]
    0x27123e4: call   1e2efc0 <FixedPointT<8u>::operator=(FixedPointT<8u> const&)@plt>
    0x27123e9: lea    rsi,[rbx+0xc]
    0x27123ed: lea    rdi,[rsp+0x30]
    0x27123f2: call   1e2efc0 <FixedPointT<8u>::operator=(FixedPointT<8u> const&)@plt>
    0x27123f7: lea    rsi,[rbx+0x10]
    0x27123fb: lea    rdi,[rsp+0x34]
    0x2712400: call   1e2efc0 <FixedPointT<8u>::operator=(FixedPointT<8u> const&)@plt>
    0x2712405: add    rbx,0x14
    0x2712409: lea    rdi,[rsp+0x38]
    0x271240e: mov    rsi,rbx
    0x2712411: call   1e2efc0 <FixedPointT<8u>::operator=(FixedPointT<8u> const&)@plt>
    0x2712416: mov    rdi,r15
    0x2712419: mov    rsi,r14
    0x271241c: call   1e48e90 <eastl::vector<GameCore::CityCulturalIdentity::Reflection::CityIdentityPressure, eastl::allocator>::push_back(GameCore::CityCulturalIdentity::Reflection::CityIdentityPressure const&)@plt>
    0x2712421: add    rbx,0x4
    0x2712425: cmp    rbx,r13
    0x2712428: jne    27123b0
    0x271242a: lea    r15,[r12+0x50]
    0x271242f: mov    rdi,r15
    0x2712432: call   1f09480 <eastl::vector<GameCore::CityCulturalIdentity::Reflection::GovernorIdentityPressure, eastl::allocator>::clear()@plt>
    0x2712437: lea    rdi,[rsp+0x20]
    0x271243c: call   1e69730 <eastl::vector<GameCore::City::GovernorIdentityPressure, eastl::allocator>::vector()@plt>
    0x2712441: mov    r13,QWORD PTR [rsp+0x80]
    0x2712449: mov    rdi,r13
    0x271244c: call   1e71d50 <GameCore::City::CulturalIdentity::GetCity() const@plt>
    0x2712451: mov    rdi,rax
    0x2712454: call   1ed4ef0 <GameCore::City::IInstance::GetOwner() const@plt>
    0x2712459: mov    ebx,eax
    0x271245b: mov    rdi,r13
    0x271245e: call   1e71d50 <GameCore::City::CulturalIdentity::GetCity() const@plt>
    0x2712463: mov    rdi,rax
    0x2712466: call   1eb8090 <GameCore::City::IInstance::GetLocation() const@plt>
    0x271246b: lea    rdi,[rsp+0xa8]
    0x2712473: mov    rsi,rax
    0x2712476: call   1fa5850 <GameCore::PlotCoord::PlotCoord(GameCore::PlotCoord const&)@plt>
    0x271247b: mov    rdi,r13
    0x271247e: call   1e71d50 <GameCore::City::CulturalIdentity::GetCity() const@plt>
    0x2712483: mov    rdi,rax
    0x2712486: call   1f26a50 <GameCore::City::Instance::GetLiberator() const@plt>
    0x271248b: lea    rdi,[rsp+0x60]
    0x2712490: lea    rdx,[rsp+0xa8]
    0x2712498: lea    r9,[rsp+0x20]
    0x271249d: mov    ecx,0xffffffff
    0x27124a2: mov    esi,ebx
    0x27124a4: mov    r8d,eax
    0x27124a7: call   1fb55e0 <GameCore::City::CulturalIdentity::GetIdentityPerTurnFromNearbyGovernors(GameCore::PlayerTypes, GameCore::PlotCoord, GameCore::PlayerTypes, GameCore::PlayerTypes, eastl::vector<GameCore::City::GovernorIdentityPressure, eastl::allocator>*)@plt>
    0x27124ac: lea    rbp,[rsp+0x20]
    0x27124b1: mov    rdi,rbp
    0x27124b4: call   1ed16e0 <eastl::vector<GameCore::City::GovernorIdentityPressure, eastl::allocator>::begin()@plt>
    0x27124b9: mov    rbx,rax
    0x27124bc: mov    rdi,rbp
    0x27124bf: call   1f2e020 <eastl::vector<GameCore::City::GovernorIdentityPressure, eastl::allocator>::end()@plt>
    0x27124c4: mov    r12,rax
    0x27124c7: cmp    rbx,r12
    0x27124ca: je     271251d
    0x27124cc: lea    r14,[rsp+0x6c]
    0x27124d1: lea    rbp,[rsp+0x60]
    0x27124d6: cs nop WORD PTR [rax+rax*1+0x0]
    0x27124e0: mov    rdi,rbp
    0x27124e3: call   1ec8e70 <GameCore::CityCulturalIdentity::Reflection::GovernorIdentityPressure::GovernorIdentityPressure()@plt>
    0x27124e8: mov    rdi,rbp
    0x27124eb: mov    rsi,rbx
    0x27124ee: call   1f62e60 <GameCore::Player::CityID::operator=(GameCore::Player::CityID const&)@plt>
    0x27124f3: mov    eax,DWORD PTR [rbx+0x8]
    0x27124f6: mov    DWORD PTR [rsp+0x68],eax
    0x27124fa: add    rbx,0xc
    0x27124fe: mov    rdi,r14
    0x2712501: mov    rsi,rbx
    0x2712504: call   1e2efc0 <FixedPointT<8u>::operator=(FixedPointT<8u> const&)@plt>
    0x2712509: mov    rdi,r15
    0x271250c: mov    rsi,rbp
    0x271250f: call   1f27fe0 <eastl::vector<GameCore::CityCulturalIdentity::Reflection::GovernorIdentityPressure, eastl::allocator>::push_back(GameCore::CityCulturalIdentity::Reflection::GovernorIdentityPressure const&)@plt>
    0x2712514: add    rbx,0x4
    0x2712518: cmp    rbx,r12
    0x271251b: jne    27124e0
    0x271251d: mov    rax,QWORD PTR [rsp+0x18]
    0x2712522: lea    r15,[rax+0x70]
    0x2712526: mov    rdi,r15
    0x2712529: call   1f97380 <eastl::vector<GameCore::CityCulturalIdentity::Reflection::GreatWorkIdentityPressure, eastl::allocator>::clear()@plt>
    0x271252e: lea    rdi,[rsp+0x60]
    0x2712533: call   1f143e0 <eastl::vector<GameCore::City::GreatWorkIdentityPressure, eastl::allocator>::vector()@plt>
    0x2712538: mov    rdi,r13
    0x271253b: call   1e71d50 <GameCore::City::CulturalIdentity::GetCity() const@plt>
    0x2712540: mov    rdi,rax
    0x2712543: call   1ed4ef0 <GameCore::City::IInstance::GetOwner() const@plt>
    0x2712548: mov    ebx,eax
    0x271254a: mov    rdi,r13
    0x271254d: call   1e71d50 <GameCore::City::CulturalIdentity::GetCity() const@plt>
    0x2712552: mov    rdi,rax
    0x2712555: call   1eb8090 <GameCore::City::IInstance::GetLocation() const@plt>
    0x271255a: lea    rdi,[rsp+0xa0]
    0x2712562: mov    rsi,rax
    0x2712565: call   1fa5850 <GameCore::PlotCoord::PlotCoord(GameCore::PlotCoord const&)@plt>
    0x271256a: mov    rdi,r13
    0x271256d: call   1e71d50 <GameCore::City::CulturalIdentity::GetCity() const@plt>
    0x2712572: mov    rdi,rax
    0x2712575: call   1f26a50 <GameCore::City::Instance::GetLiberator() const@plt>
    0x271257a: lea    rdi,[rsp+0x8]
    0x271257f: lea    rdx,[rsp+0xa0]
    0x2712587: lea    r9,[rsp+0x60]
    0x271258c: mov    ecx,0xffffffff
    0x2712591: mov    esi,ebx
    0x2712593: mov    r8d,eax
    0x2712596: call   1f2c890 <GameCore::City::CulturalIdentity::GetIdentityPerTurnFromNearbyGreatWorks(GameCore::PlayerTypes, GameCore::PlotCoord, GameCore::PlayerTypes, GameCore::PlayerTypes, eastl::vector<GameCore::City::GreatWorkIdentityPressure, eastl::allocator>*)@plt>
    0x271259b: lea    rbp,[rsp+0x60]
    0x27125a0: mov    rdi,rbp
    0x27125a3: call   1ec67f0 <eastl::vector<GameCore::City::GreatWorkIdentityPressure, eastl::allocator>::begin()@plt>
    0x27125a8: mov    rbx,rax
    0x27125ab: mov    rdi,rbp
    0x27125ae: call   1e1fe60 <eastl::vector<GameCore::City::GreatWorkIdentityPressure, eastl::allocator>::end()@plt>
    0x27125b3: mov    r12,rax
    0x27125b6: cmp    rbx,r12
    0x27125b9: je     271260d
    0x27125bb: lea    r14,[rsp+0x14]
    0x27125c0: lea    rbp,[rsp+0x8]
    0x27125c5: data16 cs nop WORD PTR [rax+rax*1+0x0]
    0x27125d0: mov    rdi,rbp
    0x27125d3: call   1f3b650 <GameCore::CityCulturalIdentity::Reflection::GreatWorkIdentityPressure::GreatWorkIdentityPressure()@plt>
    0x27125d8: mov    rdi,rbp
    0x27125db: mov    rsi,rbx
    0x27125de: call   1f62e60 <GameCore::Player::CityID::operator=(GameCore::Player::CityID const&)@plt>
    0x27125e3: mov    eax,DWORD PTR [rbx+0x8]
    0x27125e6: mov    DWORD PTR [rsp+0x10],eax
    0x27125ea: add    rbx,0xc
    0x27125ee: mov    rdi,r14
    0x27125f1: mov    rsi,rbx
    0x27125f4: call   1e2efc0 <FixedPointT<8u>::operator=(FixedPointT<8u> const&)@plt>
    0x27125f9: mov    rdi,r15
    0x27125fc: mov    rsi,rbp
    0x27125ff: call   1ebf3b0 <eastl::vector<GameCore::CityCulturalIdentity::Reflection::GreatWorkIdentityPressure, eastl::allocator>::push_back(GameCore::CityCulturalIdentity::Reflection::GreatWorkIdentityPressure const&)@plt>
    0x2712604: add    rbx,0x4
    0x2712608: cmp    rbx,r12
    0x271260b: jne    27125d0
    0x271260d: mov    rdi,r13
    0x2712610: call   1e71d50 <GameCore::City::CulturalIdentity::GetCity() const@plt>
    0x2712615: mov    rdi,rax
    0x2712618: call   1ed4ef0 <GameCore::City::IInstance::GetOwner() const@plt>
    0x271261d: mov    ebx,eax
    0x271261f: mov    rdi,r13
    0x2712622: call   1e71d50 <GameCore::City::CulturalIdentity::GetCity() const@plt>
    0x2712627: mov    rdi,rax
    0x271262a: call   1eb8090 <GameCore::City::IInstance::GetLocation() const@plt>
    0x271262f: lea    rdi,[rsp+0x98]
    0x2712637: mov    rsi,rax
    0x271263a: call   1fa5850 <GameCore::PlotCoord::PlotCoord(GameCore::PlotCoord const&)@plt>
    0x271263f: lea    rdi,[rsp+0x8]
    0x2712644: lea    rdx,[rsp+0x98]
    0x271264c: mov    esi,ebx
    0x271264e: call   1ee3bb0 <GameCore::City::CulturalIdentity::GetIdentityPerTurnFromOwnership(GameCore::PlayerTypes, GameCore::PlotCoord)@plt>
    0x2712653: mov    rbp,QWORD PTR [rsp+0x18]
    0x2712658: lea    rdi,[rbp+0x90]
    0x271265f: lea    rsi,[rsp+0x8]
    0x2712664: call   1e2efc0 <FixedPointT<8u>::operator=(FixedPointT<8u> const&)@plt>
    0x2712669: lea    rdi,[rsp+0x8]
    0x271266e: mov    rsi,r13
    0x2712671: call   1f8b6d0 <GameCore::City::CulturalIdentity::GetIdentityPerTurnFromMartialLaw() const@plt>
    0x2712676: lea    rdi,[rbp+0x94]
    0x271267d: lea    rsi,[rsp+0x8]
    0x2712682: call   1e2efc0 <FixedPointT<8u>::operator=(FixedPointT<8u> const&)@plt>
    0x2712687: lea    rdi,[rsp+0x8]
    0x271268c: mov    rsi,r13
    0x271268f: call   1ee78f0 <GameCore::City::CulturalIdentity::GetIdentityPerTurnFromOccupation() const@plt>
    0x2712694: lea    rdi,[rbp+0x98]
    0x271269b: lea    rsi,[rsp+0x8]
    0x27126a0: call   1e2efc0 <FixedPointT<8u>::operator=(FixedPointT<8u> const&)@plt>
    0x27126a5: lea    rdi,[rsp+0x8]
    0x27126aa: mov    rsi,r13
    0x27126ad: call   1e22820 <GameCore::City::CulturalIdentity::GetIdentityPerTurnFromStarvation() const@plt>
    0x27126b2: lea    rdi,[rbp+0x9c]
    0x27126b9: lea    rsi,[rsp+0x8]
    0x27126be: call   1e2efc0 <FixedPointT<8u>::operator=(FixedPointT<8u> const&)@plt>
    0x27126c3: lea    rdi,[rsp+0x8]
    0x27126c8: mov    rsi,r13
    0x27126cb: call   1e34640 <GameCore::City::CulturalIdentity::GetIdentityPerTurnFromTradeRoutes() const@plt>
    0x27126d0: lea    rdi,[rbp+0xa0]
    0x27126d7: lea    rsi,[rsp+0x8]
    0x27126dc: call   1e2efc0 <FixedPointT<8u>::operator=(FixedPointT<8u> const&)@plt>
    0x27126e1: lea    rdi,[rsp+0x8]
    0x27126e6: mov    rsi,r13
    0x27126e9: call   1ed51c0 <GameCore::City::CulturalIdentity::GetIdentityPerTurnFromGovernor() const@plt>
    0x27126ee: lea    rdi,[rbp+0xa4]
    0x27126f5: lea    rsi,[rsp+0x8]
    0x27126fa: call   1e2efc0 <FixedPointT<8u>::operator=(FixedPointT<8u> const&)@plt>
    0x27126ff: lea    rdi,[rsp+0x8]
    0x2712704: mov    rsi,r13
    0x2712707: call   1f4ab60 <GameCore::City::CulturalIdentity::GetIdentityPerTurnFromHappiness() const@plt>
    0x271270c: lea    rdi,[rbp+0xa8]
    0x2712713: lea    rsi,[rsp+0x8]
    0x2712718: call   1e2efc0 <FixedPointT<8u>::operator=(FixedPointT<8u> const&)@plt>
    0x271271d: lea    rdi,[rsp+0x8]
    0x2712722: mov    rsi,r13
    0x2712725: call   1f711d0 <GameCore::City::CulturalIdentity::GetIdentityPerTurnFromReligion() const@plt>
    0x271272a: lea    rdi,[rbp+0xac]
    0x2712731: lea    rsi,[rsp+0x8]
    0x2712736: call   1e2efc0 <FixedPointT<8u>::operator=(FixedPointT<8u> const&)@plt>
    0x271273b: lea    rdi,[rsp+0x8]
    0x2712740: mov    rsi,r13
    0x2712743: call   1ee2290 <GameCore::City::CulturalIdentity::GetIdentityPerTurnFromInfluenceTokens() const@plt>
    0x2712748: lea    rdi,[rbp+0xb0]
    0x271274f: lea    rsi,[rsp+0x8]
    0x2712754: call   1e2efc0 <FixedPointT<8u>::operator=(FixedPointT<8u> const&)@plt>
    0x2712759: lea    rdi,[rsp+0x8]
    0x271275e: mov    rsi,r13
    0x2712761: call   1f54d00 <GameCore::City::CulturalIdentity::GetIdentityPerTurnFromModifiers() const@plt>
    0x2712766: lea    rdi,[rbp+0xb4]
    0x271276d: lea    rsi,[rsp+0x8]
    0x2712772: call   1e2efc0 <FixedPointT<8u>::operator=(FixedPointT<8u> const&)@plt>
    0x2712777: lea    rdi,[rsp+0x8]
    0x271277c: mov    rsi,r13
    0x271277f: call   1e25b10 <GameCore::City::CulturalIdentity::GetIdentityPerTurnFromOriginalOwnership() const@plt>
    0x2712784: lea    rdi,[rbp+0xb8]
    0x271278b: lea    rsi,[rsp+0x8]
    0x2712790: call   1e2efc0 <FixedPointT<8u>::operator=(FixedPointT<8u> const&)@plt>
    0x2712795: lea    rdi,[rsp+0x8]
    0x271279a: mov    rsi,r13
    0x271279d: call   1e76210 <GameCore::City::CulturalIdentity::GetIdentityPerTurnFromOwnershipBeforeOccupation() const@plt>
    0x27127a2: lea    rdi,[rbp+0xbc]
    0x27127a9: lea    rsi,[rsp+0x8]
    0x27127ae: call   1e2efc0 <FixedPointT<8u>::operator=(FixedPointT<8u> const&)@plt>
    0x27127b3: mov    rdi,r13
    0x27127b6: call   1e71d50 <GameCore::City::CulturalIdentity::GetCity() const@plt>
    0x27127bb: mov    rdi,rax
    0x27127be: call   1ed4ef0 <GameCore::City::IInstance::GetOwner() const@plt>
    0x27127c3: mov    ebx,eax
    0x27127c5: mov    rdi,r13
    0x27127c8: call   1e71d50 <GameCore::City::CulturalIdentity::GetCity() const@plt>
    0x27127cd: mov    rdi,rax
    0x27127d0: call   1eb8090 <GameCore::City::IInstance::GetLocation() const@plt>
    0x27127d5: lea    rdi,[rsp+0x90]
    0x27127dd: mov    rsi,rax
    0x27127e0: call   1fa5850 <GameCore::PlotCoord::PlotCoord(GameCore::PlotCoord const&)@plt>
    0x27127e5: lea    rdi,[rsp+0x8]
    0x27127ea: lea    rdx,[rsp+0x90]
    0x27127f2: mov    esi,ebx
    0x27127f4: call   1e99c60 <GameCore::City::CulturalIdentity::GetIdentityPerTurnFromFreeCities(GameCore::PlayerTypes, GameCore::PlotCoord)@plt>
    0x27127f9: lea    rdi,[rbp+0xc0]
    0x2712800: lea    rsi,[rsp+0x8]
    0x2712805: call   1e2efc0 <FixedPointT<8u>::operator=(FixedPointT<8u> const&)@plt>
    0x271280a: mov    rdi,r13
    0x271280d: call   1e71d50 <GameCore::City::CulturalIdentity::GetCity() const@plt>
    0x2712812: mov    rdi,rax
    0x2712815: call   1ed4ef0 <GameCore::City::IInstance::GetOwner() const@plt>
    0x271281a: mov    ebx,eax
    0x271281c: mov    rdi,r13
    0x271281f: call   1e71d50 <GameCore::City::CulturalIdentity::GetCity() const@plt>
    0x2712824: mov    rdi,rax
    0x2712827: call   1eb8090 <GameCore::City::IInstance::GetLocation() const@plt>
    0x271282c: lea    rdi,[rsp+0x88]
    0x2712834: mov    rsi,rax
    0x2712837: call   1fa5850 <GameCore::PlotCoord::PlotCoord(GameCore::PlotCoord const&)@plt>
    0x271283c: lea    rdi,[rsp+0x8]
    0x2712841: lea    rdx,[rsp+0x88]
    0x2712849: mov    esi,ebx
    0x271284b: call   1ea29c0 <GameCore::City::CulturalIdentity::GetIdentityPerTurnFromCityStates(GameCore::PlayerTypes, GameCore::PlotCoord)@plt>
    0x2712850: lea    rdi,[rbp+0xc4]
    0x2712857: lea    rsi,[rsp+0x8]
    0x271285c: call   1e2efc0 <FixedPointT<8u>::operator=(FixedPointT<8u> const&)@plt>
    0x2712861: mov    rdi,r13
    0x2712864: call   1eba910 <GameCore::City::CulturalIdentity::GetPotentialTransferPlayer() const@plt>
    0x2712869: mov    DWORD PTR [rbp+0xc8],eax
    0x271286f: mov    rdi,r13
    0x2712872: call   1faf930 <GameCore::City::CulturalIdentity::GetMartialLawTarget() const@plt>
    0x2712877: mov    DWORD PTR [rbp+0xcc],eax
    0x271287d: mov    rdi,r13
    0x2712880: call   1ee59f0 <GameCore::City::CulturalIdentity::GetConversionOutcome() const@plt>
    0x2712885: mov    DWORD PTR [rbp+0xd0],eax
    0x271288b: mov    rdi,r13
    0x271288e: call   1e01f00 <GameCore::City::CulturalIdentity::GetTurnsToConversion() const@plt>
    0x2712893: mov    DWORD PTR [rbp+0xd4],eax
    0x2712899: mov    rdi,r13
    0x271289c: call   1ee1b60 <GameCore::City::CulturalIdentity::IsAlwaysFullyLoyal() const@plt>
    0x27128a1: mov    BYTE PTR [rbp+0xd8],al
    0x27128a7: mov    rdi,r13
    0x27128aa: call   1e0ff20 <GameCore::City::CulturalIdentity::GetLoyaltyLevel() const@plt>
    0x27128af: mov    DWORD PTR [rbp+0xdc],eax
    0x27128b5: lea    rdi,[rsp+0x60]
    0x27128ba: call   1ec0700 <eastl::vector<GameCore::City::GreatWorkIdentityPressure, eastl::allocator>::~vector()@plt>
    0x27128bf: lea    rdi,[rsp+0x20]
    0x27128c4: call   1e4e130 <eastl::vector<GameCore::City::GovernorIdentityPressure, eastl::allocator>::~vector()@plt>
    0x27128c9: lea    rdi,[rsp+0x40]
    0x27128ce: call   1ed0c40 <eastl::vector<GameCore::City::CityIdentityPressure, eastl::allocator>::~vector()@plt>
    0x27128d3: add    rsp,0xb8
    0x27128da: pop    rbx
    0x27128db: pop    r12
    0x27128dd: pop    r13
    0x27128df: pop    r14
    0x27128e1: pop    r15
    0x27128e3: pop    rbp
    0x27128e4: ret
    0x27128e5: jmp    271290b
    0x27128e7: jmp    271290b
    0x27128e9: jmp    271290b
    0x27128eb: jmp    271290b
    0x27128ed: jmp    271290b
    0x27128ef: jmp    271290b
    0x27128f1: jmp    271290b
    0x27128f3: jmp    271290b
    0x27128f5: jmp    271290b
    0x27128f7: jmp    271290b
    0x27128f9: jmp    271290b
    0x27128fb: jmp    271291c
    0x27128fd: jmp    271292b
    0x27128ff: jmp    271290b
    0x2712901: jmp    271290b
    0x2712903: jmp    271290b
    0x2712905: jmp    271290b
    0x2712907: jmp    271291c
    0x2712909: jmp    271292b
    0x271290b: mov    rbx,rax
    0x271290e: lea    rdi,[rsp+0x60]
    0x2712913: call   1ec0700 <eastl::vector<GameCore::City::GreatWorkIdentityPressure, eastl::allocator>::~vector()@plt>
    0x2712918: jmp    271291f
    0x271291a: jmp    271292b
    0x271291c: mov    rbx,rax
    0x271291f: lea    rdi,[rsp+0x20]
    0x2712924: call   1e4e130 <eastl::vector<GameCore::City::GovernorIdentityPressure, eastl::allocator>::~vector()@plt>
    0x2712929: jmp    271292e
    0x271292b: mov    rbx,rax
    0x271292e: lea    rdi,[rsp+0x40]
    0x2712933: call   1ed0c40 <eastl::vector<GameCore::City::CityIdentityPressure, eastl::allocator>::~vector()@plt>
    0x2712938: mov    rdi,rbx
    0x271293b: call   1f76d40 <_Unwind_Resume@plt>
    */
    throw "TODO: reconstruct 0x27121d0";
}
// XP2 pending 0x2712970
void GameCore::Cache::City::CulturalIdentity::Check(const GameCore::City::CulturalIdentity * pkCulturalIdentity, const GameCore::Cache::City::CulturalIdentity::Values & kValues) {
    /* XP2 assembly
    0x2712970: push   r14
    0x2712972: push   rbx
    0x2712973: sub    rsp,0xe8
    0x271297a: mov    rbx,rdi
    0x271297d: lea    r14,[rsp+0x8]
    0x2712982: mov    rdi,r14
    0x2712985: call   1e32d00 <GameCore::Cache::City::CulturalIdentity::Values::Values()@plt>
    0x271298a: mov    rdi,rbx
    0x271298d: mov    rsi,r14
    0x2712990: call   1faf6d0 <GameCore::Cache::City::CulturalIdentity::Fill(GameCore::City::CulturalIdentity const*, GameCore::Cache::City::CulturalIdentity::Values&)@plt>
    0x2712995: lea    rdi,[rsp+0x8]
    0x271299a: call   1e342c0 <GameCore::Cache::City::CulturalIdentity::Values::~Values()@plt>
    0x271299f: add    rsp,0xe8
    0x27129a6: pop    rbx
    0x27129a7: pop    r14
    0x27129a9: ret
    0x27129aa: mov    rbx,rax
    0x27129ad: lea    rdi,[rsp+0x8]
    0x27129b2: call   1e342c0 <GameCore::Cache::City::CulturalIdentity::Values::~Values()@plt>
    0x27129b7: mov    rdi,rbx
    0x27129ba: call   1f76d40 <_Unwind_Resume@plt>
    */
    throw "TODO: reconstruct 0x2712970";
}
#endif // XP2 scaffold

#if 0 // XP2 scaffold
// GameCore::Cache::City::CulturalIdentity::Values
// XP2 pending 0x2712c50
GameCore::Cache::City::CulturalIdentity::Values::Values() {
    /* XP2 assembly
    0x2712c50: push   r15
    0x2712c52: push   r14
    0x2712c54: push   r12
    0x2712c56: push   rbx
    0x2712c57: push   rax
    0x2712c58: mov    rbx,rdi
    0x2712c5b: call   1e4f8f0 <FixedPointT<8u>::FixedPointT()@plt>
    0x2712c60: lea    rdi,[rbx+0x4]
    0x2712c64: call   1e4f8f0 <FixedPointT<8u>::FixedPointT()@plt>
    0x2712c69: lea    rdi,[rbx+0x8]
    0x2712c6d: call   1e4f8f0 <FixedPointT<8u>::FixedPointT()@plt>
    0x2712c72: lea    rdi,[rbx+0xc]
    0x2712c76: call   1e4f8f0 <FixedPointT<8u>::FixedPointT()@plt>
    0x2712c7b: lea    r14,[rbx+0x10]
    0x2712c7f: mov    rdi,r14
    0x2712c82: call   1e80c40 <eastl::vector<GameCore::CityCulturalIdentity::Reflection::PlayerIdentityPresence, eastl::allocator>::vector()@plt>
    0x2712c87: lea    r15,[rbx+0x30]
    0x2712c8b: mov    rdi,r15
    0x2712c8e: call   1f157c0 <eastl::vector<GameCore::CityCulturalIdentity::Reflection::CityIdentityPressure, eastl::allocator>::vector()@plt>
    0x2712c93: lea    r12,[rbx+0x50]
    0x2712c97: mov    rdi,r12
    0x2712c9a: call   1ea8720 <eastl::vector<GameCore::CityCulturalIdentity::Reflection::GovernorIdentityPressure, eastl::allocator>::vector()@plt>
    0x2712c9f: lea    rdi,[rbx+0x70]
    0x2712ca3: call   1e3b4c0 <eastl::vector<GameCore::CityCulturalIdentity::Reflection::GreatWorkIdentityPressure, eastl::allocator>::vector()@plt>
    0x2712ca8: lea    rdi,[rbx+0x90]
    0x2712caf: call   1e4f8f0 <FixedPointT<8u>::FixedPointT()@plt>
    0x2712cb4: lea    rdi,[rbx+0x94]
    0x2712cbb: call   1e4f8f0 <FixedPointT<8u>::FixedPointT()@plt>
    0x2712cc0: lea    rdi,[rbx+0x98]
    0x2712cc7: call   1e4f8f0 <FixedPointT<8u>::FixedPointT()@plt>
    0x2712ccc: lea    rdi,[rbx+0x9c]
    0x2712cd3: call   1e4f8f0 <FixedPointT<8u>::FixedPointT()@plt>
    0x2712cd8: lea    rdi,[rbx+0xa0]
    0x2712cdf: call   1e4f8f0 <FixedPointT<8u>::FixedPointT()@plt>
    0x2712ce4: lea    rdi,[rbx+0xa4]
    0x2712ceb: call   1e4f8f0 <FixedPointT<8u>::FixedPointT()@plt>
    0x2712cf0: lea    rdi,[rbx+0xa8]
    0x2712cf7: call   1e4f8f0 <FixedPointT<8u>::FixedPointT()@plt>
    0x2712cfc: lea    rdi,[rbx+0xac]
    0x2712d03: call   1e4f8f0 <FixedPointT<8u>::FixedPointT()@plt>
    0x2712d08: lea    rdi,[rbx+0xb0]
    0x2712d0f: call   1e4f8f0 <FixedPointT<8u>::FixedPointT()@plt>
    0x2712d14: lea    rdi,[rbx+0xb4]
    0x2712d1b: call   1e4f8f0 <FixedPointT<8u>::FixedPointT()@plt>
    0x2712d20: lea    rdi,[rbx+0xb8]
    0x2712d27: call   1e4f8f0 <FixedPointT<8u>::FixedPointT()@plt>
    0x2712d2c: lea    rdi,[rbx+0xbc]
    0x2712d33: call   1e4f8f0 <FixedPointT<8u>::FixedPointT()@plt>
    0x2712d38: lea    rdi,[rbx+0xc0]
    0x2712d3f: call   1e4f8f0 <FixedPointT<8u>::FixedPointT()@plt>
    0x2712d44: add    rbx,0xc4
    0x2712d4b: mov    rdi,rbx
    0x2712d4e: add    rsp,0x8
    0x2712d52: pop    rbx
    0x2712d53: pop    r12
    0x2712d55: pop    r14
    0x2712d57: pop    r15
    0x2712d59: jmp    1e4f8f0 <FixedPointT<8u>::FixedPointT()@plt>
    0x2712d5e: mov    rbx,rax
    0x2712d61: mov    rdi,r12
    0x2712d64: call   1ed84d0 <eastl::vector<GameCore::CityCulturalIdentity::Reflection::GovernorIdentityPressure, eastl::allocator>::~vector()@plt>
    0x2712d69: jmp    2712d6e
    0x2712d6b: mov    rbx,rax
    0x2712d6e: mov    rdi,r15
    0x2712d71: call   1f61dc0 <eastl::vector<GameCore::CityCulturalIdentity::Reflection::CityIdentityPressure, eastl::allocator>::~vector()@plt>
    0x2712d76: jmp    2712d7b
    0x2712d78: mov    rbx,rax
    0x2712d7b: mov    rdi,r14
    0x2712d7e: call   1eccfc0 <eastl::vector<GameCore::CityCulturalIdentity::Reflection::PlayerIdentityPresence, eastl::allocator>::~vector()@plt>
    0x2712d83: mov    rdi,rbx
    0x2712d86: call   1f76d40 <_Unwind_Resume@plt>
    */
    throw "TODO: reconstruct 0x2712c50";
}
// XP2 pending 0x2712d90
GameCore::Cache::City::CulturalIdentity::Values & GameCore::Cache::City::CulturalIdentity::Values::operator=(const GameCore::Cache::City::CulturalIdentity::Values &) {
    /* XP2 assembly
    0x2712d90: push   r14
    0x2712d92: push   rbx
    0x2712d93: push   rax
    0x2712d94: mov    r14,rsi
    0x2712d97: mov    rbx,rdi
    0x2712d9a: call   1e2efc0 <FixedPointT<8u>::operator=(FixedPointT<8u> const&)@plt>
    0x2712d9f: lea    rdi,[rbx+0x4]
    0x2712da3: lea    rsi,[r14+0x4]
    0x2712da7: call   1e2efc0 <FixedPointT<8u>::operator=(FixedPointT<8u> const&)@plt>
    0x2712dac: lea    rdi,[rbx+0x8]
    0x2712db0: lea    rsi,[r14+0x8]
    0x2712db4: call   1e2efc0 <FixedPointT<8u>::operator=(FixedPointT<8u> const&)@plt>
    0x2712db9: lea    rdi,[rbx+0xc]
    0x2712dbd: lea    rsi,[r14+0xc]
    0x2712dc1: call   1e2efc0 <FixedPointT<8u>::operator=(FixedPointT<8u> const&)@plt>
    0x2712dc6: lea    rdi,[rbx+0x10]
    0x2712dca: lea    rsi,[r14+0x10]
    0x2712dce: call   1ef45e0 <eastl::vector<GameCore::CityCulturalIdentity::Reflection::PlayerIdentityPresence, eastl::allocator>::operator=(eastl::vector<GameCore::CityCulturalIdentity::Reflection::PlayerIdentityPresence, eastl::allocator> const&)@plt>
    0x2712dd3: lea    rdi,[rbx+0x30]
    0x2712dd7: lea    rsi,[r14+0x30]
    0x2712ddb: call   1f34d90 <eastl::vector<GameCore::CityCulturalIdentity::Reflection::CityIdentityPressure, eastl::allocator>::operator=(eastl::vector<GameCore::CityCulturalIdentity::Reflection::CityIdentityPressure, eastl::allocator> const&)@plt>
    0x2712de0: lea    rdi,[rbx+0x50]
    0x2712de4: lea    rsi,[r14+0x50]
    0x2712de8: call   1e9c9d0 <eastl::vector<GameCore::CityCulturalIdentity::Reflection::GovernorIdentityPressure, eastl::allocator>::operator=(eastl::vector<GameCore::CityCulturalIdentity::Reflection::GovernorIdentityPressure, eastl::allocator> const&)@plt>
    0x2712ded: lea    rdi,[rbx+0x70]
    0x2712df1: lea    rsi,[r14+0x70]
    0x2712df5: call   1e07dd0 <eastl::vector<GameCore::CityCulturalIdentity::Reflection::GreatWorkIdentityPressure, eastl::allocator>::operator=(eastl::vector<GameCore::CityCulturalIdentity::Reflection::GreatWorkIdentityPressure, eastl::allocator> const&)@plt>
    0x2712dfa: lea    rdi,[rbx+0x90]
    0x2712e01: lea    rsi,[r14+0x90]
    0x2712e08: call   1e2efc0 <FixedPointT<8u>::operator=(FixedPointT<8u> const&)@plt>
    0x2712e0d: lea    rdi,[rbx+0x94]
    0x2712e14: lea    rsi,[r14+0x94]
    0x2712e1b: call   1e2efc0 <FixedPointT<8u>::operator=(FixedPointT<8u> const&)@plt>
    0x2712e20: lea    rdi,[rbx+0x98]
    0x2712e27: lea    rsi,[r14+0x98]
    0x2712e2e: call   1e2efc0 <FixedPointT<8u>::operator=(FixedPointT<8u> const&)@plt>
    0x2712e33: lea    rdi,[rbx+0x9c]
    0x2712e3a: lea    rsi,[r14+0x9c]
    0x2712e41: call   1e2efc0 <FixedPointT<8u>::operator=(FixedPointT<8u> const&)@plt>
    0x2712e46: lea    rdi,[rbx+0xa0]
    0x2712e4d: lea    rsi,[r14+0xa0]
    0x2712e54: call   1e2efc0 <FixedPointT<8u>::operator=(FixedPointT<8u> const&)@plt>
    0x2712e59: lea    rdi,[rbx+0xa4]
    0x2712e60: lea    rsi,[r14+0xa4]
    0x2712e67: call   1e2efc0 <FixedPointT<8u>::operator=(FixedPointT<8u> const&)@plt>
    0x2712e6c: lea    rdi,[rbx+0xa8]
    0x2712e73: lea    rsi,[r14+0xa8]
    0x2712e7a: call   1e2efc0 <FixedPointT<8u>::operator=(FixedPointT<8u> const&)@plt>
    0x2712e7f: lea    rdi,[rbx+0xac]
    0x2712e86: lea    rsi,[r14+0xac]
    0x2712e8d: call   1e2efc0 <FixedPointT<8u>::operator=(FixedPointT<8u> const&)@plt>
    0x2712e92: lea    rdi,[rbx+0xb0]
    0x2712e99: lea    rsi,[r14+0xb0]
    0x2712ea0: call   1e2efc0 <FixedPointT<8u>::operator=(FixedPointT<8u> const&)@plt>
    0x2712ea5: lea    rdi,[rbx+0xb4]
    0x2712eac: lea    rsi,[r14+0xb4]
    0x2712eb3: call   1e2efc0 <FixedPointT<8u>::operator=(FixedPointT<8u> const&)@plt>
    0x2712eb8: lea    rdi,[rbx+0xb8]
    0x2712ebf: lea    rsi,[r14+0xb8]
    0x2712ec6: call   1e2efc0 <FixedPointT<8u>::operator=(FixedPointT<8u> const&)@plt>
    0x2712ecb: lea    rdi,[rbx+0xbc]
    0x2712ed2: lea    rsi,[r14+0xbc]
    0x2712ed9: call   1e2efc0 <FixedPointT<8u>::operator=(FixedPointT<8u> const&)@plt>
    0x2712ede: lea    rdi,[rbx+0xc0]
    0x2712ee5: lea    rsi,[r14+0xc0]
    0x2712eec: call   1e2efc0 <FixedPointT<8u>::operator=(FixedPointT<8u> const&)@plt>
    0x2712ef1: lea    rdi,[rbx+0xc4]
    0x2712ef8: lea    rsi,[r14+0xc4]
    0x2712eff: call   1e2efc0 <FixedPointT<8u>::operator=(FixedPointT<8u> const&)@plt>
    0x2712f04: movups xmm0,XMMWORD PTR [r14+0xc8]
    0x2712f0c: movups XMMWORD PTR [rbx+0xc8],xmm0
    0x2712f13: mov    rax,QWORD PTR [r14+0xd8]
    0x2712f1a: mov    QWORD PTR [rbx+0xd8],rax
    0x2712f21: mov    rax,rbx
    0x2712f24: add    rsp,0x8
    0x2712f28: pop    rbx
    0x2712f29: pop    r14
    0x2712f2b: ret
    */
    throw "TODO: reconstruct 0x2712d90";
}
// XP2 pending 0x2712f30
GameCore::Cache::City::CulturalIdentity::Values::~Values() {
    /* XP2 assembly
    0x2712f30: push   rbx
    0x2712f31: mov    rbx,rdi
    0x2712f34: lea    rdi,[rbx+0x70]
    0x2712f38: call   1f3ac40 <eastl::vector<GameCore::CityCulturalIdentity::Reflection::GreatWorkIdentityPressure, eastl::allocator>::~vector()@plt>
    0x2712f3d: lea    rdi,[rbx+0x50]
    0x2712f41: call   1ed84d0 <eastl::vector<GameCore::CityCulturalIdentity::Reflection::GovernorIdentityPressure, eastl::allocator>::~vector()@plt>
    0x2712f46: lea    rdi,[rbx+0x30]
    0x2712f4a: call   1f61dc0 <eastl::vector<GameCore::CityCulturalIdentity::Reflection::CityIdentityPressure, eastl::allocator>::~vector()@plt>
    0x2712f4f: add    rbx,0x10
    0x2712f53: mov    rdi,rbx
    0x2712f56: pop    rbx
    0x2712f57: jmp    1eccfc0 <eastl::vector<GameCore::CityCulturalIdentity::Reflection::PlayerIdentityPresence, eastl::allocator>::~vector()@plt>
    */
    throw "TODO: reconstruct 0x2712f30";
}
#endif // XP2 scaffold
