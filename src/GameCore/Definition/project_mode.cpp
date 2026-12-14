#include "GameCore/Definition/project_mode.hpp"

namespace GameCore::Definition {

// XP2 pending 0x2206b60
void Project_MODE::SetPrereqImprovement(const char * prereqImprovement) {
    /* XP2 assembly
    0x2206b60: push   r15
    0x2206b62: push   r14
    0x2206b64: push   rbx
    0x2206b65: sub    rsp,0x10
    0x2206b69: mov    rbx,rsi
    0x2206b6c: mov    r14,rdi
    0x2206b6f: test   rbx,rbx
    0x2206b72: je     2206ba4
    0x2206b74: lea    r15,[rsp+0x8]
    0x2206b79: mov    rdi,r15
    0x2206b7c: mov    rsi,rbx
    0x2206b7f: call   1f9cfb0 <String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0>::BasicT(char const*)@plt>
    0x2206b84: lea    rdi,[r14+0x30]
    0x2206b88: mov    rsi,r15
    0x2206b8b: call   1e20eb0 <GameCore::Optional<String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0> >::operator=(String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0> const&)@plt>
    0x2206b90: lea    rdi,[rsp+0x8]
    0x2206b95: call   1fb9720 <String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0>::~BasicT()@plt>
    0x2206b9a: mov    rdi,rbx
    0x2206b9d: call   1f837f0 <GameCore::Utilities::MakeHash(char const*)@plt>
    0x2206ba2: jmp    2206baf
    0x2206ba4: lea    rdi,[r14+0x30]
    0x2206ba8: call   1e16cd0 <GameCore::Optional<String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0> >::Clear()@plt>
    0x2206bad: xor    eax,eax
    0x2206baf: mov    DWORD PTR [r14+0x1c],eax
    0x2206bb3: add    rsp,0x10
    0x2206bb7: pop    rbx
    0x2206bb8: pop    r14
    0x2206bba: pop    r15
    0x2206bbc: ret
    0x2206bbd: mov    rbx,rax
    0x2206bc0: lea    rdi,[rsp+0x8]
    0x2206bc5: call   1fb9720 <String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0>::~BasicT()@plt>
    0x2206bca: mov    rdi,rbx
    0x2206bcd: call   1f76d40 <_Unwind_Resume@plt>
    */
    ::xp2::unimplemented(0x2206b60);
}

// XP2 pending 0x2206be0
void Project_MODE::SetProjectType(const char * projectType) {
    /* XP2 assembly
    0x2206be0: push   r14
    0x2206be2: push   rbx
    0x2206be3: push   rax
    0x2206be4: mov    rbx,rsi
    0x2206be7: mov    r14,rdi
    0x2206bea: lea    rdi,[r14+0x28]
    0x2206bee: test   rbx,rbx
    0x2206bf1: je     2206c05
    0x2206bf3: mov    rsi,rbx
    0x2206bf6: call   1e75a60 <String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0>::operator=(char const*)@plt>
    0x2206bfb: mov    rdi,rbx
    0x2206bfe: call   1f837f0 <GameCore::Utilities::MakeHash(char const*)@plt>
    0x2206c03: jmp    2206c0c
    0x2206c05: call   1e500c0 <String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0>::Empty()@plt>
    0x2206c0a: xor    eax,eax
    0x2206c0c: mov    DWORD PTR [r14+0x18],eax
    0x2206c10: add    rsp,0x8
    0x2206c14: pop    rbx
    0x2206c15: pop    r14
    0x2206c17: ret
    */
    ::xp2::unimplemented(0x2206be0);
}

// XP2 pending 0x2206c20
void Project_MODE::SetResourceType(const char * resourceType) {
    /* XP2 assembly
    0x2206c20: push   r15
    0x2206c22: push   r14
    0x2206c24: push   rbx
    0x2206c25: sub    rsp,0x10
    0x2206c29: mov    rbx,rsi
    0x2206c2c: mov    r14,rdi
    0x2206c2f: test   rbx,rbx
    0x2206c32: je     2206c64
    0x2206c34: lea    r15,[rsp+0x8]
    0x2206c39: mov    rdi,r15
    0x2206c3c: mov    rsi,rbx
    0x2206c3f: call   1f9cfb0 <String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0>::BasicT(char const*)@plt>
    0x2206c44: lea    rdi,[r14+0x40]
    0x2206c48: mov    rsi,r15
    0x2206c4b: call   1e20eb0 <GameCore::Optional<String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0> >::operator=(String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0> const&)@plt>
    0x2206c50: lea    rdi,[rsp+0x8]
    0x2206c55: call   1fb9720 <String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0>::~BasicT()@plt>
    0x2206c5a: mov    rdi,rbx
    0x2206c5d: call   1f837f0 <GameCore::Utilities::MakeHash(char const*)@plt>
    0x2206c62: jmp    2206c6f
    0x2206c64: lea    rdi,[r14+0x40]
    0x2206c68: call   1e16cd0 <GameCore::Optional<String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0> >::Clear()@plt>
    0x2206c6d: xor    eax,eax
    0x2206c6f: mov    DWORD PTR [r14+0x20],eax
    0x2206c73: add    rsp,0x10
    0x2206c77: pop    rbx
    0x2206c78: pop    r14
    0x2206c7a: pop    r15
    0x2206c7c: ret
    0x2206c7d: mov    rbx,rax
    0x2206c80: lea    rdi,[rsp+0x8]
    0x2206c85: call   1fb9720 <String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0>::~BasicT()@plt>
    0x2206c8a: mov    rdi,rbx
    0x2206c8d: call   1f76d40 <_Unwind_Resume@plt>
    */
    ::xp2::unimplemented(0x2206c20);
}

// XP2 pending 0x2243500
void Project_MODE::Construct() {
    /* XP2 assembly
    0x2243500: push   r15
    0x2243502: push   r14
    0x2243504: push   r12
    0x2243506: push   rbx
    0x2243507: push   rax
    0x2243508: mov    rbx,rdi
    0x224350b: call   1f00ce0 <GameCore::Definition::IProperties::IProperties()@plt>
    0x2243510: mov    rax,QWORD PTR [rip+0x18dcad9]        # 3b1fff0 <vtable for GameCore::Definition::Project_MODE+0xf9708>
    0x2243517: add    rax,0x10
    0x224351b: mov    QWORD PTR [rbx],rax
    0x224351e: lea    r14,[rbx+0x28]
    0x2243522: mov    rdi,r14
    0x2243525: call   1f90560 <String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0>::BasicT()@plt>
    0x224352a: lea    r12,[rbx+0x30]
    0x224352e: mov    rdi,r12
    0x2243531: call   1f511a0 <GameCore::Optional<String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0> >::Optional()@plt>
    0x2243536: lea    rdi,[rbx+0x40]
    0x224353a: call   1f511a0 <GameCore::Optional<String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0> >::Optional()@plt>
    0x224353f: add    rsp,0x8
    0x2243543: pop    rbx
    0x2243544: pop    r12
    0x2243546: pop    r14
    0x2243548: pop    r15
    0x224354a: ret
    0x224354b: mov    r15,rax
    0x224354e: mov    rdi,r12
    0x2243551: call   1effb90 <GameCore::Optional<String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0> >::~Optional()@plt>
    0x2243556: jmp    224355b
    0x2243558: mov    r15,rax
    0x224355b: mov    rdi,r14
    0x224355e: call   1fb9720 <String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0>::~BasicT()@plt>
    0x2243563: jmp    2243568
    0x2243565: mov    r15,rax
    0x2243568: mov    rdi,rbx
    0x224356b: call   1e50d80 <GameCore::Definition::IProperties::~IProperties()@plt>
    0x2243570: mov    rdi,r15
    0x2243573: call   1f76d40 <_Unwind_Resume@plt>
    */
    ::xp2::unimplemented(0x2243500);
}

// XP2 pending 0x2243580
void Project_MODE::SetDatabaseRowId(int32_t rowId) {
    /* XP2 assembly
    0x2243580: mov    DWORD PTR [rdi+0x10],esi
    0x2243583: ret
    */
    ::xp2::unimplemented(0x2243580);
}

// XP2 pending 0x227ed50
// XP2 pending 0x227ed90
void Project_MODE::Destruct() {
    /* XP2 assembly
    0x227ed50: push   rbx
    0x227ed51: mov    rbx,rdi
    0x227ed54: mov    rax,QWORD PTR [rip+0x18a1295]        # 3b1fff0 <vtable for GameCore::Definition::Project_MODE+0xf9708>
    0x227ed5b: add    rax,0x10
    0x227ed5f: mov    QWORD PTR [rbx],rax
    0x227ed62: lea    rdi,[rbx+0x40]
    0x227ed66: call   1effb90 <GameCore::Optional<String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0> >::~Optional()@plt>
    0x227ed6b: lea    rdi,[rbx+0x30]
    0x227ed6f: call   1effb90 <GameCore::Optional<String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0> >::~Optional()@plt>
    0x227ed74: lea    rdi,[rbx+0x28]
    0x227ed78: call   1fb9720 <String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0>::~BasicT()@plt>
    0x227ed7d: mov    rdi,rbx
    0x227ed80: pop    rbx
    0x227ed81: jmp    1e50d80 <GameCore::Definition::IProperties::~IProperties()@plt>
    */
    /* XP2 assembly
    0x227ed90: push   rbx
    0x227ed91: mov    rbx,rdi
    0x227ed94: call   1f7a250 <GameCore::Definition::Project_MODE::~Project_MODE()@plt>
    0x227ed99: mov    rdi,rbx
    0x227ed9c: pop    rbx
    0x227ed9d: jmp    1e79f60 <operator delete(void*)@plt>
    */
    ::xp2::unimplemented(0x227ed50);
}

// XP2 pending 0x22f1f60
void Project_MODE::SetCollectionIndex(uint32_t index) {
    /* XP2 assembly
    0x22f1f60: mov    DWORD PTR [rdi+0x14],esi
    0x22f1f63: ret
    */
    ::xp2::unimplemented(0x22f1f60);
}

// XP2 pending 0x231d5d0
void Project_MODE::ResolveProperties(Database::IDatabaseQuery1 * pQuery) {
    /* XP2 assembly
    0x231d5d0: push   r14
    0x231d5d2: push   rbx
    0x231d5d3: push   rax
    0x231d5d4: mov    r14,rsi
    0x231d5d7: mov    rbx,rdi
    0x231d5da: call   1f6ecb0 <GameCore::Definition::Project_MODE::GetTypeName() const@plt>
    0x231d5df: mov    rdi,rbx
    0x231d5e2: mov    rsi,r14
    0x231d5e5: mov    rdx,rax
    0x231d5e8: add    rsp,0x8
    0x231d5ec: pop    rbx
    0x231d5ed: pop    r14
    0x231d5ef: jmp    1ebf150 <GameCore::Definition::IProperties::_ResolveProperties(Database::IDatabaseQuery1*, char const*)@plt>
    */
    ::xp2::unimplemented(0x231d5d0);
}

// XP2 pending 0x231d600
const char * Project_MODE::GetTypeName() const {
    /* XP2 assembly
    0x231d600: add    rdi,0x28
    0x231d604: jmp    1f94de0 <String::Base<(String::Encoding)0>::c_str() const@plt>
    */
    ::xp2::unimplemented(0x231d600);
}

} // namespace GameCore::Definition
