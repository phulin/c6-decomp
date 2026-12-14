
#if 0 // XP2 scaffold
// GameCore::Cache::City::Power
// XP2 pending 0x271b230
GameCore::Cache::City::Power::~Power() {
    /* XP2 assembly
    0x271b230: add    rdi,0x8
    0x271b234: jmp    1f58670 <GameCore::Cache::City::Power::Values::~Values()@plt>
    */
    throw "TODO: reconstruct 0x271b230";
}
// XP2 pending 0x271c9d0
GameCore::Cache::City::Power::Power(GameCore::Cache::City::Instance * pkParent) {
    /* XP2 assembly
    0x271c9d0: mov    QWORD PTR [rdi],rsi
    0x271c9d3: add    rdi,0x8
    0x271c9d7: jmp    1f7c0b0 <GameCore::Cache::City::Power::Values::Values()@plt>
    */
    throw "TODO: reconstruct 0x271c9d0";
}
// XP2 pending 0x271c9e0
void GameCore::Cache::City::Power::Initialize(const GameCore::City::Power * pkPower, bool bInitializeChildObjects) {
    /* XP2 assembly
    0x271c9e0: lea    rax,[rdi+0x8]
    0x271c9e4: mov    rdi,rsi
    0x271c9e7: mov    rsi,rax
    0x271c9ea: jmp    1fb62c0 <GameCore::Cache::City::Power::Fill(GameCore::City::Power const*, GameCore::Cache::City::Power::Values&)@plt>
    */
    throw "TODO: reconstruct 0x271c9e0";
}
// XP2 pending 0x271cce0
void GameCore::Cache::City::Power::Update(const GameCore::City::Power * pkPower, bool bUpdateChildObjects, bool bSyncCheck) {
    /* XP2 assembly
    0x271cce0: push   r14
    0x271cce2: push   rbx
    0x271cce3: push   rax
    0x271cce4: mov    r14,rsi
    0x271cce7: mov    rbx,rdi
    0x271ccea: test   ecx,ecx
    0x271ccec: je     271ccf6
    0x271ccee: mov    rdi,r14
    0x271ccf1: call   1fa6960 <GameCore::Cache::City::Power::Check(GameCore::City::Power const*, GameCore::Cache::City::Power::Values const&)@plt>
    0x271ccf6: add    rbx,0x8
    0x271ccfa: mov    rdi,r14
    0x271ccfd: mov    rsi,rbx
    0x271cd00: add    rsp,0x8
    0x271cd04: pop    rbx
    0x271cd05: pop    r14
    0x271cd07: jmp    1fb62c0 <GameCore::Cache::City::Power::Fill(GameCore::City::Power const*, GameCore::Cache::City::Power::Values&)@plt>
    */
    throw "TODO: reconstruct 0x271cce0";
}
// XP2 pending 0x271d0d0
void GameCore::Cache::City::Power::Update(const GameCore::Cache::City::EventStream::Entry & kEventData) {
    /* XP2 assembly
    0x271d0d0: push   rax
    0x271d0d1: cmp    DWORD PTR [rsi+0x388],0x3
    0x271d0d8: jne    271d0ea
    0x271d0da: add    rsi,0x390
    0x271d0e1: add    rdi,0x8
    0x271d0e5: call   1e8be00 <GameCore::Cache::City::Power::Values::operator=(GameCore::Cache::City::Power::Values const&)@plt>
    0x271d0ea: pop    rax
    0x271d0eb: ret
    */
    throw "TODO: reconstruct 0x271d0d0";
}
// XP2 pending 0x277e9d0
GameCore::Cache::City::Instance * GameCore::Cache::City::Power::GetCity() const {
    /* XP2 assembly
    0x277e9d0: mov    rax,QWORD PTR [rdi]
    0x277e9d3: ret
    */
    throw "TODO: reconstruct 0x277e9d0";
}
// XP2 pending 0x277ec50
GameCore::FixedPoint GameCore::Cache::City::Power::GetFreePower() const {
    /* XP2 assembly
    0x277ec50: push   rbx
    0x277ec51: mov    rbx,rdi
    0x277ec54: add    rsi,0x8
    0x277ec58: call   1e43290 <FixedPointT<8u>::FixedPointT(FixedPointT<8u> const&)@plt>
    0x277ec5d: mov    rax,rbx
    0x277ec60: pop    rbx
    0x277ec61: ret
    */
    throw "TODO: reconstruct 0x277ec50";
}
// XP2 pending 0x271cd60
GameCore::FixedPoint GameCore::Cache::City::Power::CountFreePowerBySource(GameCore::FreePowerSourceTypes eSource) const {
    /* XP2 assembly
    0x271cd60: push   rbp
    0x271cd61: push   r15
    0x271cd63: push   r14
    0x271cd65: push   r12
    0x271cd67: push   rbx
    0x271cd68: sub    rsp,0x10
    0x271cd6c: mov    r15d,edx
    0x271cd6f: mov    rbp,rsi
    0x271cd72: mov    r14,rdi
    0x271cd75: cmp    r15d,0xffffffff
    0x271cd79: je     271cdd9
    0x271cd7b: lea    rdi,[rsp+0x8]
    0x271cd80: xor    esi,esi
    0x271cd82: call   1f567e0 <FixedPointT<8u>::FixedPointT(int)@plt>
    0x271cd87: add    rbp,0x18
    0x271cd8b: mov    rdi,rbp
    0x271cd8e: call   1f70750 <eastl::vector<GameCore::CityPower::Reflection::FreePowerSource1, eastl::allocator>::begin() const@plt>
    0x271cd93: mov    rbx,rax
    0x271cd96: mov    rdi,rbp
    0x271cd99: call   1e6d150 <eastl::vector<GameCore::CityPower::Reflection::FreePowerSource1, eastl::allocator>::end() const@plt>
    0x271cd9e: mov    rbp,rax
    0x271cda1: cmp    rbx,rbp
    0x271cda4: je     271cdca
    0x271cda6: lea    r12,[rsp+0x8]
    0x271cdab: nop    DWORD PTR [rax+rax*1+0x0]
    0x271cdb0: cmp    DWORD PTR [rbx+0x4],r15d
    0x271cdb4: jne    271cdc1
    0x271cdb6: mov    rdi,r12
    0x271cdb9: mov    rsi,rbx
    0x271cdbc: call   1e95d70 <FixedPointT<8u>::operator+=(FixedPointT<8u> const&)@plt>
    0x271cdc1: add    rbx,0x14
    0x271cdc5: cmp    rbp,rbx
    0x271cdc8: jne    271cdb0
    0x271cdca: lea    rsi,[rsp+0x8]
    0x271cdcf: mov    rdi,r14
    0x271cdd2: call   1e43290 <FixedPointT<8u>::FixedPointT(FixedPointT<8u> const&)@plt>
    0x271cdd7: jmp    271cde3
    0x271cdd9: xor    esi,esi
    0x271cddb: mov    rdi,r14
    0x271cdde: call   1f567e0 <FixedPointT<8u>::FixedPointT(int)@plt>
    0x271cde3: mov    rax,r14
    0x271cde6: add    rsp,0x10
    0x271cdea: pop    rbx
    0x271cdeb: pop    r12
    0x271cded: pop    r14
    0x271cdef: pop    r15
    0x271cdf1: pop    rbp
    0x271cdf2: ret
    */
    throw "TODO: reconstruct 0x271cd60";
}
// XP2 pending 0x271ce00
uint GameCore::Cache::City::Power::CountFreePowerByPlots(GameCore::Cache::City::Power::FreePowerSourceFixedList & vFreePowerPlots) const {
    /* XP2 assembly
    0x271ce00: push   rbp
    0x271ce01: push   r15
    0x271ce03: push   r14
    0x271ce05: push   r13
    0x271ce07: push   r12
    0x271ce09: push   rbx
    0x271ce0a: sub    rsp,0x28
    0x271ce0e: mov    r14,rsi
    0x271ce11: mov    rbp,rdi
    0x271ce14: mov    rdi,r14
    0x271ce17: call   1f68bb0 <eastl::vector<GameCore::CityPower::Reflection::FreePowerSource1, eastl::fixed_vector_allocator<20ul, 5ul, 4ul, 0ul, true, eastl::allocator> >::clear()@plt>
    0x271ce1c: add    rbp,0x18
    0x271ce20: mov    rdi,rbp
    0x271ce23: call   1f70750 <eastl::vector<GameCore::CityPower::Reflection::FreePowerSource1, eastl::allocator>::begin() const@plt>
    0x271ce28: mov    rbx,rax
    0x271ce2b: mov    rdi,rbp
    0x271ce2e: call   1e6d150 <eastl::vector<GameCore::CityPower::Reflection::FreePowerSource1, eastl::allocator>::end() const@plt>
    0x271ce33: mov    r15,rax
    0x271ce36: cmp    rbx,r15
    0x271ce39: je     271cef3
    0x271ce3f: lea    rbp,[rsp+0x8]
    0x271ce44: data16 data16 cs nop WORD PTR [rax+rax*1+0x0]
    0x271ce50: lea    rdi,[rbx+0xc]
    0x271ce54: call   1f8db50 <GameCore::PlotCoord::IsValid() const@plt>
    0x271ce59: test   al,al
    0x271ce5b: je     271cee6
    0x271ce61: xor    esi,esi
    0x271ce63: mov    rdi,rbp
    0x271ce66: call   1f567e0 <FixedPointT<8u>::FixedPointT(int)@plt>
    0x271ce6b: mov    rdi,rbx
    0x271ce6e: mov    rsi,rbp
    0x271ce71: call   1e6bce0 <FixedPointT<8u>::operator>(FixedPointT<8u> const&) const@plt>
    0x271ce76: test   al,al
    0x271ce78: je     271cee6
    0x271ce7a: mov    rdi,r14
    0x271ce7d: call   1ef54b0 <eastl::vector<GameCore::CityPower::Reflection::FreePowerSource1, eastl::fixed_vector_allocator<20ul, 5ul, 4ul, 0ul, true, eastl::allocator> >::begin()@plt>
    0x271ce82: mov    rbp,rax
    0x271ce85: mov    rdi,r14
    0x271ce88: call   1e2d510 <eastl::vector<GameCore::CityPower::Reflection::FreePowerSource1, eastl::fixed_vector_allocator<20ul, 5ul, 4ul, 0ul, true, eastl::allocator> >::end()@plt>
    0x271ce8d: mov    r13,rax
    0x271ce90: lea    r12,[rsp+0x10]
    0x271ce95: mov    rdi,r12
    0x271ce98: mov    rsi,rbx
    0x271ce9b: call   1e3c670 <GameCore::CityPower::Reflection::FreePowerSource1::FreePowerSource1(GameCore::CityPower::Reflection::FreePowerSource1 const&)@plt>
    0x271cea0: mov    rdi,rbp
    0x271cea3: mov    rsi,r13
    0x271cea6: mov    rdx,r12
    0x271cea9: call   271cf10 <GameCore::CityPower::Reflection::FreePowerSource1* eastl::find_if<GameCore::CityPower::Reflection::FreePowerSource1*, GameCore::Cache::City::Power::CountFreePowerByPlots(eastl::fixed_vector<GameCore::CityPower::Reflection::FreePowerSource1, 5ul, true, eastl::allocator>&) const::$_0>(GameCore::CityPower::Reflection::FreePowerSource1*, GameCore::CityPower::Reflection::FreePowerSource1*, GameCore::Cache::City::Power::CountFreePowerByPlots(eastl::fixed_vector<GameCore::CityPower::Reflection::FreePowerSource1, 5ul, true, eastl::allocator>&) const::$_0)>
    0x271ceae: mov    rbp,rax
    0x271ceb1: test   rbp,rbp
    0x271ceb4: je     271ced6
    0x271ceb6: mov    rdi,r14
    0x271ceb9: call   1e2d510 <eastl::vector<GameCore::CityPower::Reflection::FreePowerSource1, eastl::fixed_vector_allocator<20ul, 5ul, 4ul, 0ul, true, eastl::allocator> >::end()@plt>
    0x271cebe: cmp    rbp,rax
    0x271cec1: je     271ced6
    0x271cec3: mov    rdi,rbp
    0x271cec6: mov    rsi,rbx
    0x271cec9: call   1e95d70 <FixedPointT<8u>::operator+=(FixedPointT<8u> const&)@plt>
    0x271cece: mov    eax,DWORD PTR [rbx+0x8]
    0x271ced1: add    DWORD PTR [rbp+0x8],eax
    0x271ced4: jmp    271cee1
    0x271ced6: mov    rdi,r14
    0x271ced9: mov    rsi,rbx
    0x271cedc: call   1ea1c00 <eastl::vector<GameCore::CityPower::Reflection::FreePowerSource1, eastl::fixed_vector_allocator<20ul, 5ul, 4ul, 0ul, true, eastl::allocator> >::push_back(GameCore::CityPower::Reflection::FreePowerSource1 const&)@plt>
    0x271cee1: lea    rbp,[rsp+0x8]
    0x271cee6: add    rbx,0x14
    0x271ceea: cmp    r15,rbx
    0x271ceed: jne    271ce50
    0x271cef3: mov    rdi,r14
    0x271cef6: call   1e5cdf0 <eastl::vector<GameCore::CityPower::Reflection::FreePowerSource1, eastl::fixed_vector_allocator<20ul, 5ul, 4ul, 0ul, true, eastl::allocator> >::size() const@plt>
    0x271cefb: add    rsp,0x28
    0x271ceff: pop    rbx
    0x271cf00: pop    r12
    0x271cf02: pop    r13
    0x271cf04: pop    r14
    0x271cf06: pop    r15
    0x271cf08: pop    rbp
    0x271cf09: ret
    */
    throw "TODO: reconstruct 0x271ce00";
}
// XP2 pending 0x277ec70
GameCore::FixedPoint GameCore::Cache::City::Power::GetTemporaryPower() const {
    /* XP2 assembly
    0x277ec70: push   rbx
    0x277ec71: mov    rbx,rdi
    0x277ec74: add    rsi,0xc
    0x277ec78: call   1e43290 <FixedPointT<8u>::FixedPointT(FixedPointT<8u> const&)@plt>
    0x277ec7d: mov    rax,rbx
    0x277ec80: pop    rbx
    0x277ec81: ret
    */
    throw "TODO: reconstruct 0x277ec70";
}
// XP2 pending 0x277e9a0
const GameCore::Cache::City::Power::TemporaryPowerSourceList & GameCore::Cache::City::Power::GetTemporaryPowerSources() const {
    /* XP2 assembly
    0x277e9a0: lea    rax,[rdi+0x38]
    0x277e9a4: ret
    */
    throw "TODO: reconstruct 0x277e9a0";
}
// XP2 pending 0x277e980
GameCore::FixedPoint GameCore::Cache::City::Power::GetRequiredPower() const {
    /* XP2 assembly
    0x277e980: push   rbx
    0x277e981: mov    rbx,rdi
    0x277e984: add    rsi,0x10
    0x277e988: call   1e43290 <FixedPointT<8u>::FixedPointT(FixedPointT<8u> const&)@plt>
    0x277e98d: mov    rax,rbx
    0x277e990: pop    rbx
    0x277e991: ret
    */
    throw "TODO: reconstruct 0x277e980";
}
// XP2 pending 0x277e9f0
const GameCore::Cache::City::Power::RequiredPowerSourceList & GameCore::Cache::City::Power::GetRequiredPowerSources() const {
    /* XP2 assembly
    0x277e9f0: lea    rax,[rdi+0x58]
    0x277e9f4: ret
    */
    throw "TODO: reconstruct 0x277e9f0";
}
// XP2 pending 0x277ec90
GameCore::FixedPoint GameCore::Cache::City::Power::GetMissingPower() const {
    /* XP2 assembly
    0x277ec90: push   r15
    0x277ec92: push   r14
    0x277ec94: push   r13
    0x277ec96: push   r12
    0x277ec98: push   rbx
    0x277ec99: sub    rsp,0x20
    0x277ec9d: mov    rbx,rsi
    0x277eca0: mov    r14,rdi
    0x277eca3: lea    r15,[rsp+0x18]
    0x277eca8: mov    rdi,r15
    0x277ecab: call   1fb9500 <GameCore::Cache::City::Power::GetRequiredPower() const@plt>
    0x277ecb0: lea    r12,[rsp+0x10]
    0x277ecb5: mov    rdi,r12
    0x277ecb8: mov    rsi,rbx
    0x277ecbb: call   1fb8eb8 <GameCore::Cache::City::Power::GetFreePower() const@plt>
    0x277ecc0: lea    r13,[rsp+0x8]
    0x277ecc5: mov    rdi,r13
    0x277ecc8: mov    rsi,r15
    0x277eccb: mov    rdx,r12
    0x277ecce: call   1f0ac40 <FixedPointT<8u>::operator-(FixedPointT<8u> const&) const@plt>
    0x277ecd3: mov    r15,rsp
    0x277ecd6: mov    rdi,r15
    0x277ecd9: mov    rsi,rbx
    0x277ecdc: call   1fb8fa0 <GameCore::Cache::City::Power::GetTemporaryPower() const@plt>
    0x277ece1: mov    rdi,r14
    0x277ece4: mov    rsi,r13
    0x277ece7: mov    rdx,r15
    0x277ecea: call   1f0ac40 <FixedPointT<8u>::operator-(FixedPointT<8u> const&) const@plt>
    0x277ecef: mov    rax,r14
    0x277ecf2: add    rsp,0x20
    0x277ecf6: pop    rbx
    0x277ecf7: pop    r12
    0x277ecf9: pop    r13
    0x277ecfb: pop    r14
    0x277ecfd: pop    r15
    0x277ecff: ret
    */
    throw "TODO: reconstruct 0x277ec90";
}
// XP2 pending 0x277ea30
const GameCore::Cache::City::Power::GeneratedPowerSourceList & GameCore::Cache::City::Power::GetGeneratedPowerSources() const {
    /* XP2 assembly
    0x277ea30: lea    rax,[rdi+0x78]
    0x277ea34: ret
    */
    throw "TODO: reconstruct 0x277ea30";
}
// XP2 pending 0x271cf60
uint GameCore::Cache::City::Power::CountGeneratedPowerByPlots(GameCore::Cache::City::Power::GeneratedPowerSourceFixedList & vGeneratedPowerPlots) const {
    /* XP2 assembly
    0x271cf60: push   rbp
    0x271cf61: push   r15
    0x271cf63: push   r14
    0x271cf65: push   r13
    0x271cf67: push   r12
    0x271cf69: push   rbx
    0x271cf6a: sub    rsp,0x28
    0x271cf6e: mov    r14,rsi
    0x271cf71: mov    rbp,rdi
    0x271cf74: mov    rdi,r14
    0x271cf77: call   1f148d0 <eastl::vector<GameCore::CityPower::Reflection::GeneratedPowerSource1, eastl::fixed_vector_allocator<32ul, 1ul, 8ul, 0ul, true, eastl::allocator> >::clear()@plt>
    0x271cf7c: add    rbp,0x78
    0x271cf80: mov    rdi,rbp
    0x271cf83: call   1f93f40 <eastl::vector<GameCore::CityPower::Reflection::GeneratedPowerSource1, eastl::allocator>::begin() const@plt>
    0x271cf88: mov    rbx,rax
    0x271cf8b: mov    rdi,rbp
    0x271cf8e: call   1e52100 <eastl::vector<GameCore::CityPower::Reflection::GeneratedPowerSource1, eastl::allocator>::end() const@plt>
    0x271cf93: mov    r15,rax
    0x271cf96: cmp    rbx,r15
    0x271cf99: je     271d05b
    0x271cf9f: mov    rbp,rsp
    0x271cfa2: data16 data16 data16 data16 cs nop WORD PTR [rax+rax*1+0x0]
    0x271cfb0: lea    rdi,[rbx+0x18]
    0x271cfb4: call   1f8db50 <GameCore::PlotCoord::IsValid() const@plt>
    0x271cfb9: test   al,al
    0x271cfbb: je     271d04e
    0x271cfc1: xor    esi,esi
    0x271cfc3: mov    rdi,rbp
    0x271cfc6: call   1f567e0 <FixedPointT<8u>::FixedPointT(int)@plt>
    0x271cfcb: mov    rdi,rbx
    0x271cfce: mov    rsi,rbp
    0x271cfd1: call   1e6bce0 <FixedPointT<8u>::operator>(FixedPointT<8u> const&) const@plt>
    0x271cfd6: test   al,al
    0x271cfd8: je     271d04e
    0x271cfda: mov    rdi,r14
    0x271cfdd: call   1f748a0 <eastl::vector<GameCore::CityPower::Reflection::GeneratedPowerSource1, eastl::fixed_vector_allocator<32ul, 1ul, 8ul, 0ul, true, eastl::allocator> >::begin()@plt>
    0x271cfe2: mov    rbp,rax
    0x271cfe5: mov    rdi,r14
    0x271cfe8: call   1e6b810 <eastl::vector<GameCore::CityPower::Reflection::GeneratedPowerSource1, eastl::fixed_vector_allocator<32ul, 1ul, 8ul, 0ul, true, eastl::allocator> >::end()@plt>
    0x271cfed: mov    r13,rax
    0x271cff0: lea    r12,[rsp+0x8]
    0x271cff5: mov    rdi,r12
    0x271cff8: mov    rsi,rbx
    0x271cffb: call   1eddbc0 <GameCore::CityPower::Reflection::GeneratedPowerSource1::GeneratedPowerSource1(GameCore::CityPower::Reflection::GeneratedPowerSource1 const&)@plt>
    0x271d000: mov    rdi,rbp
    0x271d003: mov    rsi,r13
    0x271d006: mov    rdx,r12
    0x271d009: call   271d080 <GameCore::CityPower::Reflection::GeneratedPowerSource1* eastl::find_if<GameCore::CityPower::Reflection::GeneratedPowerSource1*, GameCore::Cache::City::Power::CountGeneratedPowerByPlots(eastl::fixed_vector<GameCore::CityPower::Reflection::GeneratedPowerSource1, 1ul, true, eastl::allocator>&) const::$_1>(GameCore::CityPower::Reflection::GeneratedPowerSource1*, GameCore::CityPower::Reflection::GeneratedPowerSource1*, GameCore::Cache::City::Power::CountGeneratedPowerByPlots(eastl::fixed_vector<GameCore::CityPower::Reflection::GeneratedPowerSource1, 1ul, true, eastl::allocator>&) const::$_1)>
    0x271d00e: mov    rbp,rax
    0x271d011: test   rbp,rbp
    0x271d014: je     271d040
    0x271d016: mov    rdi,r14
    0x271d019: call   1e6b810 <eastl::vector<GameCore::CityPower::Reflection::GeneratedPowerSource1, eastl::fixed_vector_allocator<32ul, 1ul, 8ul, 0ul, true, eastl::allocator> >::end()@plt>
    0x271d01e: cmp    rbp,rax
    0x271d021: je     271d040
    0x271d023: mov    rdi,rbp
    0x271d026: mov    rsi,rbx
    0x271d029: call   1e95d70 <FixedPointT<8u>::operator+=(FixedPointT<8u> const&)@plt>
    0x271d02e: lea    rsi,[rbx+0x8]
    0x271d032: add    rbp,0x8
    0x271d036: mov    rdi,rbp
    0x271d039: call   1e95d70 <FixedPointT<8u>::operator+=(FixedPointT<8u> const&)@plt>
    0x271d03e: jmp    271d04b
    0x271d040: mov    rdi,r14
    0x271d043: mov    rsi,rbx
    0x271d046: call   1e30a30 <eastl::vector<GameCore::CityPower::Reflection::GeneratedPowerSource1, eastl::fixed_vector_allocator<32ul, 1ul, 8ul, 0ul, true, eastl::allocator> >::push_back(GameCore::CityPower::Reflection::GeneratedPowerSource1 const&)@plt>
    0x271d04b: mov    rbp,rsp
    0x271d04e: add    rbx,0x20
    0x271d052: cmp    r15,rbx
    0x271d055: jne    271cfb0
    0x271d05b: mov    rdi,r14
    0x271d05e: call   1e1c1e0 <eastl::vector<GameCore::CityPower::Reflection::GeneratedPowerSource1, eastl::fixed_vector_allocator<32ul, 1ul, 8ul, 0ul, true, eastl::allocator> >::size() const@plt>
    0x271d063: add    rsp,0x28
    0x271d067: pop    rbx
    0x271d068: pop    r12
    0x271d06a: pop    r13
    0x271d06c: pop    r14
    0x271d06e: pop    r15
    0x271d070: pop    rbp
    0x271d071: ret
    */
    throw "TODO: reconstruct 0x271cf60";
}
// XP2 pending 0x277ed50
bool GameCore::Cache::City::Power::IsFullyPowered() const {
    /* XP2 assembly
    0x277ed50: mov    al,BYTE PTR [rdi+0x14]
    0x277ed53: ret
    */
    throw "TODO: reconstruct 0x277ed50";
}
// XP2 pending 0x277e970
bool GameCore::Cache::City::Power::IsFullyPoweredByActiveProject() const {
    /* XP2 assembly
    0x277e970: mov    al,BYTE PTR [rdi+0x15]
    0x277e973: ret
    */
    throw "TODO: reconstruct 0x277e970";
}
// XP2 pending 0x271c9f0
void GameCore::Cache::City::Power::Fill(const GameCore::City::Power * pkPower, GameCore::Cache::City::Power::Values & kValues) {
    /* XP2 assembly
    0x271c9f0: push   rbp
    0x271c9f1: push   r15
    0x271c9f3: push   r14
    0x271c9f5: push   r13
    0x271c9f7: push   r12
    0x271c9f9: push   rbx
    0x271c9fa: sub    rsp,0x28
    0x271c9fe: mov    r15,rsi
    0x271ca01: mov    r13,rdi
    0x271ca04: mov    rbx,rsp
    0x271ca07: mov    rdi,rbx
    0x271ca0a: mov    rsi,r13
    0x271ca0d: call   1f76220 <GameCore::City::Power::GetFreePower() const@plt>
    0x271ca12: mov    rdi,r15
    0x271ca15: mov    rsi,rbx
    0x271ca18: call   1e2efc0 <FixedPointT<8u>::operator=(FixedPointT<8u> const&)@plt>
    0x271ca1d: mov    rbx,rsp
    0x271ca20: mov    rdi,rbx
    0x271ca23: mov    rsi,r13
    0x271ca26: call   1ebcc00 <GameCore::City::Power::GetTemporaryPower() const@plt>
    0x271ca2b: lea    rdi,[r15+0x4]
    0x271ca2f: mov    rsi,rbx
    0x271ca32: call   1e2efc0 <FixedPointT<8u>::operator=(FixedPointT<8u> const&)@plt>
    0x271ca37: mov    rbx,rsp
    0x271ca3a: mov    rdi,rbx
    0x271ca3d: mov    rsi,r13
    0x271ca40: call   1e36230 <GameCore::City::Power::GetRequiredPower() const@plt>
    0x271ca45: lea    rdi,[r15+0x8]
    0x271ca49: mov    rsi,rbx
    0x271ca4c: call   1e2efc0 <FixedPointT<8u>::operator=(FixedPointT<8u> const&)@plt>
    0x271ca51: mov    rdi,r13
    0x271ca54: call   1eda9e0 <GameCore::City::Power::IsFullyPowered() const@plt>
    0x271ca59: mov    BYTE PTR [r15+0xc],al
    0x271ca5d: mov    rdi,r13
    0x271ca60: call   1f0c550 <GameCore::City::Power::IsFullyPoweredByActiveProject() const@plt>
    0x271ca65: mov    BYTE PTR [r15+0xd],al
    0x271ca69: lea    r12,[r15+0x10]
    0x271ca6d: mov    rdi,r12
    0x271ca70: call   1e49600 <eastl::vector<GameCore::CityPower::Reflection::FreePowerSource1, eastl::allocator>::clear()@plt>
    0x271ca75: mov    rdi,r13
    0x271ca78: call   1eaccf0 <GameCore::City::Power::GetFreePowerSources() const@plt>
    0x271ca7d: mov    rbx,rax
    0x271ca80: mov    rdi,rbx
    0x271ca83: call   1e363c0 <eastl::vector<GameCore::City::FreePowerSource, eastl::allocator>::begin() const@plt>
    0x271ca88: mov    rbp,rax
    0x271ca8b: mov    rdi,rbx
    0x271ca8e: call   1ed9690 <eastl::vector<GameCore::City::FreePowerSource, eastl::allocator>::end() const@plt>
    0x271ca93: mov    r14,rax
    0x271ca96: cmp    rbp,r14
    0x271ca99: je     271caf7
    0x271ca9b: mov    rbx,rsp
    0x271ca9e: xchg   ax,ax
    0x271caa0: xor    esi,esi
    0x271caa2: mov    rdi,rbx
    0x271caa5: call   1f567e0 <FixedPointT<8u>::FixedPointT(int)@plt>
    0x271caaa: mov    rdi,rbp
    0x271caad: mov    rsi,rbx
    0x271cab0: call   1e6bce0 <FixedPointT<8u>::operator>(FixedPointT<8u> const&) const@plt>
    0x271cab5: test   al,al
    0x271cab7: je     271caee
    0x271cab9: mov    rdi,rbx
    0x271cabc: call   1ebf9e0 <GameCore::CityPower::Reflection::FreePowerSource1::FreePowerSource1()@plt>
    0x271cac1: mov    rdi,rbx
    0x271cac4: mov    rsi,rbp
    0x271cac7: call   1e2efc0 <FixedPointT<8u>::operator=(FixedPointT<8u> const&)@plt>
    0x271cacc: mov    eax,DWORD PTR [rbp+0x4]
    0x271cacf: mov    DWORD PTR [rsp+0x4],eax
    0x271cad3: mov    eax,DWORD PTR [rbp+0x8]
    0x271cad6: mov    DWORD PTR [rsp+0x8],eax
    0x271cada: mov    rax,QWORD PTR [rbp+0xc]
    0x271cade: mov    QWORD PTR [rsp+0xc],rax
    0x271cae3: mov    rdi,r12
    0x271cae6: mov    rsi,rbx
    0x271cae9: call   1ed7d50 <eastl::vector<GameCore::CityPower::Reflection::FreePowerSource1, eastl::allocator>::push_back(GameCore::CityPower::Reflection::FreePowerSource1 const&)@plt>
    0x271caee: add    rbp,0x14
    0x271caf2: cmp    r14,rbp
    0x271caf5: jne    271caa0
    0x271caf7: lea    r12,[r15+0x30]
    0x271cafb: mov    rdi,r12
    0x271cafe: call   1e71bb0 <eastl::vector<GameCore::CityPower::Reflection::TemporaryPowerSource1, eastl::allocator>::clear()@plt>
    0x271cb03: mov    QWORD PTR [rsp+0x20],r13
    0x271cb08: mov    rdi,r13
    0x271cb0b: call   1f7c730 <GameCore::City::Power::GetTemporaryPowerSources() const@plt>
    0x271cb10: mov    rbp,rax
    0x271cb13: mov    rdi,rbp
    0x271cb16: call   1f45020 <eastl::vector<GameCore::City::TemporaryPowerSource, eastl::allocator>::begin() const@plt>
    0x271cb1b: mov    rbx,rax
    0x271cb1e: mov    rdi,rbp
    0x271cb21: call   1f9b520 <eastl::vector<GameCore::City::TemporaryPowerSource, eastl::allocator>::end() const@plt>
    0x271cb26: mov    rbp,rax
    0x271cb29: cmp    rbx,rbp
    0x271cb2c: je     271cb93
    0x271cb2e: lea    r13,[rsp+0x8]
    0x271cb33: mov    r14,rsp
    0x271cb36: cs nop WORD PTR [rax+rax*1+0x0]
    0x271cb40: xor    esi,esi
    0x271cb42: mov    rdi,r14
    0x271cb45: call   1f567e0 <FixedPointT<8u>::FixedPointT(int)@plt>
    0x271cb4a: mov    rdi,rbx
    0x271cb4d: mov    rsi,r14
    0x271cb50: call   1e6bce0 <FixedPointT<8u>::operator>(FixedPointT<8u> const&) const@plt>
    0x271cb55: test   al,al
    0x271cb57: je     271cb8a
    0x271cb59: mov    rdi,r14
    0x271cb5c: call   1f54580 <GameCore::CityPower::Reflection::TemporaryPowerSource1::TemporaryPowerSource1()@plt>
    0x271cb61: mov    rdi,r14
    0x271cb64: mov    rsi,rbx
    0x271cb67: call   1e2efc0 <FixedPointT<8u>::operator=(FixedPointT<8u> const&)@plt>
    0x271cb6c: mov    eax,DWORD PTR [rbx+0x4]
    0x271cb6f: mov    DWORD PTR [rsp+0x4],eax
    0x271cb73: lea    rsi,[rbx+0x8]
    0x271cb77: mov    rdi,r13
    0x271cb7a: call   1f62e60 <GameCore::Player::CityID::operator=(GameCore::Player::CityID const&)@plt>
    0x271cb7f: mov    rdi,r12
    0x271cb82: mov    rsi,r14
    0x271cb85: call   1f522d0 <eastl::vector<GameCore::CityPower::Reflection::TemporaryPowerSource1, eastl::allocator>::push_back(GameCore::CityPower::Reflection::TemporaryPowerSource1 const&)@plt>
    0x271cb8a: add    rbx,0x10
    0x271cb8e: cmp    rbp,rbx
    0x271cb91: jne    271cb40
    0x271cb93: lea    r12,[r15+0x50]
    0x271cb97: mov    rdi,r12
    0x271cb9a: call   1e496c0 <eastl::vector<GameCore::CityPower::Reflection::RequiredPowerSource1, eastl::allocator>::clear()@plt>
    0x271cb9f: mov    r13,QWORD PTR [rsp+0x20]
    0x271cba4: mov    rdi,r13
    0x271cba7: call   1e93850 <GameCore::City::Power::GetRequiredPowerSources() const@plt>
    0x271cbac: mov    rbx,rax
    0x271cbaf: mov    rdi,rbx
    0x271cbb2: call   1e0e330 <eastl::vector<GameCore::City::RequiredPowerSource, eastl::allocator>::begin() const@plt>
    0x271cbb7: mov    rbp,rax
    0x271cbba: mov    rdi,rbx
    0x271cbbd: call   1f3dea0 <eastl::vector<GameCore::City::RequiredPowerSource, eastl::allocator>::end() const@plt>
    0x271cbc2: mov    r14,rax
    0x271cbc5: cmp    rbp,r14
    0x271cbc8: je     271cc1e
    0x271cbca: mov    rbx,rsp
    0x271cbcd: nop    DWORD PTR [rax]
    0x271cbd0: xor    esi,esi
    0x271cbd2: mov    rdi,rbx
    0x271cbd5: call   1f567e0 <FixedPointT<8u>::FixedPointT(int)@plt>
    0x271cbda: mov    rdi,rbp
    0x271cbdd: mov    rsi,rbx
    0x271cbe0: call   1e6bce0 <FixedPointT<8u>::operator>(FixedPointT<8u> const&) const@plt>
    0x271cbe5: test   al,al
    0x271cbe7: je     271cc15
    0x271cbe9: mov    rdi,rbx
    0x271cbec: call   1f73230 <GameCore::CityPower::Reflection::RequiredPowerSource1::RequiredPowerSource1()@plt>
    0x271cbf1: mov    rdi,rbx
    0x271cbf4: mov    rsi,rbp
    0x271cbf7: call   1e2efc0 <FixedPointT<8u>::operator=(FixedPointT<8u> const&)@plt>
    0x271cbfc: mov    eax,DWORD PTR [rbp+0x4]
    0x271cbff: mov    DWORD PTR [rsp+0x4],eax
    0x271cc03: mov    eax,DWORD PTR [rbp+0x8]
    0x271cc06: mov    DWORD PTR [rsp+0x8],eax
    0x271cc0a: mov    rdi,r12
    0x271cc0d: mov    rsi,rbx
    0x271cc10: call   1fa58c0 <eastl::vector<GameCore::CityPower::Reflection::RequiredPowerSource1, eastl::allocator>::push_back(GameCore::CityPower::Reflection::RequiredPowerSource1 const&)@plt>
    0x271cc15: add    rbp,0xc
    0x271cc19: cmp    r14,rbp
    0x271cc1c: jne    271cbd0
    0x271cc1e: add    r15,0x70
    0x271cc22: mov    rdi,r15
    0x271cc25: call   1e82b20 <eastl::vector<GameCore::CityPower::Reflection::GeneratedPowerSource1, eastl::allocator>::clear()@plt>
    0x271cc2a: mov    rdi,r13
    0x271cc2d: call   1ef2f50 <GameCore::City::Power::GetGeneratedPowerSources() const@plt>
    0x271cc32: mov    rbp,rax
    0x271cc35: mov    rdi,rbp
    0x271cc38: call   1fa6980 <eastl::vector<GameCore::City::GeneratedPowerSource, eastl::allocator>::begin() const@plt>
    0x271cc3d: mov    rbx,rax
    0x271cc40: mov    rdi,rbp
    0x271cc43: call   1e3ae50 <eastl::vector<GameCore::City::GeneratedPowerSource, eastl::allocator>::end() const@plt>
    0x271cc48: mov    r14,rax
    0x271cc4b: cmp    rbx,r14
    0x271cc4e: je     271ccc8
    0x271cc50: lea    r12,[rsp+0x8]
    0x271cc55: lea    r13,[rsp+0x10]
    0x271cc5a: mov    rbp,rsp
    0x271cc5d: nop    DWORD PTR [rax]
    0x271cc60: xor    esi,esi
    0x271cc62: mov    rdi,rbp
    0x271cc65: call   1f567e0 <FixedPointT<8u>::FixedPointT(int)@plt>
    0x271cc6a: mov    rdi,rbx
    0x271cc6d: mov    rsi,rbp
    0x271cc70: call   1e6bce0 <FixedPointT<8u>::operator>(FixedPointT<8u> const&) const@plt>
    0x271cc75: test   al,al
    0x271cc77: je     271ccbf
    0x271cc79: mov    rdi,rbp
    0x271cc7c: call   1f93080 <GameCore::CityPower::Reflection::GeneratedPowerSource1::GeneratedPowerSource1()@plt>
    0x271cc81: mov    rdi,rbp
    0x271cc84: mov    rsi,rbx
    0x271cc87: call   1e2efc0 <FixedPointT<8u>::operator=(FixedPointT<8u> const&)@plt>
    0x271cc8c: mov    eax,DWORD PTR [rbx+0x4]
    0x271cc8f: mov    DWORD PTR [rsp+0x4],eax
    0x271cc93: lea    rsi,[rbx+0x8]
    0x271cc97: mov    rdi,r12
    0x271cc9a: call   1e2efc0 <FixedPointT<8u>::operator=(FixedPointT<8u> const&)@plt>
    0x271cc9f: lea    rsi,[rbx+0x10]
    0x271cca3: mov    rdi,r13
    0x271cca6: call   1f62e60 <GameCore::Player::CityID::operator=(GameCore::Player::CityID const&)@plt>
    0x271ccab: mov    rax,QWORD PTR [rbx+0x18]
    0x271ccaf: mov    QWORD PTR [rsp+0x18],rax
    0x271ccb4: mov    rdi,r15
    0x271ccb7: mov    rsi,rbp
    0x271ccba: call   1f22e10 <eastl::vector<GameCore::CityPower::Reflection::GeneratedPowerSource1, eastl::allocator>::push_back(GameCore::CityPower::Reflection::GeneratedPowerSource1 const&)@plt>
    0x271ccbf: add    rbx,0x20
    0x271ccc3: cmp    r14,rbx
    0x271ccc6: jne    271cc60
    0x271ccc8: add    rsp,0x28
    0x271cccc: pop    rbx
    0x271cccd: pop    r12
    0x271cccf: pop    r13
    0x271ccd1: pop    r14
    0x271ccd3: pop    r15
    0x271ccd5: pop    rbp
    0x271ccd6: ret
    */
    throw "TODO: reconstruct 0x271c9f0";
}
// XP2 pending 0x271cd10
void GameCore::Cache::City::Power::Check(const GameCore::City::Power * pkPower, const GameCore::Cache::City::Power::Values & kValues) {
    /* XP2 assembly
    0x271cd10: push   r14
    0x271cd12: push   rbx
    0x271cd13: sub    rsp,0x98
    0x271cd1a: mov    rbx,rdi
    0x271cd1d: lea    r14,[rsp+0x8]
    0x271cd22: mov    rdi,r14
    0x271cd25: call   1f7c0b0 <GameCore::Cache::City::Power::Values::Values()@plt>
    0x271cd2a: mov    rdi,rbx
    0x271cd2d: mov    rsi,r14
    0x271cd30: call   1fb62c0 <GameCore::Cache::City::Power::Fill(GameCore::City::Power const*, GameCore::Cache::City::Power::Values&)@plt>
    0x271cd35: lea    rdi,[rsp+0x8]
    0x271cd3a: call   1f58670 <GameCore::Cache::City::Power::Values::~Values()@plt>
    0x271cd3f: add    rsp,0x98
    0x271cd46: pop    rbx
    0x271cd47: pop    r14
    0x271cd49: ret
    0x271cd4a: mov    rbx,rax
    0x271cd4d: lea    rdi,[rsp+0x8]
    0x271cd52: call   1f58670 <GameCore::Cache::City::Power::Values::~Values()@plt>
    0x271cd57: mov    rdi,rbx
    0x271cd5a: call   1f76d40 <_Unwind_Resume@plt>
    */
    throw "TODO: reconstruct 0x271cd10";
}
#endif // XP2 scaffold

#if 0 // XP2 scaffold
// GameCore::Cache::City::Power::Values
// XP2 pending 0x27181f0
GameCore::Cache::City::Power::Values::Values() {
    /* XP2 assembly
    0x27181f0: push   r15
    0x27181f2: push   r14
    0x27181f4: push   r12
    0x27181f6: push   rbx
    0x27181f7: push   rax
    0x27181f8: mov    rbx,rdi
    0x27181fb: call   1e94af0 <GameCore::CityPower::Reflection::Variants1::Variants1()@plt>
    0x2718200: lea    r14,[rbx+0x10]
    0x2718204: mov    rdi,r14
    0x2718207: call   1ee7500 <eastl::vector<GameCore::CityPower::Reflection::FreePowerSource1, eastl::allocator>::vector()@plt>
    0x271820c: lea    r15,[rbx+0x30]
    0x2718210: mov    rdi,r15
    0x2718213: call   1f5a590 <eastl::vector<GameCore::CityPower::Reflection::TemporaryPowerSource1, eastl::allocator>::vector()@plt>
    0x2718218: lea    r12,[rbx+0x50]
    0x271821c: mov    rdi,r12
    0x271821f: call   1f87f80 <eastl::vector<GameCore::CityPower::Reflection::RequiredPowerSource1, eastl::allocator>::vector()@plt>
    0x2718224: add    rbx,0x70
    0x2718228: mov    rdi,rbx
    0x271822b: call   1f6dc50 <eastl::vector<GameCore::CityPower::Reflection::GeneratedPowerSource1, eastl::allocator>::vector()@plt>
    0x2718230: add    rsp,0x8
    0x2718234: pop    rbx
    0x2718235: pop    r12
    0x2718237: pop    r14
    0x2718239: pop    r15
    0x271823b: ret
    0x271823c: mov    rbx,rax
    0x271823f: mov    rdi,r12
    0x2718242: call   1ef5e20 <eastl::vector<GameCore::CityPower::Reflection::RequiredPowerSource1, eastl::allocator>::~vector()@plt>
    0x2718247: jmp    271824c
    0x2718249: mov    rbx,rax
    0x271824c: mov    rdi,r15
    0x271824f: call   1f6c8a0 <eastl::vector<GameCore::CityPower::Reflection::TemporaryPowerSource1, eastl::allocator>::~vector()@plt>
    0x2718254: jmp    2718259
    0x2718256: mov    rbx,rax
    0x2718259: mov    rdi,r14
    0x271825c: call   1fa1b30 <eastl::vector<GameCore::CityPower::Reflection::FreePowerSource1, eastl::allocator>::~vector()@plt>
    0x2718261: mov    rdi,rbx
    0x2718264: call   1f76d40 <_Unwind_Resume@plt>
    */
    throw "TODO: reconstruct 0x27181f0";
}
// XP2 pending 0x2718470
GameCore::Cache::City::Power::Values::~Values() {
    /* XP2 assembly
    0x2718470: push   rbx
    0x2718471: mov    rbx,rdi
    0x2718474: lea    rdi,[rbx+0x70]
    0x2718478: call   1f30830 <eastl::vector<GameCore::CityPower::Reflection::GeneratedPowerSource1, eastl::allocator>::~vector()@plt>
    0x271847d: lea    rdi,[rbx+0x50]
    0x2718481: call   1ef5e20 <eastl::vector<GameCore::CityPower::Reflection::RequiredPowerSource1, eastl::allocator>::~vector()@plt>
    0x2718486: lea    rdi,[rbx+0x30]
    0x271848a: call   1f6c8a0 <eastl::vector<GameCore::CityPower::Reflection::TemporaryPowerSource1, eastl::allocator>::~vector()@plt>
    0x271848f: add    rbx,0x10
    0x2718493: mov    rdi,rbx
    0x2718496: pop    rbx
    0x2718497: jmp    1fa1b30 <eastl::vector<GameCore::CityPower::Reflection::FreePowerSource1, eastl::allocator>::~vector()@plt>
    */
    throw "TODO: reconstruct 0x2718470";
}
// XP2 pending 0x271d320
GameCore::Cache::City::Power::Values & GameCore::Cache::City::Power::Values::operator=(const GameCore::Cache::City::Power::Values &) {
    /* XP2 assembly
    0x271d320: push   r14
    0x271d322: push   rbx
    0x271d323: push   rax
    0x271d324: mov    rbx,rsi
    0x271d327: mov    r14,rdi
    0x271d32a: call   1f751c0 <GameCore::CityPower::Reflection::Variants1::operator=(GameCore::CityPower::Reflection::Variants1 const&)@plt>
    0x271d32f: lea    rdi,[r14+0x10]
    0x271d333: lea    rsi,[rbx+0x10]
    0x271d337: call   1f737f0 <eastl::vector<GameCore::CityPower::Reflection::FreePowerSource1, eastl::allocator>::operator=(eastl::vector<GameCore::CityPower::Reflection::FreePowerSource1, eastl::allocator> const&)@plt>
    0x271d33c: lea    rdi,[r14+0x30]
    0x271d340: lea    rsi,[rbx+0x30]
    0x271d344: call   1efe4d0 <eastl::vector<GameCore::CityPower::Reflection::TemporaryPowerSource1, eastl::allocator>::operator=(eastl::vector<GameCore::CityPower::Reflection::TemporaryPowerSource1, eastl::allocator> const&)@plt>
    0x271d349: lea    rdi,[r14+0x50]
    0x271d34d: lea    rsi,[rbx+0x50]
    0x271d351: call   1f5dac0 <eastl::vector<GameCore::CityPower::Reflection::RequiredPowerSource1, eastl::allocator>::operator=(eastl::vector<GameCore::CityPower::Reflection::RequiredPowerSource1, eastl::allocator> const&)@plt>
    0x271d356: lea    rdi,[r14+0x70]
    0x271d35a: add    rbx,0x70
    0x271d35e: mov    rsi,rbx
    0x271d361: call   1f83770 <eastl::vector<GameCore::CityPower::Reflection::GeneratedPowerSource1, eastl::allocator>::operator=(eastl::vector<GameCore::CityPower::Reflection::GeneratedPowerSource1, eastl::allocator> const&)@plt>
    0x271d366: mov    rax,r14
    0x271d369: add    rsp,0x8
    0x271d36d: pop    rbx
    0x271d36e: pop    r14
    0x271d370: ret
    */
    throw "TODO: reconstruct 0x271d320";
}
#endif // XP2 scaffold
