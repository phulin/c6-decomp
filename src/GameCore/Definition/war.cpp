#include "GameCore/Definition/war.hpp"

namespace GameCore::Definition {

// XP2 pending 0x221f5b0
void War::SetDescription(const char * description) {
    /* XP2 assembly
    0x221f5b0: push   r14
    0x221f5b2: push   rbx
    0x221f5b3: push   rax
    0x221f5b4: mov    rbx,rdi
    0x221f5b7: test   rsi,rsi
    0x221f5ba: je     221f5e6
    0x221f5bc: mov    r14,rsp
    0x221f5bf: mov    rdi,r14
    0x221f5c2: call   1f9cfb0 <String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0>::BasicT(char const*)@plt>
    0x221f5c7: add    rbx,0x28
    0x221f5cb: mov    rdi,rbx
    0x221f5ce: mov    rsi,r14
    0x221f5d1: call   1e20eb0 <GameCore::Optional<String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0> >::operator=(String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0> const&)@plt>
    0x221f5d6: mov    rdi,rsp
    0x221f5d9: call   1fb9720 <String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0>::~BasicT()@plt>
    0x221f5de: add    rsp,0x8
    0x221f5e2: pop    rbx
    0x221f5e3: pop    r14
    0x221f5e5: ret
    0x221f5e6: add    rbx,0x28
    0x221f5ea: mov    rdi,rbx
    0x221f5ed: add    rsp,0x8
    0x221f5f1: pop    rbx
    0x221f5f2: pop    r14
    0x221f5f4: jmp    1e16cd0 <GameCore::Optional<String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0> >::Clear()@plt>
    0x221f5f9: mov    rbx,rax
    0x221f5fc: mov    rdi,rsp
    0x221f5ff: call   1fb9720 <String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0>::~BasicT()@plt>
    0x221f604: mov    rdi,rbx
    0x221f607: call   1f76d40 <_Unwind_Resume@plt>
    */
    ::xp2::unimplemented(0x221f5b0);
}

// XP2 pending 0x221f610
void War::SetName(const char * name) {
    /* XP2 assembly
    0x221f610: push   r14
    0x221f612: push   rbx
    0x221f613: push   rax
    0x221f614: mov    rbx,rdi
    0x221f617: test   rsi,rsi
    0x221f61a: je     221f646
    0x221f61c: mov    r14,rsp
    0x221f61f: mov    rdi,r14
    0x221f622: call   1f9cfb0 <String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0>::BasicT(char const*)@plt>
    0x221f627: add    rbx,0x38
    0x221f62b: mov    rdi,rbx
    0x221f62e: mov    rsi,r14
    0x221f631: call   1e20eb0 <GameCore::Optional<String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0> >::operator=(String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0> const&)@plt>
    0x221f636: mov    rdi,rsp
    0x221f639: call   1fb9720 <String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0>::~BasicT()@plt>
    0x221f63e: add    rsp,0x8
    0x221f642: pop    rbx
    0x221f643: pop    r14
    0x221f645: ret
    0x221f646: add    rbx,0x38
    0x221f64a: mov    rdi,rbx
    0x221f64d: add    rsp,0x8
    0x221f651: pop    rbx
    0x221f652: pop    r14
    0x221f654: jmp    1e16cd0 <GameCore::Optional<String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0> >::Clear()@plt>
    0x221f659: mov    rbx,rax
    0x221f65c: mov    rdi,rsp
    0x221f65f: call   1fb9720 <String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0>::~BasicT()@plt>
    0x221f664: mov    rdi,rbx
    0x221f667: call   1f76d40 <_Unwind_Resume@plt>
    */
    ::xp2::unimplemented(0x221f610);
}

// XP2 pending 0x221f670
void War::SetWarType(const char * warType) {
    /* XP2 assembly
    0x221f670: push   r14
    0x221f672: push   rbx
    0x221f673: push   rax
    0x221f674: mov    rbx,rsi
    0x221f677: mov    r14,rdi
    0x221f67a: lea    rdi,[r14+0x20]
    0x221f67e: test   rbx,rbx
    0x221f681: je     221f695
    0x221f683: mov    rsi,rbx
    0x221f686: call   1e75a60 <String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0>::operator=(char const*)@plt>
    0x221f68b: mov    rdi,rbx
    0x221f68e: call   1f837f0 <GameCore::Utilities::MakeHash(char const*)@plt>
    0x221f693: jmp    221f69c
    0x221f695: call   1e500c0 <String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0>::Empty()@plt>
    0x221f69a: xor    eax,eax
    0x221f69c: mov    DWORD PTR [r14+0x18],eax
    0x221f6a0: add    rsp,0x8
    0x221f6a4: pop    rbx
    0x221f6a5: pop    r14
    0x221f6a7: ret
    */
    ::xp2::unimplemented(0x221f670);
}

// XP2 pending 0x22779e0
void War::Construct() {
    /* XP2 assembly
    0x22779e0: push   r15
    0x22779e2: push   r14
    0x22779e4: push   r12
    0x22779e6: push   rbx
    0x22779e7: push   rax
    0x22779e8: mov    rbx,rdi
    0x22779eb: call   1f00ce0 <GameCore::Definition::IProperties::IProperties()@plt>
    0x22779f0: mov    rax,QWORD PTR [rip+0x18991a1]        # 3b10b98 <vtable for GameCore::Definition::War+0xe8770>
    0x22779f7: add    rax,0x10
    0x22779fb: mov    QWORD PTR [rbx],rax
    0x22779fe: lea    r14,[rbx+0x20]
    0x2277a02: mov    rdi,r14
    0x2277a05: call   1f90560 <String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0>::BasicT()@plt>
    0x2277a0a: lea    r12,[rbx+0x28]
    0x2277a0e: mov    rdi,r12
    0x2277a11: call   1f511a0 <GameCore::Optional<String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0> >::Optional()@plt>
    0x2277a16: lea    rdi,[rbx+0x38]
    0x2277a1a: call   1f511a0 <GameCore::Optional<String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0> >::Optional()@plt>
    0x2277a1f: add    rsp,0x8
    0x2277a23: pop    rbx
    0x2277a24: pop    r12
    0x2277a26: pop    r14
    0x2277a28: pop    r15
    0x2277a2a: ret
    0x2277a2b: mov    r15,rax
    0x2277a2e: mov    rdi,r12
    0x2277a31: call   1effb90 <GameCore::Optional<String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0> >::~Optional()@plt>
    0x2277a36: jmp    2277a3b
    0x2277a38: mov    r15,rax
    0x2277a3b: mov    rdi,r14
    0x2277a3e: call   1fb9720 <String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0>::~BasicT()@plt>
    0x2277a43: jmp    2277a48
    0x2277a45: mov    r15,rax
    0x2277a48: mov    rdi,rbx
    0x2277a4b: call   1e50d80 <GameCore::Definition::IProperties::~IProperties()@plt>
    0x2277a50: mov    rdi,r15
    0x2277a53: call   1f76d40 <_Unwind_Resume@plt>
    */
    ::xp2::unimplemented(0x22779e0);
}

// XP2 pending 0x2277a60
void War::SetDatabaseRowId(int32_t rowId) {
    /* XP2 assembly
    0x2277a60: mov    DWORD PTR [rdi+0x10],esi
    0x2277a63: ret
    */
    ::xp2::unimplemented(0x2277a60);
}

// XP2 pending 0x2281df0
// XP2 pending 0x2281e30
void War::Destruct() {
    /* XP2 assembly
    0x2281df0: push   rbx
    0x2281df1: mov    rbx,rdi
    0x2281df4: mov    rax,QWORD PTR [rip+0x188ed9d]        # 3b10b98 <vtable for GameCore::Definition::War+0xe8770>
    0x2281dfb: add    rax,0x10
    0x2281dff: mov    QWORD PTR [rbx],rax
    0x2281e02: lea    rdi,[rbx+0x38]
    0x2281e06: call   1effb90 <GameCore::Optional<String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0> >::~Optional()@plt>
    0x2281e0b: lea    rdi,[rbx+0x28]
    0x2281e0f: call   1effb90 <GameCore::Optional<String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0> >::~Optional()@plt>
    0x2281e14: lea    rdi,[rbx+0x20]
    0x2281e18: call   1fb9720 <String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0>::~BasicT()@plt>
    0x2281e1d: mov    rdi,rbx
    0x2281e20: pop    rbx
    0x2281e21: jmp    1e50d80 <GameCore::Definition::IProperties::~IProperties()@plt>
    */
    /* XP2 assembly
    0x2281e30: push   rbx
    0x2281e31: mov    rbx,rdi
    0x2281e34: call   1f7fa60 <GameCore::Definition::War::~War()@plt>
    0x2281e39: mov    rdi,rbx
    0x2281e3c: pop    rbx
    0x2281e3d: jmp    1e79f60 <operator delete(void*)@plt>
    */
    ::xp2::unimplemented(0x2281df0);
}

// XP2 pending 0x2319130
void War::SetCollectionIndex(uint32_t index) {
    /* XP2 assembly
    0x2319130: mov    DWORD PTR [rdi+0x14],esi
    0x2319133: ret
    */
    ::xp2::unimplemented(0x2319130);
}

// XP2 pending 0x231f3e0
void War::ResolveProperties(Database::IDatabaseQuery1 * pQuery) {
    /* XP2 assembly
    0x231f3e0: push   r14
    0x231f3e2: push   rbx
    0x231f3e3: push   rax
    0x231f3e4: mov    r14,rsi
    0x231f3e7: mov    rbx,rdi
    0x231f3ea: call   1f52aa0 <GameCore::Definition::War::GetTypeName() const@plt>
    0x231f3ef: mov    rdi,rbx
    0x231f3f2: mov    rsi,r14
    0x231f3f5: mov    rdx,rax
    0x231f3f8: add    rsp,0x8
    0x231f3fc: pop    rbx
    0x231f3fd: pop    r14
    0x231f3ff: jmp    1ebf150 <GameCore::Definition::IProperties::_ResolveProperties(Database::IDatabaseQuery1*, char const*)@plt>
    */
    ::xp2::unimplemented(0x231f3e0);
}

// XP2 pending 0x231f410
const char * War::GetTypeName() const {
    /* XP2 assembly
    0x231f410: add    rdi,0x20
    0x231f414: jmp    1f94de0 <String::Base<(String::Encoding)0>::c_str() const@plt>
    */
    ::xp2::unimplemented(0x231f410);
}

// XP2 pending 0x295d020
uint32_t War::GetCollectionIndex() const {
    /* XP2 assembly
    0x295d020: mov    eax,DWORD PTR [rdi+0x14]
    0x295d023: ret
    */
    ::xp2::unimplemented(0x295d020);
}

} // namespace GameCore::Definition
