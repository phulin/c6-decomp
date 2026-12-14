#include "GameCore/Definition/loyalty_level.hpp"

namespace GameCore::Definition {

// XP2 pending 0x2201950
void LoyaltyLevel::SetDescription(const char * description) {
    /* XP2 assembly
    0x2201950: push   r14
    0x2201952: push   rbx
    0x2201953: push   rax
    0x2201954: mov    rbx,rdi
    0x2201957: test   rsi,rsi
    0x220195a: je     2201986
    0x220195c: mov    r14,rsp
    0x220195f: mov    rdi,r14
    0x2201962: call   1f9cfb0 <String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0>::BasicT(char const*)@plt>
    0x2201967: add    rbx,0x40
    0x220196b: mov    rdi,rbx
    0x220196e: mov    rsi,r14
    0x2201971: call   1e20eb0 <GameCore::Optional<String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0> >::operator=(String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0> const&)@plt>
    0x2201976: mov    rdi,rsp
    0x2201979: call   1fb9720 <String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0>::~BasicT()@plt>
    0x220197e: add    rsp,0x8
    0x2201982: pop    rbx
    0x2201983: pop    r14
    0x2201985: ret
    0x2201986: add    rbx,0x40
    0x220198a: mov    rdi,rbx
    0x220198d: add    rsp,0x8
    0x2201991: pop    rbx
    0x2201992: pop    r14
    0x2201994: jmp    1e16cd0 <GameCore::Optional<String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0> >::Clear()@plt>
    0x2201999: mov    rbx,rax
    0x220199c: mov    rdi,rsp
    0x220199f: call   1fb9720 <String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0>::~BasicT()@plt>
    0x22019a4: mov    rdi,rbx
    0x22019a7: call   1f76d40 <_Unwind_Resume@plt>
    */
    ::xp2::unimplemented(0x2201950);
}

// XP2 pending 0x22019b0
void LoyaltyLevel::SetLoyaltyLevelType(const char * loyaltyLevelType) {
    /* XP2 assembly
    0x22019b0: push   r14
    0x22019b2: push   rbx
    0x22019b3: push   rax
    0x22019b4: mov    rbx,rsi
    0x22019b7: mov    r14,rdi
    0x22019ba: lea    rdi,[r14+0x30]
    0x22019be: test   rbx,rbx
    0x22019c1: je     22019d5
    0x22019c3: mov    rsi,rbx
    0x22019c6: call   1e75a60 <String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0>::operator=(char const*)@plt>
    0x22019cb: mov    rdi,rbx
    0x22019ce: call   1f837f0 <GameCore::Utilities::MakeHash(char const*)@plt>
    0x22019d3: jmp    22019dc
    0x22019d5: call   1e500c0 <String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0>::Empty()@plt>
    0x22019da: xor    eax,eax
    0x22019dc: mov    DWORD PTR [r14+0x18],eax
    0x22019e0: add    rsp,0x8
    0x22019e4: pop    rbx
    0x22019e5: pop    r14
    0x22019e7: ret
    */
    ::xp2::unimplemented(0x22019b0);
}

// XP2 pending 0x22019f0
void LoyaltyLevel::SetName(const char * name) {
    /* XP2 assembly
    0x22019f0: add    rdi,0x38
    0x22019f4: test   rsi,rsi
    0x22019f7: je     22019fe
    0x22019f9: jmp    1e75a60 <String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0>::operator=(char const*)@plt>
    0x22019fe: jmp    1e500c0 <String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0>::Empty()@plt>
    */
    ::xp2::unimplemented(0x22019f0);
}

// XP2 pending 0x223e130
void LoyaltyLevel::Construct() {
    /* XP2 assembly
    0x223e130: push   r15
    0x223e132: push   r14
    0x223e134: push   r12
    0x223e136: push   rbx
    0x223e137: push   rax
    0x223e138: mov    rbx,rdi
    0x223e13b: call   1f00ce0 <GameCore::Definition::IProperties::IProperties()@plt>
    0x223e140: mov    rax,QWORD PTR [rip+0x18d0101]        # 3b0e248 <vtable for GameCore::Definition::LoyaltyLevel+0xe83a0>
    0x223e147: add    rax,0x10
    0x223e14b: mov    QWORD PTR [rbx],rax
    0x223e14e: lea    r14,[rbx+0x30]
    0x223e152: mov    rdi,r14
    0x223e155: call   1f90560 <String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0>::BasicT()@plt>
    0x223e15a: lea    r12,[rbx+0x38]
    0x223e15e: mov    rdi,r12
    0x223e161: call   1f90560 <String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0>::BasicT()@plt>
    0x223e166: lea    rdi,[rbx+0x40]
    0x223e16a: call   1f511a0 <GameCore::Optional<String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0> >::Optional()@plt>
    0x223e16f: add    rsp,0x8
    0x223e173: pop    rbx
    0x223e174: pop    r12
    0x223e176: pop    r14
    0x223e178: pop    r15
    0x223e17a: ret
    0x223e17b: mov    r15,rax
    0x223e17e: mov    rdi,r12
    0x223e181: call   1fb9720 <String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0>::~BasicT()@plt>
    0x223e186: jmp    223e18b
    0x223e188: mov    r15,rax
    0x223e18b: mov    rdi,r14
    0x223e18e: call   1fb9720 <String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0>::~BasicT()@plt>
    0x223e193: jmp    223e198
    0x223e195: mov    r15,rax
    0x223e198: mov    rdi,rbx
    0x223e19b: call   1e50d80 <GameCore::Definition::IProperties::~IProperties()@plt>
    0x223e1a0: mov    rdi,r15
    0x223e1a3: call   1f76d40 <_Unwind_Resume@plt>
    */
    ::xp2::unimplemented(0x223e130);
}

// XP2 pending 0x223e1b0
void LoyaltyLevel::SetDatabaseRowId(int32_t rowId) {
    /* XP2 assembly
    0x223e1b0: mov    DWORD PTR [rdi+0x10],esi
    0x223e1b3: ret
    */
    ::xp2::unimplemented(0x223e1b0);
}

// XP2 pending 0x223e1c0
void LoyaltyLevel::SetGrowthChange(float growthChange) {
    /* XP2 assembly
    0x223e1c0: movss  DWORD PTR [rdi+0x24],xmm0
    0x223e1c5: ret
    */
    ::xp2::unimplemented(0x223e1c0);
}

// XP2 pending 0x223e1d0
void LoyaltyLevel::SetIdentityChange(float identityChange) {
    /* XP2 assembly
    0x223e1d0: movss  DWORD PTR [rdi+0x28],xmm0
    0x223e1d5: ret
    */
    ::xp2::unimplemented(0x223e1d0);
}

// XP2 pending 0x223e1e0
void LoyaltyLevel::SetLoyaltyMax(int32_t loyaltyMax) {
    /* XP2 assembly
    0x223e1e0: mov    DWORD PTR [rdi+0x1c],esi
    0x223e1e3: ret
    */
    ::xp2::unimplemented(0x223e1e0);
}

// XP2 pending 0x223e1f0
void LoyaltyLevel::SetLoyaltyMin(int32_t loyaltyMin) {
    /* XP2 assembly
    0x223e1f0: mov    DWORD PTR [rdi+0x20],esi
    0x223e1f3: ret
    */
    ::xp2::unimplemented(0x223e1f0);
}

// XP2 pending 0x223e200
void LoyaltyLevel::SetYieldChange(float yieldChange) {
    /* XP2 assembly
    0x223e200: movss  DWORD PTR [rdi+0x2c],xmm0
    0x223e205: ret
    */
    ::xp2::unimplemented(0x223e200);
}

// XP2 pending 0x227dcd0
// XP2 pending 0x227dd10
void LoyaltyLevel::Destruct() {
    /* XP2 assembly
    0x227dcd0: push   rbx
    0x227dcd1: mov    rbx,rdi
    0x227dcd4: mov    rax,QWORD PTR [rip+0x189056d]        # 3b0e248 <vtable for GameCore::Definition::LoyaltyLevel+0xe83a0>
    0x227dcdb: add    rax,0x10
    0x227dcdf: mov    QWORD PTR [rbx],rax
    0x227dce2: lea    rdi,[rbx+0x40]
    0x227dce6: call   1effb90 <GameCore::Optional<String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0> >::~Optional()@plt>
    0x227dceb: lea    rdi,[rbx+0x38]
    0x227dcef: call   1fb9720 <String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0>::~BasicT()@plt>
    0x227dcf4: lea    rdi,[rbx+0x30]
    0x227dcf8: call   1fb9720 <String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0>::~BasicT()@plt>
    0x227dcfd: mov    rdi,rbx
    0x227dd00: pop    rbx
    0x227dd01: jmp    1e50d80 <GameCore::Definition::IProperties::~IProperties()@plt>
    */
    /* XP2 assembly
    0x227dd10: push   rbx
    0x227dd11: mov    rbx,rdi
    0x227dd14: call   1eed700 <GameCore::Definition::LoyaltyLevel::~LoyaltyLevel()@plt>
    0x227dd19: mov    rdi,rbx
    0x227dd1c: pop    rbx
    0x227dd1d: jmp    1e79f60 <operator delete(void*)@plt>
    */
    ::xp2::unimplemented(0x227dcd0);
}

// XP2 pending 0x22e35c0
void LoyaltyLevel::SetCollectionIndex(uint32_t index) {
    /* XP2 assembly
    0x22e35c0: mov    DWORD PTR [rdi+0x14],esi
    0x22e35c3: ret
    */
    ::xp2::unimplemented(0x22e35c0);
}

// XP2 pending 0x22e3af0
uint32_t LoyaltyLevel::GetTypeHash() const {
    /* XP2 assembly
    0x22e3af0: mov    eax,DWORD PTR [rdi+0x18]
    0x22e3af3: ret
    */
    ::xp2::unimplemented(0x22e3af0);
}

// XP2 pending 0x231cd80
void LoyaltyLevel::ResolveProperties(Database::IDatabaseQuery1 * pQuery) {
    /* XP2 assembly
    0x231cd80: push   r14
    0x231cd82: push   rbx
    0x231cd83: push   rax
    0x231cd84: mov    r14,rsi
    0x231cd87: mov    rbx,rdi
    0x231cd8a: call   1e30490 <GameCore::Definition::LoyaltyLevel::GetTypeName() const@plt>
    0x231cd8f: mov    rdi,rbx
    0x231cd92: mov    rsi,r14
    0x231cd95: mov    rdx,rax
    0x231cd98: add    rsp,0x8
    0x231cd9c: pop    rbx
    0x231cd9d: pop    r14
    0x231cd9f: jmp    1ebf150 <GameCore::Definition::IProperties::_ResolveProperties(Database::IDatabaseQuery1*, char const*)@plt>
    */
    ::xp2::unimplemented(0x231cd80);
}

// XP2 pending 0x231cdb0
const char * LoyaltyLevel::GetTypeName() const {
    /* XP2 assembly
    0x231cdb0: add    rdi,0x30
    0x231cdb4: jmp    1f94de0 <String::Base<(String::Encoding)0>::c_str() const@plt>
    */
    ::xp2::unimplemented(0x231cdb0);
}

} // namespace GameCore::Definition
