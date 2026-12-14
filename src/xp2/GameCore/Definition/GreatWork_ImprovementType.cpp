#include "xp2/GameCore/Definition/GreatWork_ImprovementType.hpp"

namespace xp2::GameCore::Definition {

// XP2 pending 0x21fdd20
void GreatWork_ImprovementType::SetGreatWorkType(const char * greatWorkType) {
    /* XP2 assembly
    0x21fdd20: push   r14
    0x21fdd22: push   rbx
    0x21fdd23: push   rax
    0x21fdd24: mov    rbx,rsi
    0x21fdd27: mov    r14,rdi
    0x21fdd2a: lea    rdi,[r14+0x28]
    0x21fdd2e: test   rbx,rbx
    0x21fdd31: je     21fdd45
    0x21fdd33: mov    rsi,rbx
    0x21fdd36: call   1e75a60 <String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0>::operator=(char const*)@plt>
    0x21fdd3b: mov    rdi,rbx
    0x21fdd3e: call   1f837f0 <GameCore::Utilities::MakeHash(char const*)@plt>
    0x21fdd43: jmp    21fdd4c
    0x21fdd45: call   1e500c0 <String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0>::Empty()@plt>
    0x21fdd4a: xor    eax,eax
    0x21fdd4c: mov    DWORD PTR [r14+0x18],eax
    0x21fdd50: add    rsp,0x8
    0x21fdd54: pop    rbx
    0x21fdd55: pop    r14
    0x21fdd57: ret
    */
    xp2::unimplemented(0x21fdd20);
}

// XP2 pending 0x21fdd60
void GreatWork_ImprovementType::SetImprovementType(const char * improvementType) {
    /* XP2 assembly
    0x21fdd60: push   r15
    0x21fdd62: push   r14
    0x21fdd64: push   rbx
    0x21fdd65: sub    rsp,0x10
    0x21fdd69: mov    rbx,rsi
    0x21fdd6c: mov    r14,rdi
    0x21fdd6f: test   rbx,rbx
    0x21fdd72: je     21fdda4
    0x21fdd74: lea    r15,[rsp+0x8]
    0x21fdd79: mov    rdi,r15
    0x21fdd7c: mov    rsi,rbx
    0x21fdd7f: call   1f9cfb0 <String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0>::BasicT(char const*)@plt>
    0x21fdd84: lea    rdi,[r14+0x30]
    0x21fdd88: mov    rsi,r15
    0x21fdd8b: call   1e20eb0 <GameCore::Optional<String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0> >::operator=(String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0> const&)@plt>
    0x21fdd90: lea    rdi,[rsp+0x8]
    0x21fdd95: call   1fb9720 <String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0>::~BasicT()@plt>
    0x21fdd9a: mov    rdi,rbx
    0x21fdd9d: call   1f837f0 <GameCore::Utilities::MakeHash(char const*)@plt>
    0x21fdda2: jmp    21fddaf
    0x21fdda4: lea    rdi,[r14+0x30]
    0x21fdda8: call   1e16cd0 <GameCore::Optional<String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0> >::Clear()@plt>
    0x21fddad: xor    eax,eax
    0x21fddaf: mov    DWORD PTR [r14+0x1c],eax
    0x21fddb3: add    rsp,0x10
    0x21fddb7: pop    rbx
    0x21fddb8: pop    r14
    0x21fddba: pop    r15
    0x21fddbc: ret
    0x21fddbd: mov    rbx,rax
    0x21fddc0: lea    rdi,[rsp+0x8]
    0x21fddc5: call   1fb9720 <String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0>::~BasicT()@plt>
    0x21fddca: mov    rdi,rbx
    0x21fddcd: call   1f76d40 <_Unwind_Resume@plt>
    */
    xp2::unimplemented(0x21fdd60);
}

// XP2 pending 0x21fdde0
void GreatWork_ImprovementType::SetResourceType(const char * resourceType) {
    /* XP2 assembly
    0x21fdde0: push   r15
    0x21fdde2: push   r14
    0x21fdde4: push   rbx
    0x21fdde5: sub    rsp,0x10
    0x21fdde9: mov    rbx,rsi
    0x21fddec: mov    r14,rdi
    0x21fddef: test   rbx,rbx
    0x21fddf2: je     21fde24
    0x21fddf4: lea    r15,[rsp+0x8]
    0x21fddf9: mov    rdi,r15
    0x21fddfc: mov    rsi,rbx
    0x21fddff: call   1f9cfb0 <String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0>::BasicT(char const*)@plt>
    0x21fde04: lea    rdi,[r14+0x40]
    0x21fde08: mov    rsi,r15
    0x21fde0b: call   1e20eb0 <GameCore::Optional<String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0> >::operator=(String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0> const&)@plt>
    0x21fde10: lea    rdi,[rsp+0x8]
    0x21fde15: call   1fb9720 <String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0>::~BasicT()@plt>
    0x21fde1a: mov    rdi,rbx
    0x21fde1d: call   1f837f0 <GameCore::Utilities::MakeHash(char const*)@plt>
    0x21fde22: jmp    21fde2f
    0x21fde24: lea    rdi,[r14+0x40]
    0x21fde28: call   1e16cd0 <GameCore::Optional<String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0> >::Clear()@plt>
    0x21fde2d: xor    eax,eax
    0x21fde2f: mov    DWORD PTR [r14+0x20],eax
    0x21fde33: add    rsp,0x10
    0x21fde37: pop    rbx
    0x21fde38: pop    r14
    0x21fde3a: pop    r15
    0x21fde3c: ret
    0x21fde3d: mov    rbx,rax
    0x21fde40: lea    rdi,[rsp+0x8]
    0x21fde45: call   1fb9720 <String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0>::~BasicT()@plt>
    0x21fde4a: mov    rdi,rbx
    0x21fde4d: call   1f76d40 <_Unwind_Resume@plt>
    */
    xp2::unimplemented(0x21fdde0);
}

// XP2 pending 0x22392d0
GreatWork_ImprovementType::GreatWork_ImprovementType() {
    /* XP2 assembly
    0x22392d0: push   r15
    0x22392d2: push   r14
    0x22392d4: push   r12
    0x22392d6: push   rbx
    0x22392d7: push   rax
    0x22392d8: mov    rbx,rdi
    0x22392db: call   1f00ce0 <GameCore::Definition::IProperties::IProperties()@plt>
    0x22392e0: mov    rax,QWORD PTR [rip+0x18cf899]        # 3b08b80 <vtable for GameCore::Definition::GreatWork_ImprovementType+0xe33d8>
    0x22392e7: add    rax,0x10
    0x22392eb: mov    QWORD PTR [rbx],rax
    0x22392ee: lea    r14,[rbx+0x28]
    0x22392f2: mov    rdi,r14
    0x22392f5: call   1f90560 <String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0>::BasicT()@plt>
    0x22392fa: lea    r12,[rbx+0x30]
    0x22392fe: mov    rdi,r12
    0x2239301: call   1f511a0 <GameCore::Optional<String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0> >::Optional()@plt>
    0x2239306: lea    rdi,[rbx+0x40]
    0x223930a: call   1f511a0 <GameCore::Optional<String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0> >::Optional()@plt>
    0x223930f: add    rsp,0x8
    0x2239313: pop    rbx
    0x2239314: pop    r12
    0x2239316: pop    r14
    0x2239318: pop    r15
    0x223931a: ret
    0x223931b: mov    r15,rax
    0x223931e: mov    rdi,r12
    0x2239321: call   1effb90 <GameCore::Optional<String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0> >::~Optional()@plt>
    0x2239326: jmp    223932b
    0x2239328: mov    r15,rax
    0x223932b: mov    rdi,r14
    0x223932e: call   1fb9720 <String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0>::~BasicT()@plt>
    0x2239333: jmp    2239338
    0x2239335: mov    r15,rax
    0x2239338: mov    rdi,rbx
    0x223933b: call   1e50d80 <GameCore::Definition::IProperties::~IProperties()@plt>
    0x2239340: mov    rdi,r15
    0x2239343: call   1f76d40 <_Unwind_Resume@plt>
    */
    xp2::unimplemented(0x22392d0);
}

// XP2 pending 0x2239350
void GreatWork_ImprovementType::SetDatabaseRowId(int32_t rowId) {
    /* XP2 assembly
    0x2239350: mov    DWORD PTR [rdi+0x10],esi
    0x2239353: ret
    */
    xp2::unimplemented(0x2239350);
}

// XP2 pending 0x227cf90
// XP2 pending 0x227cfd0
GreatWork_ImprovementType::~GreatWork_ImprovementType() {
    /* XP2 assembly
    0x227cf90: push   rbx
    0x227cf91: mov    rbx,rdi
    0x227cf94: mov    rax,QWORD PTR [rip+0x188bbe5]        # 3b08b80 <vtable for GameCore::Definition::GreatWork_ImprovementType+0xe33d8>
    0x227cf9b: add    rax,0x10
    0x227cf9f: mov    QWORD PTR [rbx],rax
    0x227cfa2: lea    rdi,[rbx+0x40]
    0x227cfa6: call   1effb90 <GameCore::Optional<String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0> >::~Optional()@plt>
    0x227cfab: lea    rdi,[rbx+0x30]
    0x227cfaf: call   1effb90 <GameCore::Optional<String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0> >::~Optional()@plt>
    0x227cfb4: lea    rdi,[rbx+0x28]
    0x227cfb8: call   1fb9720 <String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0>::~BasicT()@plt>
    0x227cfbd: mov    rdi,rbx
    0x227cfc0: pop    rbx
    0x227cfc1: jmp    1e50d80 <GameCore::Definition::IProperties::~IProperties()@plt>
    */
    /* XP2 assembly
    0x227cfd0: push   rbx
    0x227cfd1: mov    rbx,rdi
    0x227cfd4: call   1e7b6c0 <GameCore::Definition::GreatWork_ImprovementType::~GreatWork_ImprovementType()@plt>
    0x227cfd9: mov    rdi,rbx
    0x227cfdc: pop    rbx
    0x227cfdd: jmp    1e79f60 <operator delete(void*)@plt>
    */
    xp2::unimplemented(0x227cf90);
}

// XP2 pending 0x22d9070
void GreatWork_ImprovementType::SetCollectionIndex(uint32_t index) {
    /* XP2 assembly
    0x22d9070: mov    DWORD PTR [rdi+0x14],esi
    0x22d9073: ret
    */
    xp2::unimplemented(0x22d9070);
}

// XP2 pending 0x22d95a0
uint32_t GreatWork_ImprovementType::GetTypeHash() const {
    /* XP2 assembly
    0x22d95a0: mov    eax,DWORD PTR [rdi+0x18]
    0x22d95a3: ret
    */
    xp2::unimplemented(0x22d95a0);
}

// XP2 pending 0x231c7a0
void GreatWork_ImprovementType::ResolveProperties(Database::IDatabaseQuery1 * pQuery) {
    /* XP2 assembly
    0x231c7a0: push   r14
    0x231c7a2: push   rbx
    0x231c7a3: push   rax
    0x231c7a4: mov    r14,rsi
    0x231c7a7: mov    rbx,rdi
    0x231c7aa: call   1e86a20 <GameCore::Definition::GreatWork_ImprovementType::GetTypeName() const@plt>
    0x231c7af: mov    rdi,rbx
    0x231c7b2: mov    rsi,r14
    0x231c7b5: mov    rdx,rax
    0x231c7b8: add    rsp,0x8
    0x231c7bc: pop    rbx
    0x231c7bd: pop    r14
    0x231c7bf: jmp    1ebf150 <GameCore::Definition::IProperties::_ResolveProperties(Database::IDatabaseQuery1*, char const*)@plt>
    */
    xp2::unimplemented(0x231c7a0);
}

// XP2 pending 0x231c7d0
const char * GreatWork_ImprovementType::GetTypeName() const {
    /* XP2 assembly
    0x231c7d0: add    rdi,0x28
    0x231c7d4: jmp    1f94de0 <String::Base<(String::Encoding)0>::c_str() const@plt>
    */
    xp2::unimplemented(0x231c7d0);
}

// XP2 pending 0x264cd90
uint32_t GreatWork_ImprovementType::GetResourceTypeHash() const {
    /* XP2 assembly
    0x264cd90: mov    eax,DWORD PTR [rdi+0x20]
    0x264cd93: ret
    */
    xp2::unimplemented(0x264cd90);
}

} // namespace xp2::GameCore::Definition
