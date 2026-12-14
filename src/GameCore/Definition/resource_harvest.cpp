#include "GameCore/Definition/resource_harvest.hpp"

namespace GameCore::Definition {

// XP2 pending 0x21d6810
const GameCore::Definition::Yield * Resource_Harvest::GetYieldReference() const {
    /* XP2 assembly
    0x21d6810: mov    rax,QWORD PTR [rdi+0x48]
    0x21d6814: ret
    */
    ::xp2::unimplemented(0x21d6810);
}

// XP2 pending 0x2215dc0
void Resource_Harvest::SetPrereqTech(const char * prereqTech) {
    /* XP2 assembly
    0x2215dc0: push   r14
    0x2215dc2: push   rbx
    0x2215dc3: push   rax
    0x2215dc4: mov    rbx,rdi
    0x2215dc7: test   rsi,rsi
    0x2215dca: je     2215df6
    0x2215dcc: mov    r14,rsp
    0x2215dcf: mov    rdi,r14
    0x2215dd2: call   1f9cfb0 <String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0>::BasicT(char const*)@plt>
    0x2215dd7: add    rbx,0x30
    0x2215ddb: mov    rdi,rbx
    0x2215dde: mov    rsi,r14
    0x2215de1: call   1e20eb0 <GameCore::Optional<String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0> >::operator=(String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0> const&)@plt>
    0x2215de6: mov    rdi,rsp
    0x2215de9: call   1fb9720 <String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0>::~BasicT()@plt>
    0x2215dee: add    rsp,0x8
    0x2215df2: pop    rbx
    0x2215df3: pop    r14
    0x2215df5: ret
    0x2215df6: add    rbx,0x30
    0x2215dfa: mov    rdi,rbx
    0x2215dfd: add    rsp,0x8
    0x2215e01: pop    rbx
    0x2215e02: pop    r14
    0x2215e04: jmp    1e16cd0 <GameCore::Optional<String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0> >::Clear()@plt>
    0x2215e09: mov    rbx,rax
    0x2215e0c: mov    rdi,rsp
    0x2215e0f: call   1fb9720 <String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0>::~BasicT()@plt>
    0x2215e14: mov    rdi,rbx
    0x2215e17: call   1f76d40 <_Unwind_Resume@plt>
    */
    ::xp2::unimplemented(0x2215dc0);
}

// XP2 pending 0x2215e20
void Resource_Harvest::SetResourceType(const char * resourceType) {
    /* XP2 assembly
    0x2215e20: add    rdi,0x20
    0x2215e24: test   rsi,rsi
    0x2215e27: je     2215e2e
    0x2215e29: jmp    1e75a60 <String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0>::operator=(char const*)@plt>
    0x2215e2e: jmp    1e500c0 <String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0>::Empty()@plt>
    */
    ::xp2::unimplemented(0x2215e20);
}

// XP2 pending 0x2215e40
void Resource_Harvest::SetYieldType(const char * yieldType) {
    /* XP2 assembly
    0x2215e40: push   r14
    0x2215e42: push   rbx
    0x2215e43: push   rax
    0x2215e44: mov    rbx,rsi
    0x2215e47: mov    r14,rdi
    0x2215e4a: lea    rdi,[r14+0x28]
    0x2215e4e: test   rbx,rbx
    0x2215e51: je     2215e65
    0x2215e53: mov    rsi,rbx
    0x2215e56: call   1e75a60 <String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0>::operator=(char const*)@plt>
    0x2215e5b: mov    rdi,rbx
    0x2215e5e: call   1f837f0 <GameCore::Utilities::MakeHash(char const*)@plt>
    0x2215e63: jmp    2215e6c
    0x2215e65: call   1e500c0 <String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0>::Empty()@plt>
    0x2215e6a: xor    eax,eax
    0x2215e6c: mov    DWORD PTR [r14+0x18],eax
    0x2215e70: add    rsp,0x8
    0x2215e74: pop    rbx
    0x2215e75: pop    r14
    0x2215e77: ret
    */
    ::xp2::unimplemented(0x2215e40);
}

// XP2 pending 0x226c960
void Resource_Harvest::Construct() {
    /* XP2 assembly
    0x226c960: push   r15
    0x226c962: push   r14
    0x226c964: push   r12
    0x226c966: push   rbx
    0x226c967: push   rax
    0x226c968: mov    rbx,rdi
    0x226c96b: call   1f00ce0 <GameCore::Definition::IProperties::IProperties()@plt>
    0x226c970: mov    rax,QWORD PTR [rip+0x18a8661]        # 3b14fd8 <vtable for GameCore::Definition::Resource_Harvest+0xeddb0>
    0x226c977: add    rax,0x10
    0x226c97b: mov    QWORD PTR [rbx],rax
    0x226c97e: lea    r14,[rbx+0x20]
    0x226c982: mov    rdi,r14
    0x226c985: call   1f90560 <String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0>::BasicT()@plt>
    0x226c98a: lea    r12,[rbx+0x28]
    0x226c98e: mov    rdi,r12
    0x226c991: call   1f90560 <String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0>::BasicT()@plt>
    0x226c996: lea    rdi,[rbx+0x30]
    0x226c99a: call   1f511a0 <GameCore::Optional<String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0> >::Optional()@plt>
    0x226c99f: add    rsp,0x8
    0x226c9a3: pop    rbx
    0x226c9a4: pop    r12
    0x226c9a6: pop    r14
    0x226c9a8: pop    r15
    0x226c9aa: ret
    0x226c9ab: mov    r15,rax
    0x226c9ae: mov    rdi,r12
    0x226c9b1: call   1fb9720 <String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0>::~BasicT()@plt>
    0x226c9b6: jmp    226c9bb
    0x226c9b8: mov    r15,rax
    0x226c9bb: mov    rdi,r14
    0x226c9be: call   1fb9720 <String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0>::~BasicT()@plt>
    0x226c9c3: jmp    226c9c8
    0x226c9c5: mov    r15,rax
    0x226c9c8: mov    rdi,rbx
    0x226c9cb: call   1e50d80 <GameCore::Definition::IProperties::~IProperties()@plt>
    0x226c9d0: mov    rdi,r15
    0x226c9d3: call   1f76d40 <_Unwind_Resume@plt>
    */
    ::xp2::unimplemented(0x226c960);
}

// XP2 pending 0x226c9e0
void Resource_Harvest::SetDatabaseRowId(int32_t rowId) {
    /* XP2 assembly
    0x226c9e0: mov    DWORD PTR [rdi+0x10],esi
    0x226c9e3: ret
    */
    ::xp2::unimplemented(0x226c9e0);
}

// XP2 pending 0x226c9f0
void Resource_Harvest::SetAmount(int32_t amount) {
    /* XP2 assembly
    0x226c9f0: mov    DWORD PTR [rdi+0x1c],esi
    0x226c9f3: ret
    */
    ::xp2::unimplemented(0x226c9f0);
}

// XP2 pending 0x227fe40
// XP2 pending 0x227fe80
void Resource_Harvest::Destruct() {
    /* XP2 assembly
    0x227fe40: push   rbx
    0x227fe41: mov    rbx,rdi
    0x227fe44: mov    rax,QWORD PTR [rip+0x189518d]        # 3b14fd8 <vtable for GameCore::Definition::Resource_Harvest+0xeddb0>
    0x227fe4b: add    rax,0x10
    0x227fe4f: mov    QWORD PTR [rbx],rax
    0x227fe52: lea    rdi,[rbx+0x30]
    0x227fe56: call   1effb90 <GameCore::Optional<String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0> >::~Optional()@plt>
    0x227fe5b: lea    rdi,[rbx+0x28]
    0x227fe5f: call   1fb9720 <String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0>::~BasicT()@plt>
    0x227fe64: lea    rdi,[rbx+0x20]
    0x227fe68: call   1fb9720 <String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0>::~BasicT()@plt>
    0x227fe6d: mov    rdi,rbx
    0x227fe70: pop    rbx
    0x227fe71: jmp    1e50d80 <GameCore::Definition::IProperties::~IProperties()@plt>
    */
    /* XP2 assembly
    0x227fe80: push   rbx
    0x227fe81: mov    rbx,rdi
    0x227fe84: call   1f9af30 <GameCore::Definition::Resource_Harvest::~Resource_Harvest()@plt>
    0x227fe89: mov    rdi,rbx
    0x227fe8c: pop    rbx
    0x227fe8d: jmp    1e79f60 <operator delete(void*)@plt>
    */
    ::xp2::unimplemented(0x227fe40);
}

// XP2 pending 0x22fe7f0
void Resource_Harvest::SetCollectionIndex(uint32_t index) {
    /* XP2 assembly
    0x22fe7f0: mov    DWORD PTR [rdi+0x14],esi
    0x22fe7f3: ret
    */
    ::xp2::unimplemented(0x22fe7f0);
}

// XP2 pending 0x231dec0
void Resource_Harvest::ResolveProperties(Database::IDatabaseQuery1 * db) {
    /* XP2 assembly
    0x231dec0: ret
    */
    ::xp2::unimplemented(0x231dec0);
}

// XP2 pending 0x231f910
int32_t Resource_Harvest::GetDatabaseRowId() const {
    /* XP2 assembly
    0x231f910: mov    eax,DWORD PTR [rdi+0x10]
    0x231f913: ret
    */
    ::xp2::unimplemented(0x231f910);
}

// XP2 pending 0x2320540
void Resource_Harvest::SetPrereqTechReference(const GameCore::Definition::Technology * prereqTechReference) {
    /* XP2 assembly
    0x2320540: mov    QWORD PTR [rdi+0x40],rsi
    0x2320544: ret
    */
    ::xp2::unimplemented(0x2320540);
}

// XP2 pending 0x2320570
void Resource_Harvest::SetYieldReference(const GameCore::Definition::Yield * yieldReference) {
    /* XP2 assembly
    0x2320570: mov    QWORD PTR [rdi+0x48],rsi
    0x2320574: ret
    */
    ::xp2::unimplemented(0x2320570);
}

} // namespace GameCore::Definition
