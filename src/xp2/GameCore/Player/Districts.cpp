#include "xp2/GameCore/Player/Districts.hpp"

namespace xp2::GameCore::Player {

// XP2 pending 0x20a11b0
xp2::Type<"RecycledIDContainer<GameCore::District::Instance, 8, 16>::const_iterator"> Districts::begin() const {
    /* XP2 assembly
    0x20a11b0: add    rdi,0xa0
    0x20a11b7: jmp    1f51270 <RecycledIDContainer<GameCore::District::Instance, 8u, 16u>::begin() const@plt>
    */
    xp2::unimplemented(0x20a11b0);
}

// XP2 pending 0x20a11c0
xp2::Type<"RecycledIDContainer<GameCore::District::Instance, 8, 16>::const_iterator"> Districts::end() const {
    /* XP2 assembly
    0x20a11c0: add    rdi,0xa0
    0x20a11c7: jmp    1e591f0 <RecycledIDContainer<GameCore::District::Instance, 8u, 16u>::end() const@plt>
    */
    xp2::unimplemented(0x20a11c0);
}

// XP2 pending 0x2ae08f0
Districts::~Districts() {
    /* XP2 assembly
    0x2ae08f0: push   r14
    0x2ae08f2: push   rbx
    0x2ae08f3: push   rax
    0x2ae08f4: mov    rbx,rdi
    0x2ae08f7: call   1f797c0 <GameCore::Player::Districts::Uninitialize()@plt>
    0x2ae08fc: lea    rdi,[rbx+0x2c8]
    0x2ae0903: call   1f408e0 <FAutoVariable<eastl::vector<GameCore::Player::DistrictUnlockCivic, eastl::allocator>, GameCore::Player::Districts>::~FAutoVariable()@plt>
    0x2ae0908: lea    rdi,[rbx+0x298]
    0x2ae090f: call   1fae0c0 <FAutoVariable<eastl::vector<GameCore::Player::DistrictUnlockTech, eastl::allocator>, GameCore::Player::Districts>::~FAutoVariable()@plt>
    0x2ae0914: lea    rdi,[rbx+0x268]
    0x2ae091b: call   1f9ab00 <FAutoVariable<eastl::vector<GameCore::Player::DistrictAndBuildingsCreateUnitWithAbilityByClass, eastl::allocator>, GameCore::Player::Districts>::~FAutoVariable()@plt>
    0x2ae0920: lea    rdi,[rbx+0x238]
    0x2ae0927: call   1ea23c0 <FAutoVariable<eastl::vector<GameCore::Player::DistrictCreateUnit, eastl::allocator>, GameCore::Player::Districts>::~FAutoVariable()@plt>
    0x2ae092c: lea    rdi,[rbx+0x208]
    0x2ae0933: call   1e82520 <FAutoVariable<eastl::vector<GameCore::Player::DistrictCreateYield, eastl::allocator>, GameCore::Player::Districts>::~FAutoVariable()@plt>
    0x2ae0938: lea    rdi,[rbx+0x1e0]
    0x2ae093f: call   1ed60b0 <FAutoVariable<Types::Vector<GameCore::DistrictTypes, Types::LinearAlloc::Default<1u, 0u> >, GameCore::Player::Districts>::~FAutoVariable()@plt>
    0x2ae0944: lea    rdi,[rbx+0x1b8]
    0x2ae094b: call   1fae490 <FAutoVariable<Types::Vector<int, Types::LinearAlloc::Default<1u, 0u> >, GameCore::Player::Districts>::~FAutoVariable()@plt>
    0x2ae0950: lea    rdi,[rbx+0x190]
    0x2ae0957: call   1fae490 <FAutoVariable<Types::Vector<int, Types::LinearAlloc::Default<1u, 0u> >, GameCore::Player::Districts>::~FAutoVariable()@plt>
    0x2ae095c: lea    rdi,[rbx+0x168]
    0x2ae0963: call   1fae490 <FAutoVariable<Types::Vector<int, Types::LinearAlloc::Default<1u, 0u> >, GameCore::Player::Districts>::~FAutoVariable()@plt>
    0x2ae0968: lea    rdi,[rbx+0x140]
    0x2ae096f: call   1fae490 <FAutoVariable<Types::Vector<int, Types::LinearAlloc::Default<1u, 0u> >, GameCore::Player::Districts>::~FAutoVariable()@plt>
    0x2ae0974: lea    rdi,[rbx+0x118]
    0x2ae097b: call   1fae490 <FAutoVariable<Types::Vector<int, Types::LinearAlloc::Default<1u, 0u> >, GameCore::Player::Districts>::~FAutoVariable()@plt>
    0x2ae0980: lea    rdi,[rbx+0x100]
    0x2ae0987: call   1e2f170 <FAutoVariable<int, GameCore::Player::Districts>::~FAutoVariable()@plt>
    0x2ae098c: lea    rdi,[rbx+0xe8]
    0x2ae0993: call   1e2f170 <FAutoVariable<int, GameCore::Player::Districts>::~FAutoVariable()@plt>
    0x2ae0998: lea    rdi,[rbx+0xa0]
    0x2ae099f: call   1ecb260 <RecycledIDContainer<GameCore::District::Instance, 8u, 16u>::~RecycledIDContainer()@plt>
    0x2ae09a4: lea    rdi,[rbx+0x98]
    0x2ae09ab: call   1fb8200 <GameCore::ParentPtr<GameCore::Player::Instance>::~ParentPtr()@plt>
    0x2ae09b0: mov    rdi,rbx
    0x2ae09b3: add    rsp,0x8
    0x2ae09b7: pop    rbx
    0x2ae09b8: pop    r14
    0x2ae09ba: jmp    1eaae70 <FAutoArchive::~FAutoArchive()@plt>
    0x2ae09bf: mov    r14,rax
    0x2ae09c2: lea    rdi,[rbx+0x2c8]
    0x2ae09c9: call   1f408e0 <FAutoVariable<eastl::vector<GameCore::Player::DistrictUnlockCivic, eastl::allocator>, GameCore::Player::Districts>::~FAutoVariable()@plt>
    0x2ae09ce: lea    rdi,[rbx+0x298]
    0x2ae09d5: call   1fae0c0 <FAutoVariable<eastl::vector<GameCore::Player::DistrictUnlockTech, eastl::allocator>, GameCore::Player::Districts>::~FAutoVariable()@plt>
    0x2ae09da: lea    rdi,[rbx+0x268]
    0x2ae09e1: call   1f9ab00 <FAutoVariable<eastl::vector<GameCore::Player::DistrictAndBuildingsCreateUnitWithAbilityByClass, eastl::allocator>, GameCore::Player::Districts>::~FAutoVariable()@plt>
    0x2ae09e6: lea    rdi,[rbx+0x238]
    0x2ae09ed: call   1ea23c0 <FAutoVariable<eastl::vector<GameCore::Player::DistrictCreateUnit, eastl::allocator>, GameCore::Player::Districts>::~FAutoVariable()@plt>
    0x2ae09f2: lea    rdi,[rbx+0x208]
    0x2ae09f9: call   1e82520 <FAutoVariable<eastl::vector<GameCore::Player::DistrictCreateYield, eastl::allocator>, GameCore::Player::Districts>::~FAutoVariable()@plt>
    0x2ae09fe: lea    rdi,[rbx+0x1e0]
    0x2ae0a05: call   1ed60b0 <FAutoVariable<Types::Vector<GameCore::DistrictTypes, Types::LinearAlloc::Default<1u, 0u> >, GameCore::Player::Districts>::~FAutoVariable()@plt>
    0x2ae0a0a: lea    rdi,[rbx+0x1b8]
    0x2ae0a11: call   1fae490 <FAutoVariable<Types::Vector<int, Types::LinearAlloc::Default<1u, 0u> >, GameCore::Player::Districts>::~FAutoVariable()@plt>
    0x2ae0a16: lea    rdi,[rbx+0x190]
    0x2ae0a1d: call   1fae490 <FAutoVariable<Types::Vector<int, Types::LinearAlloc::Default<1u, 0u> >, GameCore::Player::Districts>::~FAutoVariable()@plt>
    0x2ae0a22: lea    rdi,[rbx+0x168]
    0x2ae0a29: call   1fae490 <FAutoVariable<Types::Vector<int, Types::LinearAlloc::Default<1u, 0u> >, GameCore::Player::Districts>::~FAutoVariable()@plt>
    0x2ae0a2e: lea    rdi,[rbx+0x140]
    0x2ae0a35: call   1fae490 <FAutoVariable<Types::Vector<int, Types::LinearAlloc::Default<1u, 0u> >, GameCore::Player::Districts>::~FAutoVariable()@plt>
    0x2ae0a3a: lea    rdi,[rbx+0x118]
    0x2ae0a41: call   1fae490 <FAutoVariable<Types::Vector<int, Types::LinearAlloc::Default<1u, 0u> >, GameCore::Player::Districts>::~FAutoVariable()@plt>
    0x2ae0a46: lea    rdi,[rbx+0x100]
    0x2ae0a4d: call   1e2f170 <FAutoVariable<int, GameCore::Player::Districts>::~FAutoVariable()@plt>
    0x2ae0a52: lea    rdi,[rbx+0xe8]
    0x2ae0a59: call   1e2f170 <FAutoVariable<int, GameCore::Player::Districts>::~FAutoVariable()@plt>
    0x2ae0a5e: lea    rdi,[rbx+0xa0]
    0x2ae0a65: call   1ecb260 <RecycledIDContainer<GameCore::District::Instance, 8u, 16u>::~RecycledIDContainer()@plt>
    0x2ae0a6a: lea    rdi,[rbx+0x98]
    0x2ae0a71: call   1fb8200 <GameCore::ParentPtr<GameCore::Player::Instance>::~ParentPtr()@plt>
    0x2ae0a76: mov    rdi,rbx
    0x2ae0a79: call   1eaae70 <FAutoArchive::~FAutoArchive()@plt>
    0x2ae0a7e: mov    rdi,r14
    0x2ae0a81: call   1fcd1f0 <__clang_call_terminate>
    */
    xp2::unimplemented(0x2ae08f0);
}

// XP2 pending 0x2ae1960
int Districts::GetDistrictCreationYield(GameCore::YieldTypes & eYield, GameCore::DistrictTypes eDistrict, const GameCore::Map::Plot::Instance * pkPlot) const {
    /* XP2 assembly
    0x2ae1960: push   rbp
    0x2ae1961: push   r15
    0x2ae1963: push   r14
    0x2ae1965: push   r13
    0x2ae1967: push   r12
    0x2ae1969: push   rbx
    0x2ae196a: push   rax
    0x2ae196b: mov    r15,rcx
    0x2ae196e: mov    r13d,edx
    0x2ae1971: mov    r14,rsi
    0x2ae1974: mov    rbx,rdi
    0x2ae1977: mov    rdi,r15
    0x2ae197a: call   1fb8ff8 <GameCore::Map::Plot::Instance::GetImprovementType() const@plt>
    0x2ae197f: mov    r12d,eax
    0x2ae1982: mov    DWORD PTR [r14],0xffffffff
    0x2ae1989: add    rbx,0x218
    0x2ae1990: mov    rdi,rbx
    0x2ae1993: call   1e06580 <eastl::vector<GameCore::Player::DistrictCreateYield, eastl::allocator>::begin() const@plt>
    0x2ae1998: mov    rbp,rax
    0x2ae199b: mov    rdi,rbx
    0x2ae199e: call   1e831d0 <eastl::vector<GameCore::Player::DistrictCreateYield, eastl::allocator>::end() const@plt>
    0x2ae19a3: cmp    rbp,rax
    0x2ae19a6: je     2ae19f5
    0x2ae19a8: nop    DWORD PTR [rax+rax*1+0x0]
    0x2ae19b0: cmp    DWORD PTR [rbp+0x0],r13d
    0x2ae19b4: jne    2ae19e4
    0x2ae19b6: cmp    BYTE PTR [rbp+0xd],0x0
    0x2ae19ba: je     2ae19c2
    0x2ae19bc: cmp    r12d,DWORD PTR [rbp+0x10]
    0x2ae19c0: jne    2ae19e4
    0x2ae19c2: cmp    BYTE PTR [rbp+0xc],0x0
    0x2ae19c6: je     2ae19d7
    0x2ae19c8: mov    rax,QWORD PTR [r15]
    0x2ae19cb: mov    rdi,r15
    0x2ae19ce: call   QWORD PTR [rax+0x30]
    0x2ae19d1: test   eax,eax
    0x2ae19d3: jg     2ae19dc
    0x2ae19d5: jmp    2ae19e4
    0x2ae19d7: mov    eax,0x1
    0x2ae19dc: imul   eax,DWORD PTR [rbp+0x8]
    0x2ae19e0: test   eax,eax
    0x2ae19e2: jg     2ae1a06
    0x2ae19e4: add    rbp,0x14
    0x2ae19e8: mov    rdi,rbx
    0x2ae19eb: call   1e831d0 <eastl::vector<GameCore::Player::DistrictCreateYield, eastl::allocator>::end() const@plt>
    0x2ae19f0: cmp    rbp,rax
    0x2ae19f3: jne    2ae19b0
    0x2ae19f5: xor    eax,eax
    0x2ae19f7: add    rsp,0x8
    0x2ae19fb: pop    rbx
    0x2ae19fc: pop    r12
    0x2ae19fe: pop    r13
    0x2ae1a00: pop    r14
    0x2ae1a02: pop    r15
    0x2ae1a04: pop    rbp
    0x2ae1a05: ret
    0x2ae1a06: mov    ecx,DWORD PTR [rbp+0x4]
    0x2ae1a09: mov    DWORD PTR [r14],ecx
    0x2ae1a0c: jmp    2ae19f7
    */
    xp2::unimplemented(0x2ae1960);
}

// XP2 pending 0x2ae21f0
xp2::Type<"AutoVariableString"> Districts::toString() const {
    /* XP2 assembly
    0x2ae21f0: push   r14
    0x2ae21f2: push   rbx
    0x2ae21f3: push   rax
    0x2ae21f4: mov    r14,rsi
    0x2ae21f7: mov    rbx,rdi
    0x2ae21fa: call   1e9e2c0 <AutoVariableString::AutoVariableString()@plt>
    0x2ae21ff: lea    rsi,[rip+0x47b798]        # 2f5d99e <RecycledIDContainerVersion_Current+0x216>
    0x2ae2206: mov    rdi,rbx
    0x2ae2209: call   1e81790 <eastl::basic_string<char, eastl::allocator>::operator+=(char const*)@plt>
    0x2ae220e: add    r14,0x1e0
    0x2ae2215: mov    rdi,rbx
    0x2ae2218: mov    rsi,r14
    0x2ae221b: call   1e5d7d0 <AutoVariableString& operator<< <Types::Vector<GameCore::DistrictTypes, Types::LinearAlloc::Default<1u, 0u> >, GameCore::Player::Districts>(AutoVariableString&, FAutoVariable<Types::Vector<GameCore::DistrictTypes, Types::LinearAlloc::Default<1u, 0u> >, GameCore::Player::Districts> const&)@plt>
    0x2ae2220: mov    rax,rbx
    0x2ae2223: add    rsp,0x8
    0x2ae2227: pop    rbx
    0x2ae2228: pop    r14
    0x2ae222a: ret
    0x2ae222b: mov    r14,rax
    0x2ae222e: mov    rdi,rbx
    0x2ae2231: call   1f14350 <eastl::basic_string<char, eastl::allocator>::~basic_string()@plt>
    0x2ae2236: mov    rdi,r14
    0x2ae2239: call   1f76d40 <_Unwind_Resume@plt>
    */
    xp2::unimplemented(0x2ae21f0);
}

// XP2 pending 0x2ae22b0
GameCore::CivicTypes Districts::FindDistrictUnlockModifiedCivic(GameCore::DistrictTypes eDistrict) const {
    /* XP2 assembly
    0x2ae22b0: push   rbp
    0x2ae22b1: push   r14
    0x2ae22b3: push   rbx
    0x2ae22b4: mov    ebp,esi
    0x2ae22b6: mov    r14,rdi
    0x2ae22b9: add    r14,0x2d8
    0x2ae22c0: mov    rdi,r14
    0x2ae22c3: call   1f83c10 <eastl::vector<GameCore::Player::DistrictUnlockCivic, eastl::allocator>::begin() const@plt>
    0x2ae22c8: mov    rbx,rax
    0x2ae22cb: mov    rdi,r14
    0x2ae22ce: call   1eda7c0 <eastl::vector<GameCore::Player::DistrictUnlockCivic, eastl::allocator>::end() const@plt>
    0x2ae22d3: mov    rcx,rax
    0x2ae22d6: mov    eax,0xffffffff
    0x2ae22db: cmp    rbx,rcx
    0x2ae22de: je     2ae22f2
    0x2ae22e0: cmp    DWORD PTR [rbx],ebp
    0x2ae22e2: je     2ae22ef
    0x2ae22e4: add    rbx,0x8
    0x2ae22e8: cmp    rcx,rbx
    0x2ae22eb: jne    2ae22e0
    0x2ae22ed: jmp    2ae22f2
    0x2ae22ef: mov    eax,DWORD PTR [rbx+0x4]
    0x2ae22f2: pop    rbx
    0x2ae22f3: pop    r14
    0x2ae22f5: pop    rbp
    0x2ae22f6: ret
    */
    xp2::unimplemented(0x2ae22b0);
}

// XP2 pending 0x2ae23c0
GameCore::TechTypes Districts::FindDistrictUnlockModifiedTech(GameCore::DistrictTypes eDistrict) const {
    /* XP2 assembly
    0x2ae23c0: push   rbp
    0x2ae23c1: push   r14
    0x2ae23c3: push   rbx
    0x2ae23c4: mov    ebp,esi
    0x2ae23c6: mov    r14,rdi
    0x2ae23c9: add    r14,0x2a8
    0x2ae23d0: mov    rdi,r14
    0x2ae23d3: call   1f09410 <eastl::vector<GameCore::Player::DistrictUnlockTech, eastl::allocator>::begin() const@plt>
    0x2ae23d8: mov    rbx,rax
    0x2ae23db: mov    rdi,r14
    0x2ae23de: call   1e01100 <eastl::vector<GameCore::Player::DistrictUnlockTech, eastl::allocator>::end() const@plt>
    0x2ae23e3: mov    rcx,rax
    0x2ae23e6: mov    eax,0xffffffff
    0x2ae23eb: cmp    rbx,rcx
    0x2ae23ee: je     2ae2402
    0x2ae23f0: cmp    DWORD PTR [rbx],ebp
    0x2ae23f2: je     2ae23ff
    0x2ae23f4: add    rbx,0x8
    0x2ae23f8: cmp    rcx,rbx
    0x2ae23fb: jne    2ae23f0
    0x2ae23fd: jmp    2ae2402
    0x2ae23ff: mov    eax,DWORD PTR [rbx+0x4]
    0x2ae2402: pop    rbx
    0x2ae2403: pop    r14
    0x2ae2405: pop    rbp
    0x2ae2406: ret
    */
    xp2::unimplemented(0x2ae23c0);
}

// XP2 pending 0x2ae2460
GameCore::IDType Districts::FindCityConstructing(GameCore::DistrictTypes eDistrict) {
    /* XP2 assembly
    0x2ae2460: push   rbp
    0x2ae2461: push   r15
    0x2ae2463: push   r14
    0x2ae2465: push   rbx
    0x2ae2466: sub    rsp,0x18
    0x2ae246a: mov    r14d,esi
    0x2ae246d: mov    rbx,rdi
    0x2ae2470: add    rbx,0xa0
    0x2ae2477: mov    rdi,rbx
    0x2ae247a: call   1e6a8d0 <RecycledIDContainer<GameCore::District::Instance, 8u, 16u>::Begin()@plt>
    0x2ae247f: mov    QWORD PTR [rsp+0x10],rax
    0x2ae2484: mov    rdi,rbx
    0x2ae2487: call   1f8a2b0 <RecycledIDContainer<GameCore::District::Instance, 8u, 16u>::End()@plt>
    0x2ae248c: mov    QWORD PTR [rsp+0x8],rax
    0x2ae2491: lea    rdi,[rsp+0x10]
    0x2ae2496: lea    rsi,[rsp+0x8]
    0x2ae249b: call   1e43a70 <RecycledIDContainer<GameCore::District::Instance, 8u, 16u>::iterator::operator!=(RecycledIDContainer<GameCore::District::Instance, 8u, 16u>::iterator const&)@plt>
    0x2ae24a0: test   al,al
    0x2ae24a2: je     2ae24ff
    0x2ae24a4: lea    rbp,[rsp+0x10]
    0x2ae24a9: lea    r15,[rsp+0x8]
    0x2ae24ae: xchg   ax,ax
    0x2ae24b0: mov    rdi,rbp
    0x2ae24b3: call   1e58ba0 <RecycledIDContainer<GameCore::District::Instance, 8u, 16u>::iterator::operator->()@plt>
    0x2ae24b8: mov    rdi,rax
    0x2ae24bb: call   1fb92a0 <GameCore::District::Instance::GetType() const@plt>
    0x2ae24c0: cmp    eax,r14d
    0x2ae24c3: jne    2ae24d9
    0x2ae24c5: mov    rdi,rbp
    0x2ae24c8: call   1e58ba0 <RecycledIDContainer<GameCore::District::Instance, 8u, 16u>::iterator::operator->()@plt>
    0x2ae24cd: mov    rdi,rax
    0x2ae24d0: call   1fb8ee8 <GameCore::District::Instance::IsComplete() const@plt>
    0x2ae24d5: test   al,al
    0x2ae24d7: je     2ae250f
    0x2ae24d9: xor    esi,esi
    0x2ae24db: mov    rdi,rbp
    0x2ae24de: call   1e093a0 <RecycledIDContainer<GameCore::District::Instance, 8u, 16u>::iterator::operator++(int)@plt>
    0x2ae24e3: mov    rdi,rbx
    0x2ae24e6: call   1f8a2b0 <RecycledIDContainer<GameCore::District::Instance, 8u, 16u>::End()@plt>
    0x2ae24eb: mov    QWORD PTR [rsp+0x8],rax
    0x2ae24f0: mov    rdi,rbp
    0x2ae24f3: mov    rsi,r15
    0x2ae24f6: call   1e43a70 <RecycledIDContainer<GameCore::District::Instance, 8u, 16u>::iterator::operator!=(RecycledIDContainer<GameCore::District::Instance, 8u, 16u>::iterator const&)@plt>
    0x2ae24fb: test   al,al
    0x2ae24fd: jne    2ae24b0
    0x2ae24ff: mov    eax,0xffffffff
    0x2ae2504: add    rsp,0x18
    0x2ae2508: pop    rbx
    0x2ae2509: pop    r14
    0x2ae250b: pop    r15
    0x2ae250d: pop    rbp
    0x2ae250e: ret
    0x2ae250f: lea    rdi,[rsp+0x10]
    0x2ae2514: call   1e58ba0 <RecycledIDContainer<GameCore::District::Instance, 8u, 16u>::iterator::operator->()@plt>
    0x2ae2519: mov    rdi,rax
    0x2ae251c: call   1f66ec0 <GameCore::District::Instance::GetCityID() const@plt>
    0x2ae2521: jmp    2ae2504
    */
    xp2::unimplemented(0x2ae2460);
}

// XP2 pending 0x2c8f590
xp2::Type<"RecycledIDContainer<GameCore::District::Instance, 8, 16>::iterator"> Districts::Begin() {
    /* XP2 assembly
    0x2c8f590: add    rdi,0xa0
    0x2c8f597: jmp    1e6a8d0 <RecycledIDContainer<GameCore::District::Instance, 8u, 16u>::Begin()@plt>
    */
    xp2::unimplemented(0x2c8f590);
}

// XP2 pending 0x2c8f5d0
xp2::Type<"RecycledIDContainer<GameCore::District::Instance, 8, 16>::iterator"> Districts::End() {
    /* XP2 assembly
    0x2c8f5d0: add    rdi,0xa0
    0x2c8f5d7: jmp    1f8a2b0 <RecycledIDContainer<GameCore::District::Instance, 8u, 16u>::End()@plt>
    */
    xp2::unimplemented(0x2c8f5d0);
}

} // namespace xp2::GameCore::Player
