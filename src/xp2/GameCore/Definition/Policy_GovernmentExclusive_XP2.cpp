#include "xp2/GameCore/Definition/Policy_GovernmentExclusive_XP2.hpp"

namespace xp2::GameCore::Definition {

// XP2 pending 0x2205830
void Policy_GovernmentExclusive_XP2::SetGovernmentType(const char * governmentType) {
    /* XP2 assembly
    0x2205830: push   r14
    0x2205832: push   rbx
    0x2205833: push   rax
    0x2205834: mov    rbx,rdi
    0x2205837: test   rsi,rsi
    0x220583a: je     2205866
    0x220583c: mov    r14,rsp
    0x220583f: mov    rdi,r14
    0x2205842: call   1f9cfb0 <String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0>::BasicT(char const*)@plt>
    0x2205847: add    rbx,0x18
    0x220584b: mov    rdi,rbx
    0x220584e: mov    rsi,r14
    0x2205851: call   1e20eb0 <GameCore::Optional<String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0> >::operator=(String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0> const&)@plt>
    0x2205856: mov    rdi,rsp
    0x2205859: call   1fb9720 <String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0>::~BasicT()@plt>
    0x220585e: add    rsp,0x8
    0x2205862: pop    rbx
    0x2205863: pop    r14
    0x2205865: ret
    0x2205866: add    rbx,0x18
    0x220586a: mov    rdi,rbx
    0x220586d: add    rsp,0x8
    0x2205871: pop    rbx
    0x2205872: pop    r14
    0x2205874: jmp    1e16cd0 <GameCore::Optional<String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0> >::Clear()@plt>
    0x2205879: mov    rbx,rax
    0x220587c: mov    rdi,rsp
    0x220587f: call   1fb9720 <String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0>::~BasicT()@plt>
    0x2205884: mov    rdi,rbx
    0x2205887: call   1f76d40 <_Unwind_Resume@plt>
    */
    xp2::unimplemented(0x2205830);
}

// XP2 pending 0x2205890
void Policy_GovernmentExclusive_XP2::SetPolicyType(const char * policyType) {
    /* XP2 assembly
    0x2205890: push   r14
    0x2205892: push   rbx
    0x2205893: push   rax
    0x2205894: mov    rbx,rdi
    0x2205897: test   rsi,rsi
    0x220589a: je     22058c6
    0x220589c: mov    r14,rsp
    0x220589f: mov    rdi,r14
    0x22058a2: call   1f9cfb0 <String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0>::BasicT(char const*)@plt>
    0x22058a7: add    rbx,0x28
    0x22058ab: mov    rdi,rbx
    0x22058ae: mov    rsi,r14
    0x22058b1: call   1e20eb0 <GameCore::Optional<String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0> >::operator=(String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0> const&)@plt>
    0x22058b6: mov    rdi,rsp
    0x22058b9: call   1fb9720 <String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0>::~BasicT()@plt>
    0x22058be: add    rsp,0x8
    0x22058c2: pop    rbx
    0x22058c3: pop    r14
    0x22058c5: ret
    0x22058c6: add    rbx,0x28
    0x22058ca: mov    rdi,rbx
    0x22058cd: add    rsp,0x8
    0x22058d1: pop    rbx
    0x22058d2: pop    r14
    0x22058d4: jmp    1e16cd0 <GameCore::Optional<String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0> >::Clear()@plt>
    0x22058d9: mov    rbx,rax
    0x22058dc: mov    rdi,rsp
    0x22058df: call   1fb9720 <String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0>::~BasicT()@plt>
    0x22058e4: mov    rdi,rbx
    0x22058e7: call   1f76d40 <_Unwind_Resume@plt>
    */
    xp2::unimplemented(0x2205890);
}

// XP2 pending 0x2241c20
Policy_GovernmentExclusive_XP2::Policy_GovernmentExclusive_XP2() {
    /* XP2 assembly
    0x2241c20: push   r15
    0x2241c22: push   r14
    0x2241c24: push   rbx
    0x2241c25: mov    rbx,rdi
    0x2241c28: call   1f00ce0 <GameCore::Definition::IProperties::IProperties()@plt>
    0x2241c2d: mov    rax,QWORD PTR [rip+0x18c99dc]        # 3b0b610 <vtable for GameCore::Definition::Policy_GovernmentExclusive_XP2+0xe4ee8>
    0x2241c34: add    rax,0x10
    0x2241c38: mov    QWORD PTR [rbx],rax
    0x2241c3b: lea    r14,[rbx+0x18]
    0x2241c3f: mov    rdi,r14
    0x2241c42: call   1f511a0 <GameCore::Optional<String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0> >::Optional()@plt>
    0x2241c47: lea    rdi,[rbx+0x28]
    0x2241c4b: call   1f511a0 <GameCore::Optional<String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0> >::Optional()@plt>
    0x2241c50: pop    rbx
    0x2241c51: pop    r14
    0x2241c53: pop    r15
    0x2241c55: ret
    0x2241c56: mov    r15,rax
    0x2241c59: mov    rdi,r14
    0x2241c5c: call   1effb90 <GameCore::Optional<String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0> >::~Optional()@plt>
    0x2241c61: jmp    2241c66
    0x2241c63: mov    r15,rax
    0x2241c66: mov    rdi,rbx
    0x2241c69: call   1e50d80 <GameCore::Definition::IProperties::~IProperties()@plt>
    0x2241c6e: mov    rdi,r15
    0x2241c71: call   1f76d40 <_Unwind_Resume@plt>
    */
    xp2::unimplemented(0x2241c20);
}

// XP2 pending 0x2241c80
void Policy_GovernmentExclusive_XP2::SetDatabaseRowId(int32_t rowId) {
    /* XP2 assembly
    0x2241c80: mov    DWORD PTR [rdi+0x10],esi
    0x2241c83: ret
    */
    xp2::unimplemented(0x2241c80);
}

// XP2 pending 0x227e990
// XP2 pending 0x227e9c0
Policy_GovernmentExclusive_XP2::~Policy_GovernmentExclusive_XP2() {
    /* XP2 assembly
    0x227e990: push   rbx
    0x227e991: mov    rbx,rdi
    0x227e994: mov    rax,QWORD PTR [rip+0x188cc75]        # 3b0b610 <vtable for GameCore::Definition::Policy_GovernmentExclusive_XP2+0xe4ee8>
    0x227e99b: add    rax,0x10
    0x227e99f: mov    QWORD PTR [rbx],rax
    0x227e9a2: lea    rdi,[rbx+0x28]
    0x227e9a6: call   1effb90 <GameCore::Optional<String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0> >::~Optional()@plt>
    0x227e9ab: lea    rdi,[rbx+0x18]
    0x227e9af: call   1effb90 <GameCore::Optional<String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0> >::~Optional()@plt>
    0x227e9b4: mov    rdi,rbx
    0x227e9b7: pop    rbx
    0x227e9b8: jmp    1e50d80 <GameCore::Definition::IProperties::~IProperties()@plt>
    */
    /* XP2 assembly
    0x227e9c0: push   rbx
    0x227e9c1: mov    rbx,rdi
    0x227e9c4: call   1f40ea0 <GameCore::Definition::Policy_GovernmentExclusive_XP2::~Policy_GovernmentExclusive_XP2()@plt>
    0x227e9c9: mov    rdi,rbx
    0x227e9cc: pop    rbx
    0x227e9cd: jmp    1e79f60 <operator delete(void*)@plt>
    */
    xp2::unimplemented(0x227e990);
}

// XP2 pending 0x22f0010
void Policy_GovernmentExclusive_XP2::SetCollectionIndex(uint32_t index) {
    /* XP2 assembly
    0x22f0010: mov    DWORD PTR [rdi+0x14],esi
    0x22f0013: ret
    */
    xp2::unimplemented(0x22f0010);
}

// XP2 pending 0x231d4b0
void Policy_GovernmentExclusive_XP2::ResolveProperties(Database::IDatabaseQuery1 * db) {
    /* XP2 assembly
    0x231d4b0: ret
    */
    xp2::unimplemented(0x231d4b0);
}

} // namespace xp2::GameCore::Definition
